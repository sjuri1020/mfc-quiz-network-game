#pragma once
#include "afxdialogex.h"
#include "CMySocket.h"

// CGAME2 대화 상자

class CGAME2 : public CDialog
{
	DECLARE_DYNAMIC(CGAME2)

public:
	CGAME2(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CGAME2();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GAME2Dialog };
#endif

protected:
	HICON m_hlcon;
	virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	DECLARE_MESSAGE_MAP()
public:
	CMySocket m_Ssocket, m_Csocket; //서버 소켓, 클라이언트 소켓
	int m_iType;
	CString m_strName;
	CString m_Countdown;
	CListBox m_ctlChat;
	CString m_strAnswer;
	CString m_editQuiz1;
	CString m_editQuiz2;
	CString m_editQuiz3;
	CString quizList1[5] = { _T("나는 사업가에요"), _T("나는 의사에요"), _T("나는 정치인이에요"), _T("나는 국가대표에요"), _T("나는 기업인이에요") };
	CString quizList2[5] = { _T("나는 방송에 자주 나와요"), _T("나는 방송에 자주 나와요"), _T("나는 왕이에요"), _T("나는 30대에요"), _T("나는 한국에서 2번째로 돈이 많아요") };
	CString quizList3[5] = { _T("나는 요리사에요"), _T("나는 금쪽이들에게 처방을 내려요"), _T("나는 훈민정음을 창제한 사람이에요"), _T("나는 토트넘 소속이에요"), _T("우리 가족은 한국에서 유명해요") };
	CString answerList[5] = { _T("백종원"), _T("오은영"), _T("세종대왕"), _T("손흥민"), _T("이재용") }; 	// 문제의 답을 배열에 저장
	CString strCountdown[10] = { _T("10"), _T("9"), _T("8"), _T("7"), _T("6"), _T("5"), _T("4"), _T("3"), _T("2"), _T("제출해주세요!") };
	int quizSubIndex;  // 추가된 변수
	BOOL m_bAnswerGiven;
	int quizIndex = 0; // 현재 문제의 인덱스
	int CountdownIndex = 0; //제한 시간 인덱스
	CString m_strServerAnswer; // 서버가 선택한 답을 저장할 변수
	CString m_strClientAnswer; // 클라이언트가 선택한 답을 저장할 변수
	int m_serverScore = 0; // 서버의 점수
	int m_clientScore = 0; // 클라이언트의 점수
	bool m_bIsAnswered;
	BOOL m_isGameStarted = FALSE;
	bool m_bServerAnswered = false;
	bool m_bClientAnswered = false;
	void OnAccept();
	void OnConnect();
	void OnClose();
	void OnReceive();
	void OnSend();

	afx_msg void OnRType();
	afx_msg void OnBnClickedBlisten();
	afx_msg void OnBnClickedBconnect();
	afx_msg void OnBnClickedBdiscon();
	afx_msg void OnBnClickedBstart();
	afx_msg void OnBnClickedBsend();

	void SendQuiz();
	void ListBoxreset();

	afx_msg void OnTimer(UINT_PTR nIDEvent);
};