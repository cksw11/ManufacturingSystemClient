#pragma once
#include "afxdialogex.h"
#include <opencv2/opencv.hpp>
#include <sw/redis++/redis++.h>
#include <vector>
#include <string>

// 새 영상 프레임을 화면에 표시하도록 알리는 메시지
#define WM_USER_UPDATE_FRAME (WM_USER + 101)

UINT RedisSubscriberThread(LPVOID pParam);

// CMonitoringForm 대화 상자
class CMonitoringForm : public CDialogEx
{
	DECLARE_DYNAMIC(CMonitoringForm)

public:
	CMonitoringForm(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CMonitoringForm();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MONITORING_FORM };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
	afx_msg LRESULT OnUpdateFrame(WPARAM wParam, LPARAM lParam);
};