#pragma once
#include <vector>

struct ProductData {
    CString name;
    int production;
    int defects;
    int total;
    int discarded;
};

struct SummaryData {
    CString period;
    int totalProduction;
    int totalDefects;
    int totalDiscarded;
};

class CDataManager
{
public:
    CDataManager() {}
    ~CDataManager() {}

    void GetProductDataForDay(int nYear, int nMonth, int nDay, std::vector<ProductData>& lineA, std::vector<ProductData>& lineB);
    void GetSummaryDataForMonth(int nYear, int nMonth, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB);
    void GetSummaryDataForYear(int nYear, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB);

    bool RequestData(const std::vector<CString>& items, CString& reason);

    bool SendMail(const CString& attachmentPath, const CString& toRecipient, CString& reason);

};
