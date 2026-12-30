// CUserSelectDlg.cpp: 구현 파일
//

#include "pch.h"
#include "ManufacturingSystemClient.h"
#include "afxdialogex.h"
#include "CUserSelectDlg.h"
#include "resource.h"
#include <afxdb.h>
#include "CUserAddDlg.h"
#include "CChangeRoleDlg.h"

// CUserSelectDlg 대화 상자

IMPLEMENT_DYNAMIC(CUserSelectDlg, CDialogEx)

CUserSelectDlg::CUserSelectDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_UserSelect, pParent)
	, m_strSearchKeyword(_T(""))
{

}

CUserSelectDlg::~CUserSelectDlg()
{
}

void CUserSelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_USER_SEARCH, m_strSearchKeyword);
	DDX_Control(pDX, IDC_USERLIST, m_userList);
}


BEGIN_MESSAGE_MAP(CUserSelectDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_USER_SELECT, &CUserSelectDlg::OnBnClickedButtonUserSelect)
	ON_BN_CLICKED(IDC_BUTTON_ADD_USER, &CUserSelectDlg::OnBnClickedButtonAddUser)
	ON_BN_CLICKED(IDC_BUTTON_DELETE_USER, &CUserSelectDlg::OnBnClickedButtonDeleteUser)
	ON_BN_CLICKED(IDC_BUTTON_ROLL_CHANGE, &CUserSelectDlg::OnBnClickedButtonRollChange)
    ON_BN_CLICKED(IDC_BUTTON_USER_SEARCH, &CUserSelectDlg::OnBnClickedButtonUserSearch)
    ON_BN_CLICKED(IDC_BUTTON_SHOW_ALL, &CUserSelectDlg::OnBnClickedButtonShowAll)
END_MESSAGE_MAP()


// CUserSelectDlg 메시지 처리기

void CUserSelectDlg::OnBnClickedButtonUserSelect()
{
    const int numColumns = 5;
    CString columnNames[numColumns] = { _T("user_id"), _T("username"), _T("email")/*, _T("password_hash")*/, _T("role"), _T("status") }; // users 테이블의 실제 컬럼 이름들

    // 목록 초기화 및 열 제목 설정
    m_userList.DeleteAllItems();
    while (m_userList.DeleteColumn(0));

    // 행 전체 선택과 격자선 적용
    m_userList.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    m_userList.InsertColumn(0, _T("아이디"), LVCFMT_LEFT, 100);
    m_userList.InsertColumn(1, _T("이름"), LVCFMT_LEFT, 150);
    m_userList.InsertColumn(2, _T("이메일"), LVCFMT_LEFT, 200);
    m_userList.InsertColumn(3, _T("권한"), LVCFMT_LEFT, 200);
    m_userList.InsertColumn(4, _T("상태"), LVCFMT_LEFT, 200);

    CString DB_HOST = _T("localhost");
    CString DB_NAME = _T("projectserver");
    CString DB_USER = _T("admin1");
    CString DB_PASS = _T("YOUR_DB_PASSWORD");

    CString sDsn;
    sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"),
        DB_HOST, DB_NAME, DB_USER, DB_PASS);

    CDatabase db;
    CRecordset rs(&db);

    try
    {
        db.OpenEx(sDsn, CDatabase::noOdbcDialog);

        CString strSQL = _T("SELECT * FROM users");

        rs.Open(CRecordset::forwardOnly, strSQL, CRecordset::readOnly);

        if (rs.IsBOF() && rs.IsEOF())
        {
            AfxMessageBox(_T("데이터가 없습니다."));
            rs.Close();
            db.Close();
            return;
        }

        int nItem;
        for (nItem = 0; !rs.IsEOF(); nItem++)
        {
            m_userList.InsertItem(nItem, _T(""));

            for (int i = 0; i < numColumns; i++)
            {
                CString fieldValue;
                rs.GetFieldValue(columnNames[i], fieldValue);
                m_userList.SetItemText(nItem, i, fieldValue);
            }
            rs.MoveNext();
        }
        m_userList.SetColumnWidth(0, 50);
        m_userList.SetColumnWidth(1, LVSCW_AUTOSIZE);
        m_userList.SetColumnWidth(2, LVSCW_AUTOSIZE);
        m_userList.SetColumnWidth(3, LVSCW_AUTOSIZE);
        m_userList.SetColumnWidth(4, LVSCW_AUTOSIZE);
    }
    catch (CDBException* e)
    {
        AfxMessageBox(_T("오류 발생: ") + e->m_strError);
        e->Delete();
    }

    if (rs.IsOpen())
        rs.Close();
    if (db.IsOpen())
        db.Close();
}

void CUserSelectDlg::OnBnClickedButtonAddUser()
{
    CUserAddDlg dlg;

    if (dlg.DoModal() == IDOK)
    {
        CString strName = dlg.m_strName;
        CString strID = dlg.m_strID;
        CString strEmail = dlg.m_strEmail;
        CString strPassword = dlg.m_strPassword;

        if (strName.IsEmpty() || strEmail.IsEmpty() || strPassword.IsEmpty())
        {
            AfxMessageBox(_T("모든 항목을 입력해주세요."));
            return;
        }

        CDatabase db;
        try
        {
            CString sDsn;
            sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
            db.OpenEx(sDsn, CDatabase::noOdbcDialog);

            // SQL Injection 방지를 위한 따옴표 처리
            strName.Replace(_T("'"), _T("''"));
            strEmail.Replace(_T("'"), _T("''"));
            strPassword.Replace(_T("'"), _T("''"));

            CString strSQL;
            strSQL.Format(_T("INSERT INTO users (username, email, password_hash, role, status) VALUES ('%s', '%s', '%s', 'viewer', 'active')"),
                strName, strEmail, strPassword);

            db.ExecuteSQL(strSQL);
            AfxMessageBox(_T("사용자가 성공적으로 추가되었습니다."));

            // 추가한 사용자가 바로 보이도록 목록 갱신
            OnBnClickedButtonUserSelect();
        }
        catch (CDBException* e)
        {
            AfxMessageBox(_T("데이터베이스 오류가 발생했습니다:\n") + e->m_strError);
            e->Delete();
        }

        if (db.IsOpen())
            db.Close();
    }
}

void CUserSelectDlg::OnBnClickedButtonDeleteUser()
{
    POSITION pos = m_userList.GetFirstSelectedItemPosition();
    if (pos == NULL)
    {
        AfxMessageBox(_T("삭제할 사용자를 먼저 선택해주세요."));
        return;
    }

    int nSelectedItem = m_userList.GetNextSelectedItem(pos);

    // 선택한 행의 아이디를 기준으로 삭제
    CString strUserID = m_userList.GetItemText(nSelectedItem, 0);

    CString strMessage;
    strMessage.Format(_T("사용자를 정말로 삭제하시겠습니까? 이 작업은 되돌릴 수 없습니다."));

    // 사용자가 확인한 경우에만 삭제
    if (AfxMessageBox(strMessage, MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        CDatabase db;
        try
        {
            CString sDsn;
            sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
            db.OpenEx(sDsn, CDatabase::noOdbcDialog);

            // SQL Injection 방지를 위한 따옴표 처리
            strUserID.Replace(_T("'"), _T("''"));

            CString strSQL;
            strSQL.Format(_T("DELETE FROM users WHERE user_id = '%s'"), strUserID);

            db.ExecuteSQL(strSQL);
            AfxMessageBox(_T("사용자가 성공적으로 삭제되었습니다."));

            // 삭제 결과가 바로 보이도록 목록 갱신
            OnBnClickedButtonUserSelect();
        }
        catch (CDBException* e)
        {
            AfxMessageBox(_T("DB 오류: ") + e->m_strError);
            e->Delete();
        }

        if (db.IsOpen())
            db.Close();
    }
}

void CUserSelectDlg::OnBnClickedButtonRollChange()
{
    POSITION pos = m_userList.GetFirstSelectedItemPosition();
    if (pos == NULL)
    {
        AfxMessageBox(_T("권한을 변경할 사용자를 먼저 선택해주세요."));
        return;
    }
    int nSelectedItem = m_userList.GetNextSelectedItem(pos);

    CString strUserID = m_userList.GetItemText(nSelectedItem, 0);      // 아이디
    CString strCurrentRole = m_userList.GetItemText(nSelectedItem, 4); // 역할

    CChangeRoleDlg roleDlg;

    // 현재 역할이 미리 선택되도록 초기값 설정
    if (strCurrentRole.CompareNoCase(_T("admin")) == 0) {
        roleDlg.m_nRoleType = 0;
    }
    else if (strCurrentRole.CompareNoCase(_T("staff")) == 0) {
        roleDlg.m_nRoleType = 1;
    }
    else { // viewer
        roleDlg.m_nRoleType = 2;
    }

    if (roleDlg.DoModal() == IDOK)
    {
        // 선택한 역할을 문자열로 변환 (0=admin, 1=staff, 2=viewer)
        CString strNewRole;
        if (roleDlg.m_nRoleType == 0) strNewRole = _T("admin");
        else if (roleDlg.m_nRoleType == 1) strNewRole = _T("staff");
        else strNewRole = _T("viewer");

        // 역할이 그대로면 변경하지 않음
        if (strNewRole.CompareNoCase(strCurrentRole) == 0) {
            return;
        }

        // 관리자는 최대 3명으로 제한하므로 현재 인원을 먼저 확인
        if (strNewRole.CompareNoCase(_T("admin")) == 0)
        {
            CDatabase db_check;
            CRecordset rs_check(&db_check);
            try
            {
                CString sDsn;
                sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
                db_check.OpenEx(sDsn, CDatabase::noOdbcDialog);

                CString strSQL_Count = _T("SELECT COUNT(*) FROM users WHERE role = 'admin'");

                rs_check.Open(CRecordset::forwardOnly, strSQL_Count, CRecordset::readOnly);

                if (!rs_check.IsEOF())
                {
                    CString strCount;
                    rs_check.GetFieldValue((short)0, strCount);
                    int nAdminCount = _ttoi(strCount);

                    if (nAdminCount >= 3)
                    {
                        AfxMessageBox(_T("관리자(admin)는 최대 3명까지만 지정할 수 있습니다."), MB_ICONWARNING);
                        rs_check.Close();
                        db_check.Close();
                        return;
                    }
                }
                rs_check.Close();
                db_check.Close();
            }
            catch (CDBException* e)
            {
                AfxMessageBox(_T("관리자 인원 확인 중 DB 오류가 발생했습니다:\n") + e->m_strError);
                e->Delete();
                return; // 인원을 확인하지 못하면 변경하지 않음
            }
        }

        CDatabase db;
        try
        {
            CString sDsn;
            sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
            db.OpenEx(sDsn, CDatabase::noOdbcDialog);

            CString strSQL;
            strSQL.Format(_T("UPDATE users SET role = '%s' WHERE user_id = '%s'"), strNewRole, strUserID);

            db.ExecuteSQL(strSQL);
            AfxMessageBox(_T("사용자 권한이 성공적으로 변경되었습니다."));

            // 변경 결과가 바로 보이도록 목록 갱신
            OnBnClickedButtonUserSelect();
        }
        catch (CDBException* e)
        {
            AfxMessageBox(_T("DB 오류: ") + e->m_strError);
            e->Delete();
        }
        if (db.IsOpen()) db.Close();
    }
}

void CUserSelectDlg::LoadUserList(CString strWhereClause)
{
    // 목록을 다시 채우는 동안 깜빡임 방지
    m_userList.SetRedraw(FALSE);
    m_userList.DeleteAllItems();

    CDatabase db;
    CRecordset rs(&db);
    try
    {
        CString sDsn;
        sDsn.Format(_T("DRIVER={MySQL ODBC 9.4 Unicode Driver};SERVER=192.168.0.62;PORT=3306;DATABASE=projectserver;USER=admin1;PASSWORD=YOUR_DB_PASSWORD;OPTION=3;"));
        db.OpenEx(sDsn, CDatabase::noOdbcDialog);

        // 검색 조건이 있으면 WHERE 절을 붙여 조회
        CString strSQL = _T("SELECT user_id, username, email,  role, status FROM users ") + strWhereClause;

        rs.Open(CRecordset::forwardOnly, strSQL, CRecordset::readOnly);

        short nFields = rs.GetODBCFieldCount();

        for (int nItem = 0; !rs.IsEOF(); nItem++)
        {
            CString fieldValue;
            rs.GetFieldValue((short)0, fieldValue);
            m_userList.InsertItem(nItem, fieldValue);

            for (short i = 1; i < nFields; i++)
            {
                rs.GetFieldValue(i, fieldValue);
                m_userList.SetItemText(nItem, i, fieldValue);
            }
            rs.MoveNext();
        }

        // 열 너비를 내용에 맞게 조절
        for (int i = 0; i < m_userList.GetHeaderCtrl()->GetItemCount(); i++)
        {
            m_userList.SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
        }
    }
    catch (CDBException* e)
    {
        AfxMessageBox(_T("DB 오류: ") + e->m_strError);
        e->Delete();
    }

    if (rs.IsOpen()) rs.Close();
    if (db.IsOpen()) db.Close();

    m_userList.SetRedraw(TRUE);
}

void CUserSelectDlg::OnBnClickedButtonUserSearch()
{
    UpdateData(TRUE);

    if (m_strSearchKeyword.IsEmpty())
    {
        AfxMessageBox(_T("검색어를 입력해주세요."));
        return;
    }

    // SQL Injection 방지를 위한 따옴표 처리
    CString strKeyword = m_strSearchKeyword;
    strKeyword.Replace(_T("'"), _T("''"));

    // 이름의 일부만 입력해도 찾도록 LIKE 검색
    CString strWhereClause;
    strWhereClause.Format(_T("WHERE username LIKE '%%%s%%'"), strKeyword);

    LoadUserList(strWhereClause);
}

void CUserSelectDlg::OnBnClickedButtonShowAll()
{
    m_strSearchKeyword.Empty();

    UpdateData(FALSE);

    // 조건 없이 전체 목록 조회
    LoadUserList(_T(""));
}
