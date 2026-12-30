#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "CDataForm.h"
#include "DataManager.h"
#include "EmailDialog.h"
#include "afxdialogex.h"
#include "MainFrm.h"
#include <cstdlib>
#include <ctime>
#include <atlstr.h>
#include <afxdb.h>
#include "CUserSelectDlg.h"
#include "CAdminAuthDlg.h"
#include "CFactoryControlDlg.h"
#include <set>
#include <algorithm>
#include <map>

// CDataForm 대화 상자

IMPLEMENT_DYNAMIC(CDataForm, CDialogEx)

CDataForm::CDataForm(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DATA_FORM, pParent)
{
	// 정렬 상태 변수 초기화
	m_nSortColumnA = -1;
	m_bSortAscendingA = true;
	m_nSortColumnB = -1;
	m_bSortAscendingB = true;

	m_hUserSelectedItem = NULL;
}

CDataForm::~CDataForm()
{
}

void CDataForm::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DATE_TREE, m_ctrlDateTree);
	DDX_Control(pDX, IDC_LIST_A_LINE, m_ctrlListALine);
	DDX_Control(pDX, IDC_LIST_B_LINE, m_ctrlListBLine);
	DDX_Control(pDX, IDC_BASKET_LIST, m_ctrlBasketList);
	DDX_Control(pDX, IDC_EDIT_SEARCH, m_ctrlEditSearch);
	DDX_Control(pDX, IDC_COMBO_A_LINE, m_comboALine);
	DDX_Control(pDX, IDC_COMBO_B_LINE, m_comboBLine);
	DDX_Control(pDX, IDC_COMBO_A_COMPONENT, m_comboAComponent);
	DDX_Control(pDX, IDC_COMBO_B_COMPONENT, m_comboBComponent);
	DDX_Control(pDX, IDC_STATIC_LOGO, m_ctrlLogo);

}

BEGIN_MESSAGE_MAP(CDataForm, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_ADD_ALL, &CDataForm::OnBnClickedButtonAddAll)
	ON_BN_CLICKED(IDC_BUTTON_ADD_SELECTED, &CDataForm::OnBnClickedButtonAddSelected)	
	ON_BN_CLICKED(IDC_BUTTON_SEND_MAIL, &CDataForm::OnBnClickedButtonSendMail)
	ON_NOTIFY(TVN_SELCHANGED, IDC_DATE_TREE, &CDataForm::OnTvnSelchangedDateTree)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_SELECTED, &CDataForm::OnBnClickedButtonDeleteSelected)
	ON_NOTIFY(LVN_KEYDOWN, IDC_BASKET_LIST, &CDataForm::OnLvnKeydownBasketList)
	ON_BN_CLICKED(IDC_BUTTON_EXPORT_FILE, &CDataForm::OnBnClickedButtonExportFile)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_A_LINE, &CDataForm::OnLvnColumnClickListALine)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_LIST_B_LINE, &CDataForm::OnLvnColumnClickListBLine)
	ON_BN_CLICKED(IDC_BUTTON_USER_SELECT, &CDataForm::OnBnClickedButtonUserSelect)
	ON_BN_CLICKED(IDC_BUTTON_FACTORY_CONTROL, &CDataForm::OnBnClickedButtonFactoryControl)
	ON_EN_CHANGE(IDC_EDIT_SEARCH, &CDataForm::OnEnChangeEditSearch)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_BASKET_LIST, &CDataForm::OnNMCustomdrawBasketList)
	ON_CBN_SELCHANGE(IDC_COMBO_A_LINE, &CDataForm::OnSelchangeComboALine)
	ON_CBN_SELCHANGE(IDC_COMBO_B_LINE, &CDataForm::OnSelchangeComboBLine)
	ON_CBN_SELCHANGE(IDC_COMBO_A_COMPONENT, &CDataForm::OnSelchangeComboAComponent)
	ON_CBN_SELCHANGE(IDC_COMBO_B_COMPONENT, &CDataForm::OnSelchangeComboBComponent)
END_MESSAGE_MAP()

// CDataForm 메시지 처리기

BOOL CDataForm::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 회사 로고 표시
	m_ctrlLogo.SetBitmap(LoadBitmap(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDB_COMPANY_LOGO)));

	m_ctrlEditSearch.SetCueBanner(_T("ex) [2025년] 전체 데이터"));

	srand((unsigned int)time(NULL));

	// 날짜 트리 구성
	HTREEITEM h2024 = m_ctrlDateTree.InsertItem(_T("2024년"));
	HTREEITEM h2024_8 = m_ctrlDateTree.InsertItem(_T("8월"), h2024);
	m_ctrlDateTree.InsertItem(_T("15일"), h2024_8);
	m_ctrlDateTree.InsertItem(_T("16일"), h2024_8);

	HTREEITEM h2025 = m_ctrlDateTree.InsertItem(_T("2025년"));

	HTREEITEM h2025_9 = m_ctrlDateTree.InsertItem(_T("9월"), h2025);
	m_ctrlDateTree.InsertItem(_T("27일"), h2025_9);
	m_ctrlDateTree.InsertItem(_T("28일"), h2025_9);
	m_ctrlDateTree.InsertItem(_T("29일"), h2025_9);
	m_ctrlDateTree.InsertItem(_T("30일"), h2025_9);

	HTREEITEM h2025_10 = m_ctrlDateTree.InsertItem(_T("10월"), h2025);
	m_ctrlDateTree.InsertItem(_T("1일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("2일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("13일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("14일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("15일"), h2025_10);
	m_ctrlDateTree.InsertItem(_T("16일"), h2025_10);

	m_ctrlDateTree.Expand(h2024, TVE_EXPAND);
	m_ctrlDateTree.Expand(h2025, TVE_EXPAND);

	m_ctrlListALine.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);
	m_ctrlListBLine.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_CHECKBOXES);
	m_ctrlBasketList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	m_ctrlBasketList.InsertColumn(0, _T("요청 항목"), LVCFMT_LEFT, 320);

	SetProductViewColumns();

	return TRUE;
}

void CDataForm::UpdateOriginalBasketData()
{
	m_originalBasketData.RemoveAll();

	// 전송 바구니의 현재 목록을 검색용 원본으로 저장
	for (int i = 0; i < m_ctrlBasketList.GetItemCount(); i++)
	{
		m_originalBasketData.Add(m_ctrlBasketList.GetItemText(i, 0));
	}
}

void CDataForm::SetProductViewColumns()
{
	while (m_ctrlListALine.DeleteColumn(0));
	while (m_ctrlListBLine.DeleteColumn(0));

	// A-Line 컬럼 설정
	m_ctrlListALine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);
	m_ctrlListALine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100);
	m_ctrlListALine.InsertColumn(2, _T("생산량"), LVCFMT_RIGHT, 50);
	m_ctrlListALine.InsertColumn(3, _T("불량"), LVCFMT_RIGHT, 50);
	m_ctrlListALine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 50);

	// B-Line 컬럼 설정
	m_ctrlListBLine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);
	m_ctrlListBLine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100);
	m_ctrlListBLine.InsertColumn(2, _T("생산량"), LVCFMT_RIGHT, 50);
	m_ctrlListBLine.InsertColumn(3, _T("불량"), LVCFMT_RIGHT, 50);
	m_ctrlListBLine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 50);
}


void CDataForm::SetSummaryViewColumns(CString strHeader)
{
	while (m_ctrlListALine.DeleteColumn(0));
	while (m_ctrlListBLine.DeleteColumn(0));

	// A-Line 컬럼 설정
	m_ctrlListALine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);
	m_ctrlListALine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100);
	m_ctrlListALine.InsertColumn(2, strHeader, LVCFMT_RIGHT, 80);
	m_ctrlListALine.InsertColumn(3, _T("총 불량"), LVCFMT_RIGHT, 80);
	m_ctrlListALine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 80);

	// B-Line 컬럼 설정
	m_ctrlListBLine.InsertColumn(0, _T("생산품"), LVCFMT_CENTER, 100);
	m_ctrlListBLine.InsertColumn(1, _T("생산 부품"), LVCFMT_CENTER, 100);
	m_ctrlListBLine.InsertColumn(2, strHeader, LVCFMT_RIGHT, 80);
	m_ctrlListBLine.InsertColumn(3, _T("총 불량"), LVCFMT_RIGHT, 80);
	m_ctrlListBLine.InsertColumn(4, _T("합계"), LVCFMT_RIGHT, 80);
}


void CDataForm::OnTvnSelchangedDateTree(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	*pResult = 0;

	// 사용자가 직접 선택한 항목만 저장
	if ((pNMTreeView->action & TVC_BYMOUSE) || (pNMTreeView->action & TVC_BYKEYBOARD))
	{
		m_hUserSelectedItem = pNMTreeView->itemNew.hItem;
	}

	if (m_hUserSelectedItem == NULL) return;

	m_ctrlListALine.DeleteAllItems();
	m_ctrlListBLine.DeleteAllItems();

	UpdateDataView(m_hUserSelectedItem);
}

void CDataForm::UpdateDataView(HTREEITEM hSelectedItem)
{
	HTREEITEM hParent = m_ctrlDateTree.GetParentItem(hSelectedItem);
	HTREEITEM hGrandParent = (hParent != NULL) ? m_ctrlDateTree.GetParentItem(hParent) : NULL;

	m_originalDataA.clear();
	m_originalDataB.clear();

	CDatabase db;
	CRecordset rs(&db);
	CString sDsn = _T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;");
	CString sql;

	try
	{
		db.OpenEx(sDsn, CDatabase::noOdbcDialog);

		if (hGrandParent != NULL) // 일 선택
		{
			SetProductViewColumns();
			int nYear = _ttoi(m_ctrlDateTree.GetItemText(hGrandParent));
			int nMonth = _ttoi(m_ctrlDateTree.GetItemText(hParent));
			int nDay = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

			// 오늘 수치는 실시간 기록을 합산해야 하므로 날짜를 비교
			CTime selectedDate(nYear, nMonth, nDay, 0, 0, 0);
			CTime currentDate = CTime::GetCurrentTime();

			// 시각을 0으로 맞춰 날짜만 비교
			CTime today(currentDate.GetYear(), currentDate.GetMonth(), currentDate.GetDay(), 0, 0, 0);

			if (selectedDate == today)
			{
				// 오늘: 일별 집계(snapshot)와 실시간 검출 기록(detection_log)을 합산

				// "제품명|부품명"을 키로 합산
				std::map<CString, CDataFormViewData> dailyDataMap;

				// 1. 일별 집계에서 오늘 수치 조회
				sql = _T("SELECT device_name, component_name, quantity, defective, total FROM components_daily_snapshot WHERE snap_date = CURDATE()");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("quantity"), data.sQuantity);
					rs.GetFieldValue(_T("defective"), data.sDefective);

					CString key = data.sDeviceName + _T("|") + data.sComponentName;
					dailyDataMap[key] = data;
					rs.MoveNext();
				}
				rs.Close();

				// 2. 실시간 검출 기록 조회 (제품명은 product_name 사용)
				sql = _T("SELECT product_name, component_name, object_type, COUNT(*) as cnt FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY product_name, component_name, object_type");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CString productName, componentName, objectType, strCnt;
					rs.GetFieldValue(_T("product_name"), productName);
					rs.GetFieldValue(_T("component_name"), componentName);
					rs.GetFieldValue(_T("object_type"), objectType);
					rs.GetFieldValue(_T("cnt"), strCnt);

					CString key = productName + _T("|") + componentName;
					int count = _ttoi(strCnt);

					// 3. 정상과 불량을 나누어 더함
					if (objectType == _T("normal"))
					{
						int current_q = _ttoi(dailyDataMap[key].sQuantity);
						dailyDataMap[key].sQuantity.Format(_T("%d"), current_q + count);
					}
					else if (objectType == _T("defective"))
					{
						int current_d = _ttoi(dailyDataMap[key].sDefective);
						dailyDataMap[key].sDefective.Format(_T("%d"), current_d + count);
					}

					// 일별 집계에 없던 제품은 이름을 새로 설정
					dailyDataMap[key].sDeviceName = productName;
					dailyDataMap[key].sComponentName = componentName;

					rs.MoveNext();
				}
				rs.Close();

				// 4. 합산 결과를 목록 데이터로 옮김
				for (std::map<CString, CDataFormViewData>::iterator it = dailyDataMap.begin(); it != dailyDataMap.end(); ++it)
				{
					CDataFormViewData finalData = it->second;
					int quantity = _ttoi(finalData.sQuantity);
					int defective = _ttoi(finalData.sDefective);
					finalData.sTotal.Format(_T("%d"), quantity + defective);

					if (finalData.sDeviceName == _T("노트북") || finalData.sDeviceName == _T("TV"))
						m_originalDataA.push_back(finalData);
					else
						m_originalDataB.push_back(finalData);
				}
			}
			else
			{
				// 지난 날짜: 일별 집계만 조회
				CString strDate;
				strDate.Format(_T("%04d-%02d-%02d"), nYear, nMonth, nDay);
				sql.Format(_T("SELECT device_name, component_name, quantity, defective, total FROM components_daily_snapshot WHERE snap_date = '%s'"), strDate);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("quantity"), data.sQuantity);
					rs.GetFieldValue(_T("defective"), data.sDefective);
					rs.GetFieldValue(_T("total"), data.sTotal);

					if (data.sDeviceName == _T("노트북") || data.sDeviceName == _T("TV"))
						m_originalDataA.push_back(data);
					else
						m_originalDataB.push_back(data);

					rs.MoveNext();
				}
				rs.Close();
			}
		}
		else if (hParent != NULL) // 월 선택
		{
			SetSummaryViewColumns(_T("월 총생산량"));
			int nYear = _ttoi(m_ctrlDateTree.GetItemText(hParent));
			int nMonth = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

			CTime currentDate = CTime::GetCurrentTime();
			bool isCurrentMonth = (nYear == currentDate.GetYear() && nMonth == currentDate.GetMonth());

			if (isCurrentMonth)
			{
				// 이번 달: 어제까지의 집계와 오늘의 실시간 기록을 합산
				std::map<CString, CDataFormViewData> monthlyDataMap;

				// 1. 이번 달 어제까지의 집계 조회
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def FROM components_daily_snapshot WHERE YEAR(snap_date) = %d AND MONTH(snap_date) = %d AND DAY(snap_date) < DAY(CURDATE()) GROUP BY device_name, component_name"), nYear, nMonth);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);

					CString key = data.sDeviceName + _T("|") + data.sComponentName;
					monthlyDataMap[key] = data;
					rs.MoveNext();
				}
				rs.Close();

				// 2. 오늘의 실시간 기록을 더함
				sql = _T("SELECT product_name, component_name, object_type, COUNT(*) as cnt FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY product_name, component_name, object_type");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CString productName, componentName, objectType, strCnt;
					rs.GetFieldValue(_T("product_name"), productName);
					rs.GetFieldValue(_T("component_name"), componentName);
					rs.GetFieldValue(_T("object_type"), objectType);
					rs.GetFieldValue(_T("cnt"), strCnt);

					CString key = productName + _T("|") + componentName;
					int count = _ttoi(strCnt);

					if (objectType == _T("normal"))
					{
						int current_q = _ttoi(monthlyDataMap[key].sQuantity);
						monthlyDataMap[key].sQuantity.Format(_T("%d"), current_q + count);
					}
					else if (objectType == _T("defective"))
					{
						int current_d = _ttoi(monthlyDataMap[key].sDefective);
						monthlyDataMap[key].sDefective.Format(_T("%d"), current_d + count);
					}
					monthlyDataMap[key].sDeviceName = productName;
					monthlyDataMap[key].sComponentName = componentName;
					rs.MoveNext();
				}
				rs.Close();

				// 3. 합산 결과를 목록 데이터로 옮김
				for (std::map<CString, CDataFormViewData>::iterator it = monthlyDataMap.begin(); it != monthlyDataMap.end(); ++it)
				{
					CDataFormViewData finalData = it->second;
					int quantity = _ttoi(finalData.sQuantity);
					int defective = _ttoi(finalData.sDefective);
					finalData.sTotal.Format(_T("%d"), quantity + defective);

					if (finalData.sDeviceName.Find(_T("노트북")) != -1 || finalData.sDeviceName.Find(_T("TV")) != -1)
						m_originalDataA.push_back(finalData);
					else
						m_originalDataB.push_back(finalData);
				}
			}
			else
			{
				// 지난 달: 일별 집계만 조회
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def, SUM(total) AS tot FROM components_daily_snapshot WHERE YEAR(snap_date) = %d AND MONTH(snap_date) = %d GROUP BY device_name, component_name"), nYear, nMonth);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);
					rs.GetFieldValue(_T("tot"), data.sTotal);

					if (data.sDeviceName.Find(_T("노트북")) != -1 || data.sDeviceName.Find(_T("TV")) != -1)
						m_originalDataA.push_back(data);
					else
						m_originalDataB.push_back(data);

					rs.MoveNext();
				}
				rs.Close();
			}
			}
		else // 연 선택
		{
			SetSummaryViewColumns(_T("년 총생산량"));
			int nYear = _ttoi(m_ctrlDateTree.GetItemText(hSelectedItem));

			CTime currentDate = CTime::GetCurrentTime();
			bool isCurrentYear = (nYear == currentDate.GetYear());

			if (isCurrentYear)
			{
				// 올해: 어제까지의 집계와 오늘의 실시간 기록을 합산
				std::map<CString, CDataFormViewData> yearlyDataMap;

				// 1. 올해 어제까지의 집계 조회
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def FROM components_daily_snapshot WHERE YEAR(snap_date) = %d AND snap_date < CURDATE() GROUP BY device_name, component_name"), nYear);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);

					CString key = data.sDeviceName + _T("|") + data.sComponentName;
					yearlyDataMap[key] = data;
					rs.MoveNext();
				}
				rs.Close();

				// 2. 오늘의 실시간 기록을 더함
				sql = _T("SELECT product_name, component_name, object_type, COUNT(*) as cnt FROM detection_log WHERE DATE(detected_at) = CURDATE() GROUP BY product_name, component_name, object_type");
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);
				while (!rs.IsEOF())
				{
					CString productName, componentName, objectType, strCnt;
					rs.GetFieldValue(_T("product_name"), productName);
					rs.GetFieldValue(_T("component_name"), componentName);
					rs.GetFieldValue(_T("object_type"), objectType);
					rs.GetFieldValue(_T("cnt"), strCnt);

					CString key = productName + _T("|") + componentName;
					int count = _ttoi(strCnt);

					if (objectType == _T("normal"))
					{
						int current_q = _ttoi(yearlyDataMap[key].sQuantity);
						yearlyDataMap[key].sQuantity.Format(_T("%d"), current_q + count);
					}
					else if (objectType == _T("defective"))
					{
						int current_d = _ttoi(yearlyDataMap[key].sDefective);
						yearlyDataMap[key].sDefective.Format(_T("%d"), current_d + count);
					}
					yearlyDataMap[key].sDeviceName = productName;
					yearlyDataMap[key].sComponentName = componentName;
					rs.MoveNext();
				}
				rs.Close();

				// 3. 합산 결과를 목록 데이터로 옮김
				for (std::map<CString, CDataFormViewData>::iterator it = yearlyDataMap.begin(); it != yearlyDataMap.end(); ++it)
				{
					CDataFormViewData finalData = it->second;
					int quantity = _ttoi(finalData.sQuantity);
					int defective = _ttoi(finalData.sDefective);
					finalData.sTotal.Format(_T("%d"), quantity + defective);

					if (finalData.sDeviceName.Find(_T("TV")) != -1 || finalData.sDeviceName.Find(_T("노트북")) != -1)
						m_originalDataA.push_back(finalData);
					else
						m_originalDataB.push_back(finalData);
				}
			}
			else
			{
				// 지난 연도: 일별 집계만 조회
				sql.Format(_T("SELECT device_name, component_name, SUM(quantity) AS qty, SUM(defective) AS def, SUM(total) AS tot FROM components_daily_snapshot WHERE YEAR(snap_date) = %d GROUP BY device_name, component_name"), nYear);
				rs.Open(CRecordset::forwardOnly, sql, CRecordset::readOnly);

				while (!rs.IsEOF())
				{
					CDataFormViewData data;
					rs.GetFieldValue(_T("device_name"), data.sDeviceName);
					rs.GetFieldValue(_T("component_name"), data.sComponentName);
					rs.GetFieldValue(_T("qty"), data.sQuantity);
					rs.GetFieldValue(_T("def"), data.sDefective);
					rs.GetFieldValue(_T("tot"), data.sTotal);

					if (data.sDeviceName.Find(_T("TV")) != -1 || data.sDeviceName.Find(_T("노트북")) != -1)
						m_originalDataA.push_back(data);
					else
						m_originalDataB.push_back(data);

					rs.MoveNext();
				}
				rs.Close();
			}
		}
	}
	catch (CDBException* e)
	{
		AfxMessageBox(_T("DB 조회 중 오류 발생: ") + e->m_strError);
		e->Delete();
	}

	if (db.IsOpen()) db.Close();

	PopulateCategoryCombos();
}

bool CompareKoreanFirst(const CString& a, const CString& b)
{
	return lstrcmpiW(a, b) < 0;
}

void CDataForm::PopulateCategoryCombos()
{
	m_comboALine.ResetContent();
	m_comboBLine.ResetContent();

	std::set<CString> setCategoriesA, setCategoriesB;
	for (const auto& data : m_originalDataA)
	{
		setCategoriesA.insert(data.sDeviceName);
	}
	for (const auto& data : m_originalDataB)
	{
		setCategoriesB.insert(data.sDeviceName);
	}

	std::vector<CString> vecCategoriesA(setCategoriesA.begin(), setCategoriesA.end());
	std::vector<CString> vecCategoriesB(setCategoriesB.begin(), setCategoriesB.end());

	std::sort(vecCategoriesA.begin(), vecCategoriesA.end(), CompareKoreanFirst);
	std::sort(vecCategoriesB.begin(), vecCategoriesB.end(), CompareKoreanFirst);

	m_comboALine.AddString(_T("전체"));
	m_comboBLine.AddString(_T("전체"));

	for (const auto& category : vecCategoriesA)
	{
		m_comboALine.AddString(category);
	}
	for (const auto& category : vecCategoriesB)
	{
		m_comboBLine.AddString(category);
	}

	m_comboALine.SetCurSel(0);
	m_comboBLine.SetCurSel(0);

	// 생산품 목록을 채운 뒤 생산 부품 목록과 필터를 차례로 갱신
	PopulateComponentCombos(m_comboAComponent, m_originalDataA, _T(""));
	PopulateComponentCombos(m_comboBComponent, m_originalDataB, _T(""));
	ApplyFilter();
}

// A라인 생산품 선택 변경
void CDataForm::OnSelchangeComboALine()
{
	// 선택한 생산품에 맞는 부품 목록으로 갱신
	CString selectedProduct;
	int nCurSel = m_comboALine.GetCurSel();
	if (nCurSel > 0) // 0번은 '전체'
	{
		m_comboALine.GetLBText(nCurSel, selectedProduct);
	}
	PopulateComponentCombos(m_comboAComponent, m_originalDataA, selectedProduct);

	ApplyFilter();
}

// B라인 생산품 선택 변경
void CDataForm::OnSelchangeComboBLine()
{
	CString selectedProduct;
	int nCurSel = m_comboBLine.GetCurSel();
	if (nCurSel > 0)
	{
		m_comboBLine.GetLBText(nCurSel, selectedProduct);
	}
	PopulateComponentCombos(m_comboBComponent, m_originalDataB, selectedProduct);
	ApplyFilter();
}

void CDataForm::OnSelchangeComboAComponent()
{
	ApplyFilter();
}

void CDataForm::OnSelchangeComboBComponent()
{
	ApplyFilter();
}

void CDataForm::PopulateComponentCombos(CComboBox& componentCombo, const std::vector<CDataFormViewData>& originalData, const CString& selectedProduct)
{
	componentCombo.ResetContent();

	std::set<CString> setComponents;
	for (const auto& data : originalData)
	{
		// '전체'이거나 선택한 생산품과 일치하는 부품만 추출
		if (selectedProduct.IsEmpty() || data.sDeviceName == selectedProduct)
		{
			setComponents.insert(data.sComponentName);
		}
	}

	std::vector<CString> vecComponents(setComponents.begin(), setComponents.end());
	std::sort(vecComponents.begin(), vecComponents.end(), CompareKoreanFirst);

	componentCombo.AddString(_T("전체"));
	for (const auto& component : vecComponents)
	{
		componentCombo.AddString(component);
	}
	componentCombo.SetCurSel(0);
}

void CDataForm::ApplyFilter()
{
	// A라인
	m_ctrlListALine.SetRedraw(FALSE);
	m_ctrlListALine.DeleteAllItems();

	CString selectedProductA, selectedComponentA;
	int nProductSelA = m_comboALine.GetCurSel();
	int nComponentSelA = m_comboAComponent.GetCurSel();

	// '전체'가 아닐 때만 선택한 이름을 가져옴
	if (nProductSelA > 0) m_comboALine.GetLBText(nProductSelA, selectedProductA);
	if (nComponentSelA > 0) m_comboAComponent.GetLBText(nComponentSelA, selectedComponentA);

	int nIndexA = 0;
	for (const auto& data : m_originalDataA)
	{
		// 생산품과 생산 부품 조건을 모두 만족하는 항목만 표시
		bool bProductMatch = (nProductSelA == 0 || data.sDeviceName == selectedProductA);
		bool bComponentMatch = (nComponentSelA == 0 || data.sComponentName == selectedComponentA);

		if (bProductMatch && bComponentMatch)
		{
			m_ctrlListALine.InsertItem(nIndexA, data.sDeviceName);
			m_ctrlListALine.SetItemText(nIndexA, 1, data.sComponentName);
			m_ctrlListALine.SetItemText(nIndexA, 2, data.sQuantity);
			m_ctrlListALine.SetItemText(nIndexA, 3, data.sDefective);
			m_ctrlListALine.SetItemText(nIndexA, 4, data.sTotal);
			nIndexA++;
		}
	}
	m_ctrlListALine.SetRedraw(TRUE);
	m_ctrlListALine.Invalidate();


	// B라인
	m_ctrlListBLine.SetRedraw(FALSE);
	m_ctrlListBLine.DeleteAllItems();

	CString selectedProductB, selectedComponentB;
	int nProductSelB = m_comboBLine.GetCurSel();
	int nComponentSelB = m_comboBComponent.GetCurSel();

	if (nProductSelB > 0) m_comboBLine.GetLBText(nProductSelB, selectedProductB);
	if (nComponentSelB > 0) m_comboBComponent.GetLBText(nComponentSelB, selectedComponentB);

	int nIndexB = 0;
	for (const auto& data : m_originalDataB)
	{
		bool bProductMatch = (nProductSelB == 0 || data.sDeviceName == selectedProductB);
		bool bComponentMatch = (nComponentSelB == 0 || data.sComponentName == selectedComponentB);

		if (bProductMatch && bComponentMatch)
		{
			m_ctrlListBLine.InsertItem(nIndexB, data.sDeviceName);
			m_ctrlListBLine.SetItemText(nIndexB, 1, data.sComponentName);
			m_ctrlListBLine.SetItemText(nIndexB, 2, data.sQuantity);
			m_ctrlListBLine.SetItemText(nIndexB, 3, data.sDefective);
			m_ctrlListBLine.SetItemText(nIndexB, 4, data.sTotal);
			nIndexB++;
		}
	}
	m_ctrlListBLine.SetRedraw(TRUE);
	m_ctrlListBLine.Invalidate();
}

void CDataForm::OnBnClickedButtonAddAll()
{
	if (m_hUserSelectedItem == NULL)
	{
		AfxMessageBox(_T("전송창에 담을 날짜를 먼저 선택해주세요."));
		return;
	}
	CString strDateText = GetFullPath(m_hUserSelectedItem);

	CString strBasketItem;
	strBasketItem.Format(_T("[%s] 전체 데이터"), strDateText);

	// 같은 항목이 이미 있으면 추가하지 않음
	for (int i = 0; i < m_ctrlBasketList.GetItemCount(); i++)
	{
		if (m_ctrlBasketList.GetItemText(i, 0) == strBasketItem)
		{
			AfxMessageBox(strBasketItem + _T("\n\n항목은 중복된 데이터라서 추가하지 않았습니다."));
			return;
		}
	}

	// 화면 목록과 실제 데이터에 함께 추가
	m_ctrlBasketList.InsertItem(0, strBasketItem);

	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++)
	{
		BasketData data = { strDateText, _T("A-Line"),
							m_ctrlListALine.GetItemText(i, 0), m_ctrlListALine.GetItemText(i, 1),
							m_ctrlListALine.GetItemText(i, 2), m_ctrlListALine.GetItemText(i, 3),
							m_ctrlListALine.GetItemText(i, 4) };
		m_basketItems.push_back(data);
	}
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++)
	{
		BasketData data = { strDateText, _T("B-Line"),
							m_ctrlListBLine.GetItemText(i, 0), m_ctrlListBLine.GetItemText(i, 1),
							m_ctrlListBLine.GetItemText(i, 2), m_ctrlListBLine.GetItemText(i, 3),
							m_ctrlListBLine.GetItemText(i, 4) };
		// product가 비어 있으면 '전체 데이터' 항목으로 구분
		data.product = _T("");
		m_basketItems.push_back(data);
	}

	UpdateOriginalBasketData();
	m_ctrlDateTree.SelectItem(NULL);
	m_hUserSelectedItem = NULL;
}

void CDataForm::OnBnClickedButtonAddSelected()
{
	if (m_hUserSelectedItem == NULL)
	{
		AfxMessageBox(_T("날짜를 선택해주세요."));
		return;
	}

	bool bIsAnyItemSelected = false;
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++) { if (m_ctrlListALine.GetCheck(i)) { bIsAnyItemSelected = true; break; } }
	if (!bIsAnyItemSelected) { for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++) { if (m_ctrlListBLine.GetCheck(i)) { bIsAnyItemSelected = true; break; } } }
	if (!bIsAnyItemSelected) { AfxMessageBox(_T("전송창에 담을 항목을 체크해주세요.")); return; }

	CString strDateText = GetFullPath(m_hUserSelectedItem);

	CStringArray duplicatedItems; // 중복되어 추가하지 않은 항목

	// A라인
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++)
	{
		if (m_ctrlListALine.GetCheck(i))
		{
			CString strProductText = m_ctrlListALine.GetItemText(i, 0);
			CString strComponentText = m_ctrlListALine.GetItemText(i, 1);
			CString strBasketItem;
			strBasketItem.Format(_T("[%s] A-Line %s (%s) 데이터"), strDateText, strProductText, strComponentText);

			bool isDuplicated = false;
			for (int j = 0; j < m_ctrlBasketList.GetItemCount(); j++)
			{
				if (m_ctrlBasketList.GetItemText(j, 0) == strBasketItem)
				{
					isDuplicated = true;
					duplicatedItems.Add(strBasketItem);
					break;
				}
			}

			if (!isDuplicated)
			{
				m_ctrlBasketList.InsertItem(0, strBasketItem);

				BasketData data;
				data.date = strDateText;
				data.line = _T("A-Line");
				data.product = m_ctrlListALine.GetItemText(i, 0);
				data.component = m_ctrlListALine.GetItemText(i, 1);
				data.quantity = m_ctrlListALine.GetItemText(i, 2);
				data.defective = m_ctrlListALine.GetItemText(i, 3);
				data.total = m_ctrlListALine.GetItemText(i, 4);
				m_basketItems.push_back(data);
			}
		}
	}

	// B라인
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++)
	{
		if (m_ctrlListBLine.GetCheck(i))
		{
			CString strProductText = m_ctrlListBLine.GetItemText(i, 0);
			CString strComponentText = m_ctrlListBLine.GetItemText(i, 1);
			CString strBasketItem;
			strBasketItem.Format(_T("[%s] B-Line %s (%s) 데이터"), strDateText, strProductText, strComponentText);

			bool isDuplicated = false;
			for (int j = 0; j < m_ctrlBasketList.GetItemCount(); j++)
			{
				if (m_ctrlBasketList.GetItemText(j, 0) == strBasketItem)
				{
					isDuplicated = true;
					duplicatedItems.Add(strBasketItem);
					break;
				}
			}

			if (!isDuplicated)
			{
				m_ctrlBasketList.InsertItem(0, strBasketItem);

				BasketData data;
				data.date = strDateText;
				data.line = _T("B-Line");
				data.product = m_ctrlListBLine.GetItemText(i, 0);
				data.component = m_ctrlListBLine.GetItemText(i, 1);
				data.quantity = m_ctrlListBLine.GetItemText(i, 2);
				data.defective = m_ctrlListBLine.GetItemText(i, 3);
				data.total = m_ctrlListBLine.GetItemText(i, 4);
				m_basketItems.push_back(data);
			}
		}
	}

	// 중복된 항목이 있으면 사용자에게 안내
	if (duplicatedItems.GetSize() > 0)
	{
		CString message = _T("다음 항목은 중복된 데이터라서 추가하지 않았습니다:\n\n");
		for (INT_PTR i = 0; i < duplicatedItems.GetSize(); i++)
		{
			message += duplicatedItems.GetAt(i) + _T("\n");
		}
		AfxMessageBox(message);
	}

	UpdateOriginalBasketData();

	// 추가가 끝나면 체크박스 해제
	for (int i = 0; i < m_ctrlListALine.GetItemCount(); i++) m_ctrlListALine.SetCheck(i, FALSE);
	for (int i = 0; i < m_ctrlListBLine.GetItemCount(); i++) m_ctrlListBLine.SetCheck(i, FALSE);
}


void CDataForm::OnBnClickedButtonSendMail()
{
	// 1. 첨부할 CSV 파일 선택
	CString strFilter = _T("CSV 파일 (*.csv)|*.csv|모든 파일 (*.*)|*.*||");
	CFileDialog fileDlg(TRUE, _T("csv"), NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, strFilter, this);

	if (fileDlg.DoModal() != IDOK)
	{
		return;
	}
	CString strAttachmentPath = fileDlg.GetPathName();

	// 2. 받는 사람 이메일 입력
	CEmailDialog emailDlg;
	if (emailDlg.DoModal() != IDOK)
	{
		return;
	}

	// 3. 결과를 기록할 시스템 로그 창 가져오기
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	COutputWnd* pOutputWnd = nullptr;
	if (pMainFrame != nullptr)
	{
		pOutputWnd = pMainFrame->GetOutputWnd();
	}

	// 4. 메일 발송
	CDataManager dataManager;
	CString strReason;
	if (dataManager.SendMail(strAttachmentPath, emailDlg.m_recipient, strReason))
	{
		AfxMessageBox(_T("메일을 성공적으로 발송했습니다."));

		// 성공 로그 (시각은 AddLog에서 추가)
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			logMessage.Format(_T("메일 전송 성공. 수신자: %s, 첨부파일: %s"), emailDlg.m_recipient, strAttachmentPath);
			pOutputWnd->AddLog(logMessage);
		}
	}
	else
	{
		CString strMessage;
		strMessage.Format(_T("메일 발송에 실패했습니다.\n\n이유: %s"), strReason);
		AfxMessageBox(strMessage);

		// 실패 로그
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			logMessage.Format(_T("메일 전송 실패. 수신자: %s, 사유: %s"), emailDlg.m_recipient, strReason);
			pOutputWnd->AddLog(logMessage);
		}
	}
}


CString CDataForm::GetFullPath(HTREEITEM hItem)
{
	CString strPath = _T("");
	CString strTemp = _T("");
	if (hItem == NULL) return strPath;
	while (hItem != NULL)
	{
		strTemp = m_ctrlDateTree.GetItemText(hItem);
		if (strPath.IsEmpty())
		{
			strPath = strTemp;
		}
		else
		{
			strPath = strTemp + _T(" ") + strPath;
		}
		hItem = m_ctrlDateTree.GetParentItem(hItem);
	}
	return strPath;
}

void CDataForm::OnBnClickedButtonDeleteSelected()
{
	// 1. 검색 중에는 화면 순서가 원본과 다르므로 위치 대신 텍스트로 삭제 대상을 저장
	CStringArray itemsToDelete;
	POSITION pos = m_ctrlBasketList.GetFirstSelectedItemPosition();
	if (pos != NULL)
	{
		while (pos)
		{
			int nItem = m_ctrlBasketList.GetNextSelectedItem(pos);
			itemsToDelete.Add(m_ctrlBasketList.GetItemText(nItem, 0));
		}
	}

	if (itemsToDelete.IsEmpty())
	{
		return;
	}

	// 2. 실제 데이터에서 삭제 (뒤에서부터 지워야 인덱스가 밀리지 않음)
	for (int i = m_basketItems.size() - 1; i >= 0; i--)
	{
		const auto& item = m_basketItems[i];
		CString itemText;

		// 목록에 표시된 것과 같은 형식으로 텍스트 생성
		if (item.product.IsEmpty()) // 전체 데이터
		{
			itemText.Format(_T("[%s] 전체 데이터"), item.date);
		}
		else // 개별 데이터
		{
			itemText.Format(_T("[%s] %s %s (%s) 데이터"), item.date, item.line, item.product, item.component);
		}

		for (INT_PTR j = 0; j < itemsToDelete.GetSize(); j++)
		{
			if (itemText == itemsToDelete.GetAt(j))
			{
				m_basketItems.erase(m_basketItems.begin() + i);
				break;
			}
		}
	}

	// 3. 검색용 원본 목록에서도 삭제
	for (int i = m_originalBasketData.GetCount() - 1; i >= 0; i--)
	{
		CString itemText = m_originalBasketData.GetAt(i);
		for (INT_PTR j = 0; j < itemsToDelete.GetSize(); j++)
		{
			if (itemText == itemsToDelete.GetAt(j))
			{
				m_originalBasketData.RemoveAt(i);
				break;
			}
		}
	}

	// 4. 현재 검색어를 기준으로 화면 갱신
	OnEnChangeEditSearch();
}

void CDataForm::OnLvnKeydownBasketList(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if (pLVKeyDow->wVKey == VK_DELETE)
	{
		OnBnClickedButtonDeleteSelected();
	}
	*pResult = 0;
}

void CDataForm::OnBnClickedButtonExportFile()
{
	if (m_basketItems.empty())
	{
		AfxMessageBox(_T("내보낼 항목이 없습니다. 먼저 항목을 바구니에 담아주세요."));
		return;
	}

	CString strFilter = _T("CSV 파일 (*.csv)|*.csv|모든 파일 (*.*)|*.*||");
	CFileDialog dlg(FALSE, _T("csv"), _T("ExportedData.csv"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, strFilter, this);

	if (dlg.DoModal() != IDOK)
	{
		return;
	}

	// 결과를 기록할 시스템 로그 창 가져오기
	CMainFrame* pMainFrame = (CMainFrame*)AfxGetMainWnd();
	COutputWnd* pOutputWnd = nullptr;
	if (pMainFrame != nullptr)
	{
		pOutputWnd = pMainFrame->GetOutputWnd();
	}


	CFile file;
	if (file.Open(dlg.GetPathName(), CFile::modeCreate | CFile::modeWrite))
	{
		// Excel에서 한글이 깨지지 않도록 UTF-8 BOM 추가
		const unsigned char bom[] = { 0xEF, 0xBB, 0xBF };
		file.Write(bom, sizeof(bom));

		CString strHeaderLine = _T("날짜,라인,생산품,생산 부품,생산량,불량,합계\r\n");
		CT2A utf8Header(strHeaderLine, CP_UTF8);
		file.Write((LPCSTR)utf8Header, strlen((LPCSTR)utf8Header));

		for (const auto& item : m_basketItems)
		{
			CString date = item.date; date.Replace(_T("\""), _T("\"\""));
			CString product = item.product; product.Replace(_T("\""), _T("\"\""));
			CString component = item.component; component.Replace(_T("\""), _T("\"\""));

			CString strLine;
			strLine.Format(_T("\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\"\r\n"),
				date, item.line, product, component, item.quantity, item.defective, item.total);

			CT2A utf8Line(strLine, CP_UTF8);
			file.Write((LPCSTR)utf8Line, strlen((LPCSTR)utf8Line));
		}

		file.Close();

		AfxMessageBox(_T("CSV 파일 내보내기를 완료했으며, 요청 바구니를 비웠습니다."));

		// 성공 로그 (시각은 AddLog에서 추가)
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			logMessage.Format(_T("파일 내보내기 성공. 경로: %s"), dlg.GetPathName());
			pOutputWnd->AddLog(logMessage);
		}

		// 저장이 끝나면 화면 목록과 실제 데이터 비우기
		m_ctrlBasketList.DeleteAllItems();
		m_basketItems.clear();
	}
	else
	{
		AfxMessageBox(_T("파일을 저장하는 데 실패했습니다."));

		// 실패 로그
		if (pOutputWnd != nullptr)
		{
			CString logMessage;
			logMessage.Format(_T("파일 내보내기 실패. 경로: %s"), dlg.GetPathName());
			pOutputWnd->AddLog(logMessage);
		}
	}
}


// 목록 정렬용 비교 함수
int CALLBACK CDataForm::CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	CListCtrl* pListCtrl = (CListCtrl*)lParamSort;
	int nSortColumn = (int)(pListCtrl->GetDlgCtrlID() == IDC_LIST_A_LINE ?
		((CDataForm*)pListCtrl->GetParent())->m_nSortColumnA : ((CDataForm*)pListCtrl->GetParent())->m_nSortColumnB);
	bool bAscending = (pListCtrl->GetDlgCtrlID() == IDC_LIST_A_LINE ?
		((CDataForm*)pListCtrl->GetParent())->m_bSortAscendingA : ((CDataForm*)pListCtrl->GetParent())->m_bSortAscendingB);

	CString strItem1 = pListCtrl->GetItemText(lParam1, nSortColumn);
	CString strItem2 = pListCtrl->GetItemText(lParam2, nSortColumn);

	int result = 0;
	// 첫 번째 열(제품명)은 문자열, 나머지는 숫자로 비교
	if (nSortColumn == 0)
	{
		result = strItem1.Compare(strItem2);
	}
	else
	{
		int num1 = _ttoi(strItem1);
		int num2 = _ttoi(strItem2);
		if (num1 < num2) result = -1;
		else if (num1 > num2) result = 1;
		else result = 0;
	}

	return bAscending ? result : -result;
}


// A라인 열 제목 클릭 시 정렬
void CDataForm::OnLvnColumnClickListALine(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	if (m_nSortColumnA == pNMLV->iSubItem)
	{
		// 같은 열을 다시 누르면 정렬 방향 전환
		m_bSortAscendingA = !m_bSortAscendingA;
	}
	else
	{
		// 다른 열을 누르면 오름차순부터 시작
		m_nSortColumnA = pNMLV->iSubItem;
		m_bSortAscendingA = true;
	}

	m_ctrlListALine.SortItemsEx(CompareFunc, (DWORD_PTR)&m_ctrlListALine);

	*pResult = 0;
}

// B라인 열 제목 클릭 시 정렬
void CDataForm::OnLvnColumnClickListBLine(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);

	if (m_nSortColumnB == pNMLV->iSubItem)
	{
		m_bSortAscendingB = !m_bSortAscendingB;
	}
	else
	{
		m_nSortColumnB = pNMLV->iSubItem;
		m_bSortAscendingB = true;
	}

	m_ctrlListBLine.SortItemsEx(CompareFunc, (DWORD_PTR)&m_ctrlListBLine);

	*pResult = 0;
}
void CDataForm::OnBnClickedButtonUserSelect()
{
	CAdminAuthDlg authDlg;
	if (authDlg.DoModal() == IDOK)
	{
		CString strPassword = authDlg.m_strPassword;

		if (strPassword.IsEmpty())
		{
			AfxMessageBox(_T("비밀번호를 입력해주세요."));
			return;
		}

		// 비밀번호가 일치하는 관리자 계정이 있는지 확인
		CDatabase db;
		CRecordset rs(&db);
		try
		{
			CString sDsn;
			sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
			db.OpenEx(sDsn, CDatabase::noOdbcDialog);

			// SQL Injection 방지를 위한 따옴표 처리
			strPassword.Replace(_T("'"), _T("''"));

			CString strSQL;
			strSQL.Format(_T("SELECT * FROM users WHERE password_hash = '%s' AND role = 'admin'"),
				strPassword);

			rs.Open(CRecordset::forwardOnly, strSQL, CRecordset::readOnly);

			if (rs.IsEOF())
			{
				AfxMessageBox(_T("비밀번호가 잘못되었거나 관리자 계정이 아닙니다."), MB_ICONERROR);
			}
			else
			{
				AfxMessageBox(_T("관리자 인증에 성공했습니다."));

				// 인증되면 사용자 관리 창 열기
				CUserSelectDlg userSelectDlg;
				userSelectDlg.DoModal();
			}
		}
		catch (CDBException* e)
		{
			AfxMessageBox(_T("DB 오류: ") + e->m_strError);
			e->Delete();
		}

		if (rs.IsOpen())
			rs.Close();
		if (db.IsOpen())
			db.Close();
	}
}

void CDataForm::OnBnClickedButtonFactoryControl()
{
	CAdminAuthDlg authDlg;
	if (authDlg.DoModal() == IDOK)
	{
		CString strPassword = authDlg.m_strPassword;

		if (strPassword.IsEmpty())
		{
			AfxMessageBox(_T("비밀번호를 입력해주세요."));
			return;
		}

		// 비밀번호가 일치하는 관리자 계정이 있는지 확인
		CDatabase db;
		CRecordset rs(&db);
		try
		{
			CString sDsn;
			sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
			db.OpenEx(sDsn, CDatabase::noOdbcDialog);

			// SQL Injection 방지를 위한 따옴표 처리
			strPassword.Replace(_T("'"), _T("''"));

			CString strSQL;
			strSQL.Format(_T("SELECT * FROM users WHERE password_hash = '%s' AND role = 'admin'"),
				strPassword);

			rs.Open(CRecordset::forwardOnly, strSQL, CRecordset::readOnly);

			if (rs.IsEOF())
			{
				AfxMessageBox(_T("비밀번호가 잘못되었거나 관리자 계정이 아닙니다."), MB_ICONERROR);
			}
			else
			{
				AfxMessageBox(_T("관리자 인증에 성공했습니다."));

				// 인증되면 공장 제어 창 열기
				CFactoryControlDlg factoryDlg;
				factoryDlg.DoModal();
			}
		}
		catch (CDBException* e)
		{
			AfxMessageBox(_T("DB 오류: ") + e->m_strError);
			e->Delete();
		}

		if (rs.IsOpen())
			rs.Close();
		if (db.IsOpen())
			db.Close();
	}

}

void CDataForm::OnEnChangeEditSearch()
{
	CString searchText;
	m_ctrlEditSearch.GetWindowText(searchText);

	// 목록을 다시 채우는 동안 깜빡임 방지
	m_ctrlBasketList.SetRedraw(FALSE);

	m_ctrlBasketList.DeleteAllItems();

	// 검색어가 없으면 전체 목록 복구
	if (searchText.IsEmpty())
	{
		for (INT_PTR i = 0; i < m_originalBasketData.GetSize(); i++)
		{
			m_ctrlBasketList.InsertItem(i, m_originalBasketData.GetAt(i));
		}
	}
	else
	{
		CString lowerSearchText = searchText;
		lowerSearchText.MakeLower();

		int nFilteredItemIndex = 0;
		for (INT_PTR i = 0; i < m_originalBasketData.GetSize(); i++)
		{
			CString originalText = m_originalBasketData.GetAt(i);
			CString lowerOriginalText = originalText;
			lowerOriginalText.MakeLower();

			if (lowerOriginalText.Find(lowerSearchText) != -1)
			{
				m_ctrlBasketList.InsertItem(nFilteredItemIndex++, originalText);
			}
		}
	}

	m_ctrlBasketList.SetRedraw(TRUE);
	m_ctrlBasketList.Invalidate();
}

void CDataForm::OnNMCustomdrawBasketList(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMLVCUSTOMDRAW* pLVCD = reinterpret_cast<NMLVCUSTOMDRAW*>(pNMHDR);
	*pResult = CDRF_DODEFAULT;

	if (pLVCD->nmcd.dwDrawStage == CDDS_PREPAINT)
	{
		*pResult = CDRF_NOTIFYITEMDRAW;
	}
	else if (pLVCD->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
	{
		*pResult = CDRF_NOTIFYSUBITEMDRAW;
	}
	else if (pLVCD->nmcd.dwDrawStage == (CDDS_ITEMPREPAINT | CDDS_SUBITEM))
	{
		CDC* pDC = CDC::FromHandle(pLVCD->nmcd.hdc);
		CRect rcItem;
		m_ctrlBasketList.GetSubItemRect(pLVCD->nmcd.dwItemSpec, pLVCD->iSubItem, LVIR_LABEL, rcItem);

		pDC->FillSolidRect(&rcItem, RGB(255, 255, 255));
		pDC->SetBkMode(TRANSPARENT);

		CString searchText;
		m_ctrlEditSearch.GetWindowText(searchText);
		CString itemText = m_ctrlBasketList.GetItemText(pLVCD->nmcd.dwItemSpec, pLVCD->iSubItem);

		// 검색어와 일치하는 부분 강조
		if (!searchText.IsEmpty())
		{
			CString lowerItemText = itemText;
			CString lowerSearchText = searchText;
			lowerItemText.MakeLower();
			lowerSearchText.MakeLower();
			int findPos = lowerItemText.Find(lowerSearchText);

			if (findPos != -1)
			{
				CString strBefore = itemText.Left(findPos);
				CString strHighlight = itemText.Mid(findPos, searchText.GetLength());
				CString strAfter = itemText.Mid(findPos + searchText.GetLength());

				pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
				pDC->DrawText(strBefore, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

				CSize sizeBefore = pDC->GetTextExtent(strBefore);
				rcItem.left += sizeBefore.cx;
				pDC->SetTextColor(RGB(0, 0, 255));
				pDC->DrawText(strHighlight, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

				CSize sizeHighlight = pDC->GetTextExtent(strHighlight);
				rcItem.left += sizeHighlight.cx;
				pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
				pDC->DrawText(strAfter, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

				*pResult = CDRF_SKIPDEFAULT;
			}
			else
			{
				pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
				pDC->DrawText(itemText, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
				*pResult = CDRF_SKIPDEFAULT;
			}
		}
		else
		{
			pDC->SetTextColor(m_ctrlBasketList.GetTextColor());
			pDC->DrawText(itemText, &rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
			*pResult = CDRF_SKIPDEFAULT;
		}

		// 선택된 행에 점선 테두리 표시
		if (pLVCD->nmcd.uItemState & CDIS_FOCUS)
		{
			// 행 전체에 한 번만 그리도록 첫 번째 열에서 처리
			if (pLVCD->iSubItem == 0)
			{
				CRect rcFocus;
				m_ctrlBasketList.GetItemRect(pLVCD->nmcd.dwItemSpec, &rcFocus, LVIR_BOUNDS);
				pDC->DrawFocusRect(&rcFocus);
			}
		}
	}
}
