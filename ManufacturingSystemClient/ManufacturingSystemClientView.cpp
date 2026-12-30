#include "pch.h"
#include "framework.h"
#include "ManufacturingSystemClient.h"

#include "ManufacturingSystemClientDoc.h"
#include "ManufacturingSystemClientView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CManufacturingSystemClientView

IMPLEMENT_DYNCREATE(CManufacturingSystemClientView, CFormView)

BEGIN_MESSAGE_MAP(CManufacturingSystemClientView, CFormView)
	ON_WM_SIZE()
	ON_NOTIFY(TCN_SELCHANGE, IDC_MAIN_TAB, &CManufacturingSystemClientView::OnTcnSelchangeMainTab)
END_MESSAGE_MAP()

// CManufacturingSystemClientView 생성/소멸

CManufacturingSystemClientView::CManufacturingSystemClientView() noexcept
	: CFormView(IDD_MANUFACTURINGSYSTEMCLIENT_FORM)
{
	m_pDataForm = nullptr;
	m_pGraphForm = nullptr;
	m_pMonitoringForm = nullptr;
}

CManufacturingSystemClientView::~CManufacturingSystemClientView()
{
}

void CManufacturingSystemClientView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MAIN_TAB, m_wndTab);
}

void CManufacturingSystemClientView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

	m_wndTab.InsertItem(0, _T("데이터 조회"));
	m_wndTab.InsertItem(1, _T("그래프 조회"));
	m_wndTab.InsertItem(2, _T("실시간 모니터링"));

	CRect rect;
	m_wndTab.GetClientRect(&rect);
	rect.top += 22; // 탭 높이

	m_pDataForm = new CDataForm();
	m_pDataForm->Create(IDD_DATA_FORM, &m_wndTab);
	m_pDataForm->MoveWindow(&rect);
	m_pDataForm->ShowWindow(SW_SHOW); // 첫 화면

	m_pGraphForm = new CGraphForm();
	m_pGraphForm->Create(IDD_GRAPH_FORM, &m_wndTab);
	m_pGraphForm->MoveWindow(&rect);
	m_pGraphForm->ShowWindow(SW_HIDE);

	m_pMonitoringForm = new CMonitoringForm();
	m_pMonitoringForm->Create(IDD_MONITORING_FORM, &m_wndTab);
	m_pMonitoringForm->MoveWindow(&rect);
	m_pMonitoringForm->ShowWindow(SW_HIDE);
}

// CManufacturingSystemClientView 진단
#ifdef _DEBUG
void CManufacturingSystemClientView::AssertValid() const
{
	CFormView::AssertValid();
}

void CManufacturingSystemClientView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}

CManufacturingSystemClientDoc* CManufacturingSystemClientView::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CManufacturingSystemClientDoc)));
	return (CManufacturingSystemClientDoc*)m_pDocument;
}
#endif //_DEBUG

// CManufacturingSystemClientView 메시지 처리기

void CManufacturingSystemClientView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	if (m_wndTab.GetSafeHwnd())
	{
		m_wndTab.MoveWindow(0, 0, cx, cy);

		CRect rect;
		m_wndTab.GetClientRect(&rect);
		rect.top += 22; // 탭 높이

		if (m_pDataForm && m_pDataForm->GetSafeHwnd())
			m_pDataForm->MoveWindow(&rect);
		if (m_pGraphForm && m_pGraphForm->GetSafeHwnd())
			m_pGraphForm->MoveWindow(&rect);
		if (m_pMonitoringForm && m_pMonitoringForm->GetSafeHwnd()) m_pMonitoringForm->MoveWindow(&rect);
	}
}

// 탭 전환
void CManufacturingSystemClientView::OnTcnSelchangeMainTab(NMHDR* pNMHDR, LRESULT* pResult)
{
	int nIndex = m_wndTab.GetCurSel();

	if (m_pDataForm) m_pDataForm->ShowWindow(SW_HIDE);
	if (m_pGraphForm) m_pGraphForm->ShowWindow(SW_HIDE);
	if (m_pMonitoringForm) m_pMonitoringForm->ShowWindow(SW_HIDE);

	if (nIndex == 0 && m_pDataForm) m_pDataForm->ShowWindow(SW_SHOW);
	else if (nIndex == 1 && m_pGraphForm)
	{
		// 그래프 탭을 열 때마다 DB에서 최신 데이터 조회
		m_pGraphForm->LoadDataFromDB();

		m_pGraphForm->ShowWindow(SW_SHOW);
	}
	else if (nIndex == 2 && m_pMonitoringForm) m_pMonitoringForm->ShowWindow(SW_SHOW);

	*pResult = 0;
}