#include "pch.h"
#include "FileExporter.h"

bool CFileExporter::ExportToCSV(CListCtrl* pBasketList, CString& out_filePath)
{
    int nItemCount = pBasketList->GetItemCount();
    if (nItemCount == 0)
    {
        AfxMessageBox(_T("내보낼 항목이 없습니다."));
        return false;
    }

    CFileDialog dlg(FALSE, _T("csv"), _T("report.csv"),
        OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        _T("CSV 파일 (*.csv)|*.csv|모든 파일 (*.*)|*.*||"));

    if (dlg.DoModal() != IDOK)
    {
        return false;
    }

    out_filePath = dlg.GetPathName();
    CStdioFile file;

    if (!file.Open(out_filePath, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
    {
        AfxMessageBox(_T("파일을 생성하는 데 실패했습니다."));
        return false;
    }

    file.WriteString(_T("sep=,\n")); // Excel에서 쉼표로 열을 구분하도록 지정
    file.WriteString(_T("요청 항목\n"));

    for (int i = 0; i < nItemCount; i++)
    {
        CString strItem = pBasketList->GetItemText(i, 0);
        file.WriteString(strItem + _T("\n"));
    }

    file.Close();

    return true;
}