#pragma once
#include "afxdialogex.h"
#include "afxmenubutton.h"

// CChangeRoleDlg 대화 상자

class CChangeRoleDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CChangeRoleDlg)
public:
	CChangeRoleDlg(CWnd* pParent = nullptr);
	virtual ~CChangeRoleDlg();

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CHANGE_ROLE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();

protected:
	DECLARE_MESSAGE_MAP()

public:
	CString m_strCurrentRole;  // 변경 전 역할
	CString m_strSelectedRole; // 변경할 역할

	afx_msg void OnRoleAdmin();
	afx_msg void OnRoleStaff();
	afx_msg void OnRoleViewer();
	int m_nRoleType;
};
