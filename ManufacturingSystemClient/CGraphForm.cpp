#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "CGraphForm.h"
#include "afxdialogex.h"

#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

using namespace Gdiplus;

IMPLEMENT_DYNAMIC(CGraphForm, CDialogEx)

CGraphForm::CGraphForm(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GRAPH_FORM, pParent)
{
	GdiplusStartupInput gdiplusStartupInput;
	GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);

	m_dailyProductionCount = 0;
	m_dailyDefectCount = 0;
	m_monthlyProductionCount = 0;
	m_monthlyDefectCount = 0;

	// 시간대별(0~23시) 집계 배열 초기화
	for (int i = 0; i < 24; ++i) {
		m_hourlyProduction[i] = 0;
		m_hourlyDefects[i] = 0;
	}
}

CGraphForm::~CGraphForm()
{
	GdiplusShutdown(m_gdiplusToken);
}

void CGraphForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CGraphForm, CDialogEx)
	ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL CGraphForm::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	return TRUE;
}

void CGraphForm::OnPaint()
{
	CPaintDC dc(this);
	DrawDashboard(&dc);
}

// DB에서 일일, 월간, 시간대별 생산량과 불량 수를 조회
void CGraphForm::LoadDataFromDB()
{
	// 이전 조회 결과 초기화
	m_dailyProductionCount = 0;
	m_dailyDefectCount = 0;
	m_monthlyProductionCount = 0;
	m_monthlyDefectCount = 0;
	for (int i = 0; i < 24; ++i) {
		m_hourlyProduction[i] = 0;
		m_hourlyDefects[i] = 0;
	}

	CDatabase db;
	try
	{
		CString sDsn = _T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;");
		db.OpenEx(sDsn, CDatabase::noOdbcDialog);

		CRecordset rs(&db);
		CString sql;
		CString strValue;

		// 1. 오늘 수치: 실시간 검출 기록(detection_log)에서 집계
		sql = _T("SELECT object_type, COUNT(*) FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY object_type");
		rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
		while (!rs.IsEOF()) {
			CString objType;
			rs.GetFieldValue((short)0, objType);
			rs.GetFieldValue((short)1, strValue);
			if (objType == _T("normal")) {
				m_dailyProductionCount = _ttoi(strValue);
			}
			else if (objType == _T("defective")) {
				m_dailyDefectCount = _ttoi(strValue);
			}
			rs.MoveNext();
		}
		rs.Close();

		// 2. 월간 수치: 어제까지의 일별 집계(components_daily_snapshot)에 오늘 수치를 합산
		int yesterday_monthly_prod = 0;
		int yesterday_monthly_defect = 0;
		sql.Format(_T("SELECT SUM(quantity) FROM components_daily_snapshot WHERE YEAR(snap_date) = YEAR(CURDATE()) AND MONTH(snap_date) = MONTH(CURDATE()) AND DAY(snap_date) < DAY(CURDATE())"));
		rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
		if (!rs.IsEOF()) { rs.GetFieldValue((short)0, strValue); yesterday_monthly_prod = _ttoi(strValue); }
		rs.Close();
		sql.Format(_T("SELECT SUM(defective) FROM components_daily_snapshot WHERE YEAR(snap_date) = YEAR(CURDATE()) AND MONTH(snap_date) = MONTH(CURDATE()) AND DAY(snap_date) < DAY(CURDATE())"));
		rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
		if (!rs.IsEOF()) { rs.GetFieldValue((short)0, strValue); yesterday_monthly_defect = _ttoi(strValue); }
		rs.Close();
		m_monthlyProductionCount = yesterday_monthly_prod + m_dailyProductionCount;
		m_monthlyDefectCount = yesterday_monthly_defect + m_dailyDefectCount;

		// 3. 시간대별 수치: 검출 시각을 시간 단위로 묶어 집계
		sql = _T("SELECT HOUR(detected_at) AS hour, object_type, COUNT(*) AS cnt FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY HOUR(detected_at), object_type");
		rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
		while (!rs.IsEOF()) {
			CString strHour, objType, strCnt;
			rs.GetFieldValue(_T("hour"), strHour);
			rs.GetFieldValue(_T("object_type"), objType);
			rs.GetFieldValue(_T("cnt"), strCnt);

			int hour = _ttoi(strHour);
			if (hour >= 0 && hour < 24) {
				if (objType == _T("normal")) {
					m_hourlyProduction[hour] = _ttoi(strCnt);
				}
				else if (objType == _T("defective")) {
					m_hourlyDefects[hour] = _ttoi(strCnt);
				}
			}
			rs.MoveNext();
		}
		rs.Close();
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("그래프 데이터 조회 중 DB 오류 발생: ") + e->m_strError);
		e->Delete();
	}

	if (db.IsOpen()) db.Close();
	Invalidate();
}

// 상단에 도넛 차트 2개, 하단에 꺾은선 그래프 배치
void CGraphForm::DrawDashboard(CDC* pDC)
{
	Graphics graphics(pDC->m_hDC);
	graphics.SetSmoothingMode(SmoothingModeAntiAlias);

	CRect rect;
	GetClientRect(&rect);

	SolidBrush backBrush(Color(255, 255, 255, 255));
	graphics.FillRectangle(&backBrush, 0, 0, rect.Width(), rect.Height());

	CRect rectTop(0, 0, rect.Width(), rect.Height() / 2);
	CRect rectBottom(0, rect.Height() / 2, rect.Width(), rect.Height());

	DrawProductionCharts(graphics, rectTop);
	DrawLineChart(graphics, rectBottom);
}

// 일일, 월간 도넛 차트
void CGraphForm::DrawProductionCharts(Graphics& graphics, const CRect& rect)
{
	CRect rectDaily(rect.left, rect.top, rect.left + rect.Width() / 2, rect.bottom);
	CRect rectMonthly(rect.left + rect.Width() / 2, rect.top, rect.right, rect.bottom);

	DrawProductionDonutChart(graphics, rectDaily, _T("일일 생산량 및 불량률"), m_dailyProductionCount, m_dailyDefectCount, Color(255, 99, 132, 255));
	DrawProductionDonutChart(graphics, rectMonthly, _T("월간 생산량 및 불량률"), m_monthlyProductionCount, m_monthlyDefectCount, Color(255, 77, 184, 112));
}

// 도넛 차트 1개: 전체를 불량 색으로 채운 뒤 양품 비율만큼 덮어 그림
void CGraphForm::DrawProductionDonutChart(Graphics& graphics, const CRect& rect, CString title, int productionCount, int defectCount, Gdiplus::Color color)
{
	FontFamily fontFamily(L"Arial");
	Gdiplus::Font titleFont(&fontFamily, 12, FontStyleBold, UnitPixel);
	Gdiplus::Font dataFont(&fontFamily, 12, FontStyleBold, UnitPixel);
	SolidBrush textBrush(Color(255, 0, 0, 0));
	StringFormat format;
	format.SetAlignment(StringAlignmentCenter);
	format.SetLineAlignment(StringAlignmentCenter);

	PointF titlePoint((REAL)(rect.left + rect.Width() / 2), (REAL)(rect.top + 20));
	graphics.DrawString((const WCHAR*)title, -1, &titleFont, titlePoint, &format, &textBrush);

	int diameter = min(rect.Width(), rect.Height()) - 70;
	int holeSize = diameter / 2;
	Rect pieRect(rect.left + (rect.Width() - diameter) / 2,
		rect.top + (rect.Height() - diameter) / 2,
		diameter,
		diameter);

	// 불량 (바탕)
	SolidBrush backPieBrush(Color(255, 225, 135, 180));
	graphics.FillPie(&backPieBrush, pieRect, 0.0f, 360.0f);

	// 양품: 12시 방향(-90도)부터 비율만큼 표시, 데이터가 없으면 0
	int total = productionCount + defectCount;
	float goodRatePercentage = (total > 0) ? ((float)productionCount / total) * 360.0f : 0.0f;
	SolidBrush forePieBrush(color);
	graphics.FillPie(&forePieBrush, pieRect, -90.0f, goodRatePercentage);

	// 도넛 모양을 위한 가운데 원
	SolidBrush holeBrush(Color(255, 255, 255, 255));
	graphics.FillEllipse(&holeBrush,
		pieRect.X + (diameter - holeSize) / 2,
		pieRect.Y + (diameter - holeSize) / 2,
		holeSize,
		holeSize);

	// 가운데에 총 생산량, 생산, 불량 수 표시
	CString strTotal, strProd, strDefect;
	strTotal.Format(_T("총 생산량: %d"), total);
	strProd.Format(_T("생산: %d"), productionCount);
	strDefect.Format(_T("불량: %d"), defectCount);

	REAL centerX = (REAL)pieRect.GetLeft() + (REAL)pieRect.Width / 2.0f;
	REAL centerY = (REAL)pieRect.GetTop() + (REAL)pieRect.Height / 2.0f;
	REAL lineSpacing = 16.0f;

	PointF totalPoint(centerX, centerY - lineSpacing);
	PointF prodPoint(centerX, centerY);
	PointF defectPoint(centerX, centerY + lineSpacing);

	graphics.DrawString((const WCHAR*)strTotal, -1, &dataFont, totalPoint, &format, &textBrush);
	graphics.DrawString((const WCHAR*)strProd, -1, &dataFont, prodPoint, &format, &textBrush);
	graphics.DrawString((const WCHAR*)strDefect, -1, &dataFont, defectPoint, &format, &textBrush);
}

// 시간대별 생산량과 불량 수 꺾은선 그래프
void CGraphForm::DrawLineChart(Graphics& graphics, const CRect& rect)
{
	const int dataCount = 24;

	FontFamily fontFamily(L"Arial");
	Gdiplus::Font titleFont(&fontFamily, 14, FontStyleBold, UnitPixel);
	Gdiplus::Font labelFont(&fontFamily, 10, FontStyleRegular, UnitPixel);
	Gdiplus::Font dataTextFont(&fontFamily, 9, FontStyleRegular, UnitPixel);
	SolidBrush textBrush(Color(255, 0, 0, 0));
	StringFormat centerFormat, rightFormat;
	centerFormat.SetAlignment(StringAlignmentCenter);
	rightFormat.SetAlignment(StringAlignmentFar);
	Pen axisPen(Color(255, 180, 180, 180));
	Pen productionPen(Color(255, 99, 132, 255), 2.0f);
	Pen defectPen(Color(255, 225, 135, 180), 2.0f);

	PointF titlePoint((REAL)(rect.left + rect.Width() / 2), (REAL)(rect.top + 20));
	graphics.DrawString(L"시간대별 생산량 및 불량품 추이", -1, &titleFont, titlePoint, &centerFormat, &textBrush);

	int bottomMargin = 70; // 시간과 수치를 표시할 공간
	int chartHeight = rect.Height() - (40 + bottomMargin);
	int chartWidth = rect.Width() - 80;
	int bottomY = rect.bottom - bottomMargin;
	int leftX = rect.left + 50;

	graphics.DrawLine(&axisPen, leftX, rect.top + 40, leftX, bottomY);
	graphics.DrawLine(&axisPen, leftX, bottomY, rect.right - 30, bottomY);

	// Y축 최댓값: 가장 큰 수치를 10 단위로 올림 (데이터가 없으면 10)
	int maxDataValue = 0;
	for (int i = 0; i < dataCount; ++i) {
		if (m_hourlyProduction[i] > maxDataValue) {
			maxDataValue = m_hourlyProduction[i];
		}
		if (m_hourlyDefects[i] > maxDataValue) {
			maxDataValue = m_hourlyDefects[i];
		}
	}
	int maxProductionY = (maxDataValue == 0) ? 10 : ((maxDataValue - 1) / 10 + 1) * 10;

	for (int value = 10; value <= maxProductionY; value += 10)
	{
		int yPos = bottomY - (int)((float)value / maxProductionY * chartHeight);
		CString strValue;
		strValue.Format(_T("%d"), value);
		PointF valuePoint((REAL)(leftX - 7), (REAL)(yPos - 7));
		graphics.DrawString((const WCHAR*)strValue, -1, &labelFont, valuePoint, &rightFormat, &textBrush);
		Pen dashPen(Color(255, 220, 220, 220));
		dashPen.SetDashStyle(DashStyleDot);
		graphics.DrawLine(&dashPen, leftX, yPos, rect.right - 30, yPos);
	}

	float xInterval = (float)chartWidth / (dataCount - 1);
	for (int i = 0; i < dataCount; i++)
	{
		int xPos = leftX + (int)(i * xInterval);
		// 글자가 겹치지 않도록 3시간 간격으로 표시
		if (i % 3 == 0) {
			CString strLabel;
			strLabel.Format(_T("%d시"), i);
			PointF labelPoint((REAL)xPos, (REAL)(bottomY + 5));
			graphics.DrawString((const WCHAR*)strLabel, -1, &labelFont, labelPoint, &centerFormat, &textBrush);
		}
		graphics.DrawLine(&axisPen, xPos, bottomY, xPos, bottomY + 3);
	}

	// 수치를 화면 좌표로 변환
	PointF* productionPoints = new PointF[dataCount];
	PointF* defectPoints = new PointF[dataCount];
	for (int i = 0; i < dataCount; i++)
	{
		float x = (float)(leftX + i * xInterval);
		float yProduction = (float)(bottomY - ((float)m_hourlyProduction[i] / maxProductionY * chartHeight));
		float yDefect = (float)(bottomY - ((float)m_hourlyDefects[i] / maxProductionY * chartHeight));
		productionPoints[i] = PointF(x, yProduction);
		defectPoints[i] = PointF(x, yDefect);
	}

	graphics.DrawLines(&productionPen, productionPoints, dataCount);
	graphics.DrawLines(&defectPen, defectPoints, dataCount);

	SolidBrush productionBrush(Color(255, 99, 132, 255));
	SolidBrush defectBrush(Color(255, 225, 135, 180));
	REAL dotSize = 6.0f;

	for (int i = 0; i < dataCount; i++)
	{
		if (m_hourlyProduction[i] > 0) {
			graphics.FillEllipse(&productionBrush, productionPoints[i].X - dotSize / 2, productionPoints[i].Y - dotSize / 2, dotSize, dotSize);
		}
		if (m_hourlyDefects[i] > 0) {
			graphics.FillEllipse(&defectBrush, defectPoints[i].X - dotSize / 2, defectPoints[i].Y - dotSize / 2, dotSize, dotSize);
		}
	}

	// 데이터가 있는 시간대만 정확한 개수를 X축 아래에 표시
	for (int i = 0; i < dataCount; i++)
	{
		if (m_hourlyProduction[i] > 0 || m_hourlyDefects[i] > 0)
		{
			int xPos = leftX + (int)(i * xInterval);

			CString strProd;
			strProd.Format(_T("%d개"), m_hourlyProduction[i]);
			PointF prodPoint((REAL)xPos, (REAL)(bottomY + 20));
			graphics.DrawString((const WCHAR*)strProd, -1, &dataTextFont, prodPoint, &centerFormat, &productionBrush);

			CString strDefect;
			strDefect.Format(_T("%d개"), m_hourlyDefects[i]);
			PointF defectPoint((REAL)xPos, (REAL)(bottomY + 32));
			graphics.DrawString((const WCHAR*)strDefect, -1, &dataTextFont, defectPoint, &centerFormat, &defectBrush);
		}
	}

	// 범례
	StringFormat legendFormat;
	legendFormat.SetAlignment(StringAlignmentNear);
	legendFormat.SetLineAlignment(StringAlignmentCenter);
	REAL legendX = (REAL)leftX + 15;
	REAL legendY = (REAL)rect.top + 45;
	REAL boxSize = 10.0f;
	REAL textOffset = 5.0f;
	REAL lineSpacing = 18.0f;
	RectF prodBox(legendX, legendY, boxSize, boxSize);
	graphics.FillRectangle(&productionBrush, prodBox);
	PointF prodTextPoint(legendX + boxSize + textOffset, legendY + boxSize / 2);
	graphics.DrawString(L"생산량", -1, &labelFont, prodTextPoint, &legendFormat, &textBrush);
	RectF defectBox(legendX, legendY + lineSpacing, boxSize, boxSize);
	graphics.FillRectangle(&defectBrush, defectBox);
	PointF defectTextPoint(legendX + boxSize + textOffset, legendY + lineSpacing + boxSize / 2);
	graphics.DrawString(L"불량품", -1, &labelFont, defectTextPoint, &legendFormat, &textBrush);

	delete[] productionPoints;
	delete[] defectPoints;
}