#pragma once
#include "DataManager.h"

class CDataPresenter
{
public:
    void SetProductViewColumns(CListCtrl* pListA, CListCtrl* pListB);
    void SetSummaryViewColumns(CListCtrl* pListA, CListCtrl* pListB, const CString& strHeader);

    void DisplayProductData(CListCtrl* pList, const std::vector<ProductData>& data);
    void DisplaySummaryData(CListCtrl* pList, const std::vector<SummaryData>& data);
};