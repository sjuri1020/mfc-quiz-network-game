#pragma once
#include "afxdialogex.h"
#include "CMySocket.h"

// CGAME1 대화 상자

class CGAME1 : public CDialog
{
	DECLARE_DYNAMIC(CGAME1)

public:
	CGAME1(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CGAME1();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GAME1Dialog };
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
	CString m_strAnswer;
	CListBox m_ctlChat;
	CString m_editQuiz1;
	CString m_editQuiz2;
	CString quizList1[5] = { _T("짜장면"), _T("김치찌개"), _T("돼지고기"), _T("고구마"), _T("찍먹")};
	CString quizList2[5] = { _T("짬뽕"), _T("된장찌개"), _T("소고기"), _T("감자"), _T("부먹") };
	CString strCountdown[10] = { _T("10"), _T("9"), _T("8"), _T("7"), _T("6"), _T("5"), _T("4"), _T("3"), _T("2"), _T("제출해주세요!") };
	CString answerList[10] = { _T("짜장면"), _T("짬뽕"), _T("김치찌개"), _T("된장찌개"), _T("돼지고기"), _T("소고기"), _T("고구마"), _T("감자"), _T("찍먹"), _T("부먹") }; 	// 문제의 답을 배열에 저장

	int quizIndex = 0; // 현재 문제의 인덱스
	int CountdownIndex = 0; //제한 시간 인덱스
	CString m_strServerAnswer; // 서버가 선택한 답을 저장할 변수
	CString m_strClientAnswer; // 클라이언트가 선택한 답을 저장할 변수
	int m_score; // 점수를 저장할 변수

	afx_msg void OnRType();
	afx_msg void OnBnClickedBlisten();
	afx_msg void OnBnClickedBconnect();
	afx_msg void OnBnClickedBdiscon();
	afx_msg void OnBnClickedBstart();
	afx_msg void OnBnClickedBsend();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	//afx_msg void OnEnChangeQuiz1();
	//afx_msg void OnEnChangeQuiz2();

	void OnAccept();
	void OnConnect();
	void OnClose();
	void OnReceive();
	void OnSend();
	void SendQuiz();

	void SendScore();

	void Wronganswer();

	void ListBoxreset();

	void SendErrMsgToClient(CString errMsg);

	CString m_Countdown;
	BOOL m_isGameStarted = FALSE;
private:
	// 서버와 클라이언트가 입력한 답이 answerList에 있는지 확인하는 함수
	bool IsAnswerInList(CString answer)
	{
		for (int i = 0; i < sizeof(answerList) / sizeof(answerList[0]); i++)
		{
			if (answerList[i] == answer)
				return true;
		}
		return false;
	}
};
