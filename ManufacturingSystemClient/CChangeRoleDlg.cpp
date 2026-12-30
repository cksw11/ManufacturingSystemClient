#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "afxdialogex.h"
#include "CChangeRoleDlg.h"
#include "resource.h"

// CChangeRoleDlg 대화 상자

IMPLEMENT_DYNAMIC(CChangeRoleDlg, CDialogEx)

CChangeRoleDlg::CChangeRoleDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CHANGE_ROLE, pParent)
	, m_nRoleType(0)
{

}

CChangeRoleDlg::~CChangeRoleDlg()
{
}

void CChangeRoleDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_ADMIN, m_nRoleType);
}

BEGIN_MESSAGE_MAP(CChangeRoleDlg, CDialogEx)
END_MESSAGE_MAP()


// CChangeRoleDlg 메시지 처리기

BOOL CChangeRoleDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	return TRUE;
}