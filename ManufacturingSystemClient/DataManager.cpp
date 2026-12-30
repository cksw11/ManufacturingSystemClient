#include "pch.h"
#include "DataManager.h"
#include "curl/curl.h"
#include <Wincrypt.h>
#include <vector>

#pragma comment(lib, "Crypt32.lib")

// CString(UTF-16)을 UTF-8로 변환 (메일의 한글 깨짐 방지)
CStringA ConvertToUtf8(const CString& wideStr)
{
	if (wideStr.IsEmpty())
	{
		return "";
	}
	int requiredSize = WideCharToMultiByte(CP_UTF8, 0, wideStr, -1, NULL, 0, NULL, NULL);
	char* utf8Buffer = new char[requiredSize];
	WideCharToMultiByte(CP_UTF8, 0, wideStr, -1, utf8Buffer, requiredSize, NULL, NULL);

	CStringA result(utf8Buffer);
	delete[] utf8Buffer;
	return result;
}

// 메일 제목을 Base64로 인코딩
static CStringA Base64Encode(const CStringA& str)
{
	DWORD dwLen = 0;
	CryptBinaryToStringA((const BYTE*)str.GetString(), str.GetLength(), CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, NULL, &dwLen);

	char* psz = new char[dwLen];
	CryptBinaryToStringA((const BYTE*)str.GetString(), str.GetLength(), CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF, psz, &dwLen);

	CStringA result(psz);
	delete[] psz;
	return result;
}


void CDataManager::GetProductDataForDay(int nYear, int nMonth, int nDay, std::vector<ProductData>& lineA, std::vector<ProductData>& lineB)
{
	// A라인
	lineA.push_back({ _T("CPU"), 100 + nDay + nMonth, 5 + nDay, 105 + nDay * 2 + nMonth, nDay });
	lineA.push_back({ _T("GPU"), 80 - nDay + nMonth, 3, 83 - nDay + nMonth, 1 });

	// B라인
	lineB.push_back({ _T("RAM"), 200 + nDay, 10 + nDay, 210 + nDay * 2, nDay * 2 });
}

void CDataManager::GetSummaryDataForMonth(int nYear, int nMonth, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB)
{
	for (int day = 1; day <= 30; day++)
	{
		CString strDay;
		strDay.Format(_T("%d일"), day);
		lineA.push_back({ strDay, (100 + day + nMonth) + (80 - day + nMonth), (5 + day) + 3, day + 1 });
		lineB.push_back({ strDay, 200 + day, 10 + day, day * 2 });
	}
}

void CDataManager::GetSummaryDataForYear(int nYear, std::vector<SummaryData>& lineA, std::vector<SummaryData>& lineB)
{
	for (int month = 1; month <= 12; month++)
	{
		CString strMonth;
		strMonth.Format(_T("%d월"), month);
		lineA.push_back({ strMonth, (180 + month * 2) * 30, (8 + month) * 30, (month + 1) * 30 });
		lineB.push_back({ strMonth, (200 + month) * 30, (10 + month) * 30, (month * 2) * 30 });
	}
}

bool CDataManager::RequestData(const std::vector<CString>& items, CString& reason)
{
	// 실제 통신 없이 항상 성공을 반환
	return true;
}


// libcurl로 CSV 파일을 첨부해 네이버 SMTP로 메일 발송

bool CDataManager::SendMail(const CString& attachmentPath, const CString& toRecipient, CString& reason)
{
	// 네이버 계정과 앱 비밀번호 (실행하려면 본인 값으로 변경)
	const char* from = "your_id@naver.com";
	const char* app_password = "YOUR_APP_PASSWORD";

	CStringA toUtf8 = ConvertToUtf8(toRecipient);
	const char* to = toUtf8.GetString();

	CURL* curl = nullptr;
	CURLcode res = CURLE_OK;

	curl_global_init(CURL_GLOBAL_DEFAULT);
	curl = curl_easy_init();

	if (!curl) {
		reason = _T("curl_easy_init() failed");
		return false;
	}

	// 메일 본문과 첨부파일 구성 (MIME)
	curl_mime* mime = curl_mime_init(curl);
	curl_mimepart* part;

	// 본문
	part = curl_mime_addpart(mime);
	CStringA body_text_utf8 = ConvertToUtf8(_T("요청하신 제조 데이터 파일을 첨부합니다.\r\n\r\n감사합니다."));
	const char* body_text = body_text_utf8.GetString();

	struct curl_slist* txt_headers = NULL;
	txt_headers = curl_slist_append(txt_headers, "Content-Type: text/plain; charset=UTF-8");
	curl_mime_headers(part, txt_headers, 1);
	curl_mime_data(part, body_text, CURL_ZERO_TERMINATED);

	// 첨부파일
	part = curl_mime_addpart(mime);
	CStringA attachmentPathA = ConvertToUtf8(attachmentPath);
	curl_mime_filedata(part, attachmentPathA);

	CString fileName = attachmentPath.Mid(attachmentPath.ReverseFind(_T('\\')) + 1);
	curl_mime_filename(part, ConvertToUtf8(fileName));
	curl_mime_type(part, "application/vnd.ms-excel");

	// 메일 헤더
	struct curl_slist* headers = nullptr;
	CStringA toHeader = "To: <" + CStringA(to) + ">";
	CStringA fromHeader = "From: Manufacturing System <" + CStringA(from) + ">";

	CStringA subjectUtf8 = ConvertToUtf8(_T("[제조 시스템] 데이터 파일 전송"));
	CStringA encodedSubject = "Subject: =?UTF-8?B?" + Base64Encode(subjectUtf8) + "?=";

	headers = curl_slist_append(headers, toHeader);
	headers = curl_slist_append(headers, fromHeader);
	headers = curl_slist_append(headers, encodedSubject);
	headers = curl_slist_append(headers, "MIME-Version: 1.0");

	// libcurl 설정
	char errbuf[CURL_ERROR_SIZE] = { 0 };
	curl_easy_setopt(curl, CURLOPT_URL, "smtps://smtp.naver.com:465");
	curl_easy_setopt(curl, CURLOPT_USERNAME, from);
	curl_easy_setopt(curl, CURLOPT_PASSWORD, app_password);

	CStringA mailFrom = "<" + CStringA(from) + ">";
	CStringA rcptTo = "<" + CStringA(to) + ">";
	curl_easy_setopt(curl, CURLOPT_MAIL_FROM, mailFrom.GetString());
	struct curl_slist* recipients = nullptr;
	recipients = curl_slist_append(recipients, rcptTo.GetString());
	curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
	curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);

	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 20L);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 120L); // 첨부파일 전송 시간을 고려한 제한 시간(초)
	curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_ALL); // SSL/TLS 필수
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
	curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
	curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, errbuf);

	res = curl_easy_perform(curl);

	if (res != CURLE_OK) {
		CStringA errA = errbuf[0] ? errbuf : curl_easy_strerror(res);
		reason.Format(_T("메일 발송 실패(%d): %s"), (int)res, (LPCTSTR)CA2T(errA));
	}

	curl_slist_free_all(recipients);
	curl_mime_free(mime);
	curl_easy_cleanup(curl);
	curl_global_cleanup();

	return res == CURLE_OK;
}