#pragma once

#include "ManufacturingSystemClientDoc.h"
#include <afxcoll.h> // CStringArray

#include <vector>
#include <string>

// 목록 한 행의 데이터
struct CDataFormViewData
{
	CString sDeviceName;    // 생산품
	CString sComponentName; // 생산 부품
	CString sQuantity;      // 생산량
	CString sDefective;     // 불량
	CString sTotal;         // 합계
};

// CSV로 내보낼 상세 데이터
struct BasketData
{
	CString date;
	CString line;
	CString product;
	CString component;
	CString quantity;
	CString defective;
	CString total;
};

// CDataForm 대화 상자

class CDataForm : public CDialogEx
{
	DECLARE_DYNAMIC(CDataForm)

public:
	CDataForm(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDataForm();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DATA_FORM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()

private:
	// UI 컨트롤
	CTreeCtrl m_ctrlDateTree;
	CListCtrl m_ctrlListALine;
	CListCtrl m_ctrlListBLine;
	CListCtrl m_ctrlBasketList;

	// 생산품, 생산 부품 필터
	CComboBox m_comboALine;      // A라인 생산품
	CComboBox m_comboBLine;      // B라인 생산품
	CComboBox m_comboAComponent; // A라인 생산 부품
	CComboBox m_comboBComponent; // B라인 생산 부품
	CStatic m_ctrlLogo;


	// 전송 바구니 검색
	CEdit m_ctrlEditSearch;
	CStringArray m_originalBasketData; // 검색 전 원본 목록
	HTREEITEM m_hUserSelectedItem; // 사용자가 직접 선택한 날짜 항목
	bool m_bDialogInitialized; // 초기화 완료 여부

	// 화면에 표시하지 않는 항목까지 포함한 실제 데이터
	std::vector<BasketData> m_basketItems;

	// 필터 적용 전 원본 데이터
	std::vector<CDataFormViewData> m_originalDataA;
	std::vector<CDataFormViewData> m_originalDataB;

	CString GetFullPath(HTREEITEM hItem);
	void UpdateDataView(HTREEITEM hSelectedItem);
	void SetProductViewColumns();
	void SetSummaryViewColumns(CString strHeader);
	void UpdateOriginalBasketData();

	void PopulateCategoryCombos();
	void PopulateComponentCombos(CComboBox& componentCombo, const std::vector<CDataFormViewData>& originalData, const CString& selectedProduct);
	void ApplyFilter();

	// 정렬 상태
	int m_nSortColumnA;
	bool m_bSortAscendingA;
	int m_nSortColumnB;
	bool m_bSortAscendingB;

	static int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

public:
	// 메시지 처리기
	afx_msg void OnBnClickedButtonAddAll();
	afx_msg void OnBnClickedButtonAddSelected();
	
	afx_msg void OnBnClickedButtonSendMail();
	afx_msg void OnTvnSelchangedDateTree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedButtonDeleteSelected();
	afx_msg void OnLvnKeydownBasketList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedButtonExportFile();
	afx_msg void OnLvnColumnClickListALine(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnLvnColumnClickListBLine(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBnClickedButtonUserSelect();
	afx_msg void OnBnClickedButtonFactoryControl();
	afx_msg void OnEnChangeEditSearch();
	afx_msg void OnNMCustomdrawBasketList(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangeComboALine();
	afx_msg void OnSelchangeComboBLine();
	afx_msg void OnSelchangeComboAComponent();
	afx_msg void OnSelchangeComboBComponent();
};