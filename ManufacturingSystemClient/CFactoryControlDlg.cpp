// CFactoryControlDlg.cpp: 구현 파일
//

#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "afxdialogex.h"
#include "CFactoryControlDlg.h"
#include <afxdb.h>

// CFactoryControlDlg 대화 상자

IMPLEMENT_DYNAMIC(CFactoryControlDlg, CDialogEx)

CFactoryControlDlg::CFactoryControlDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_FACTORY_CONTROL, pParent)
{

}

CFactoryControlDlg::~CFactoryControlDlg()
{
}

void CFactoryControlDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SLIDER_FAN, m_sliderFan);
	DDX_Control(pDX, IDC_SLIDER_CONVEYOR, m_sliderConveyor);
}


BEGIN_MESSAGE_MAP(CFactoryControlDlg, CDialogEx)
	ON_WM_HSCROLL()
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()

BOOL CFactoryControlDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// DB에 저장된 장치 상태를 읽어 화면에 반영
	CDatabase db;
	CRecordset rs(&db);
	try
	{
		CString sDsn;
		sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
		db.OpenEx(sDsn, CDatabase::noOdbcDialog);

		rs.Open(CRecordset::forwardOnly, _T("SELECT device_name, device_state FROM device_control"), CRecordset::readOnly);

		while (!rs.IsEOF())
		{
			CString deviceName, deviceState;
			rs.GetFieldValue(_T("device_name"), deviceName);
			rs.GetFieldValue(_T("device_state"), deviceState);
			int nState = _ttoi(deviceState);

			if (deviceName.CompareNoCase(_T("fan")) == 0)
			{
				m_bFanOn = (nState == 1); // 1이면 켜짐
			}
			else if (deviceName.CompareNoCase(_T("conveyor")) == 0)
			{
				m_bConveyorOn = (nState == 1);
			}
			rs.MoveNext();
		}
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("초기 상태 로드 중 DB 오류가 발생했습니다:\n") + e->m_strError);
		e->Delete();
		// 상태를 읽지 못하면 꺼짐으로 표시
		m_bFanOn = FALSE;
		m_bConveyorOn = FALSE;
	}
	if (rs.IsOpen()) rs.Close();
	if (db.IsOpen()) db.Close();

	m_sliderFan.SetRange(0, 1);
	m_sliderFan.SetPos(m_bFanOn ? 1 : 0);

	m_sliderConveyor.SetRange(0, 1);
	m_sliderConveyor.SetPos(m_bConveyorOn ? 1 : 0);

	return TRUE;
}

BOOL CFactoryControlDlg::UpdateDeviceStateInDB(CString strDeviceName, int nState)
{
	CDatabase db;
	try
	{
		CString sDsn;
		sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
		db.OpenEx(sDsn, CDatabase::noOdbcDialog);

		CString strSQL;
		strSQL.Format(_T("UPDATE device_control SET device_state = %d WHERE device_name = '%s'"), nState, strDeviceName);

		db.ExecuteSQL(strSQL);

		if (db.IsOpen()) db.Close();
		return TRUE;
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("DB 업데이트 중 오류가 발생했습니다:\n") + e->m_strError);
		e->Delete();
		if (db.IsOpen()) db.Close();
		return FALSE;
	}
}

void CFactoryControlDlg::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// 팬
	if (pScrollBar->GetSafeHwnd() == m_sliderFan.GetSafeHwnd())
	{
		int newState = m_sliderFan.GetPos();
		m_bFanOn = (newState == 1);

		UpdateDeviceStateInDB(_T("fan"), newState);

		GetDlgItem(IDC_STATIC_FAN_LIGHT)->Invalidate();
	}
	// 컨베이어
	else if (pScrollBar->GetSafeHwnd() == m_sliderConveyor.GetSafeHwnd())
	{
		int newState = m_sliderConveyor.GetPos();
		m_bConveyorOn = (newState == 1);

		UpdateDeviceStateInDB(_T("conveyor"), newState);

		GetDlgItem(IDC_STATIC_CONVEYOR_LIGHT)->Invalidate();
	}

	CDialogEx::OnHScroll(nSBCode, nPos, pScrollBar);
}
// CFactoryControlDlg 메시지 처리기

void CFactoryControlDlg::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rect = lpDrawItemStruct->rcItem;
	CBrush brush;

	switch (nIDCtl)
	{
	case IDC_STATIC_FAN_LIGHT:
		if (m_bFanOn) // 켜짐: 초록색, 꺼짐: 빨간색
			brush.CreateSolidBrush(RGB(0, 255, 0));
		else
			brush.CreateSolidBrush(RGB(255, 0, 0));
		break;

	case IDC_STATIC_CONVEYOR_LIGHT:
		if (m_bConveyorOn)
			brush.CreateSolidBrush(RGB(0, 255, 0));
		else
			brush.CreateSolidBrush(RGB(255, 0, 0));
		break;

	default:
		CDialogEx::OnDrawItem(nIDCtl, lpDrawItemStruct);
		return;
	}

	pDC->SelectObject(&brush);
	pDC->Ellipse(&rect);
}

