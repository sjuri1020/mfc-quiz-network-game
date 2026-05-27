// CGAME2.cpp: 구현 파일
//

#include "pch.h"
#include "quizgame.h"
#include "afxdialogex.h"
#include "CGAME2.h"


// CGAME2 대화 상자

IMPLEMENT_DYNAMIC(CGAME2, CDialog)

CGAME2::CGAME2(CWnd* pParent /*=nulptr*/)
	: CDialog(IDD_GAME2Dialog, pParent)
	, m_iType(0)
	, m_strName(_T(""))
	, m_Countdown(_T(""))
	, m_strAnswer(_T(""))
	, m_editQuiz1(_T(""))
	, m_editQuiz2(_T(""))
	, m_editQuiz3(_T(""))
{
}

CGAME2::~CGAME2()
{
}

void CGAME2::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RSERVER, m_iType);
	DDX_Text(pDX, IDC_ESERVNAME, m_strName);
	DDX_Text(pDX, IDC_Countdown, m_Countdown);
	DDX_Control(pDX, IDC_CHAT, m_ctlChat);
	DDX_Text(pDX, IDC_ANSWER, m_strAnswer);
	DDX_Text(pDX, IDC_Quiz1, m_editQuiz1);
	DDX_Text(pDX, IDC_Quiz2, m_editQuiz2);
	DDX_Text(pDX, IDC_Quiz3, m_editQuiz3);
}

BEGIN_MESSAGE_MAP(CGAME2, CDialog)
	ON_BN_CLICKED(IDC_RSERVER, &CGAME2::OnRType)
	ON_BN_CLICKED(IDC_RCLIENT, &CGAME2::OnRType)
	ON_BN_CLICKED(IDC_BLISTEN, &CGAME2::OnBnClickedBlisten)
	ON_BN_CLICKED(IDC_BCONNECT, &CGAME2::OnBnClickedBconnect)
	ON_BN_CLICKED(IDC_BDISCON, &CGAME2::OnBnClickedBdiscon)
	ON_BN_CLICKED(IDC_BSTART, &CGAME2::OnBnClickedBstart)
	ON_BN_CLICKED(IDC_BSEND, &CGAME2::OnBnClickedBsend)
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CGAME2::OnInitDialog()
{
	CDialog::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	//SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	//SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	m_iType = 0;
	m_strName = _T("localhost");
	UpdateData(FALSE);
	m_Ssocket.SetParent(this);
	m_Csocket.SetParent(this);
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

// CGAME2 메시지 처리기
/* SEVER, CLIENT 선택 */
void CGAME2::OnRType()
{
	UpdateData(TRUE); // 컨트롤에 있는 라디오버튼 클릭 정보를 변수로 들고옴
	if (m_iType == 0) // 서버 클릭했다면
	{
		//GetDlgItem : ID에 해당하는 콘트롤의 클래스 변수 포인터를 얻음
		GetDlgItem(IDC_BCONNECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_BLISTEN)->EnableWindow(TRUE);

	}
	else //클라이언트 클릭했다면
	{
		GetDlgItem(IDC_BCONNECT)->EnableWindow(TRUE);
		GetDlgItem(IDC_BLISTEN)->EnableWindow(FALSE);
	}
}

/* 연결 요청 수락 */
void CGAME2::OnAccept()
{
	m_Ssocket.Accept(m_Csocket); //서버 소켓이 클라이언의 연결 요청을 수락 
	GetDlgItem(IDC_BLISTEN)->EnableWindow(FALSE); // 듣기 비활성화
	GetDlgItem(IDC_BCONNECT)->EnableWindow(FALSE); // 연결 비활성화
	GetDlgItem(IDC_BDISCON)->EnableWindow(TRUE); //연결 끊기 활성화
}

/* 연결 */
void CGAME2::OnConnect()
{
	GetDlgItem(IDC_BLISTEN)->EnableWindow(FALSE); //듣기 비활성화
	GetDlgItem(IDC_BCONNECT)->EnableWindow(FALSE); //연결 비활성화
	GetDlgItem(IDC_BDISCON)->EnableWindow(TRUE); //연결 끊기 활성화
}

/* 닫기 */
void CGAME2::OnClose()
{
	m_Csocket.Close(); // 클라이언트 소켓 닫기
	m_Ssocket.Close(); // 서버 소켓 닫기 
	GetDlgItem(IDC_BDISCON)->EnableWindow(FALSE); //연결 끊기 비활성화
	UpdateData(TRUE); // 라디오버튼 클릭 정보를 변수로 들고옴
	if (m_iType == 0) // 서버를 선택했다면
	{
		//GetDlgItem : ID에 해당하는 콘트롤의 클래스 변수 포인터를 얻음
		GetDlgItem(IDC_BCONNECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_BLISTEN)->EnableWindow(TRUE);
	}
	else //클라이언트 선택했다면
	{
		GetDlgItem(IDC_BCONNECT)->EnableWindow(TRUE);
		GetDlgItem(IDC_BLISTEN)->EnableWindow(FALSE);
	}
}


void CGAME2::OnSend()
{
}

/* SEVER = 듣기 버튼 */
void CGAME2::OnBnClickedBlisten()
{
	//서버 소켓은 Create로 생성할 때 포트번호를 입력한다.
	m_Ssocket.Create(4000); // 서버는 포트 4000에서 들어오는 연결을 수신 가능
	m_Ssocket.Listen(); // 클라이언트로부터의 연결 요청을 수신 대기
	GetDlgItem(IDC_BLISTEN)->EnableWindow(FALSE); // 듣기 버튼 비활성화
	GetDlgItem(IDC_BCONNECT)->EnableWindow(FALSE); // 연결 버튼 비활성화 
	GetDlgItem(IDC_BSTART)->EnableWindow(TRUE); // 게임시작 버튼 활성화
}

/* CLIENT = 연결 버튼 */
void CGAME2::OnBnClickedBconnect()
{
	//클라이언트 소켓 생성 
	m_Csocket.Create();
	UpdateData(TRUE); // m_strName 변수 업데이트 

	// 서버에 연결 시도, IP 주소와 포트 번호(4000) 전달 
	m_Csocket.Connect(m_strName, 4000); //IP 주소(Edit), 포트

	GetDlgItem(IDC_BLISTEN)->EnableWindow(FALSE); //듣기 버튼 비활성화
	GetDlgItem(IDC_BCONNECT)->EnableWindow(FALSE); //연결 버튼 비활성화
	GetDlgItem(IDC_BSTART)->EnableWindow(FALSE); //게임시작 버튼 비활성화
}

/* SERVER, CLIENT = 연결 끊기 버튼 */
void CGAME2::OnBnClickedBdiscon()
{
	m_Csocket.Close(); //클라이언트 소켓 닫기
	m_Ssocket.Close(); //서버 소켓 닫기 
	GetDlgItem(IDC_BDISCON)->EnableWindow(FALSE); //연결 끊기 버튼 비활성화
	UpdateData(TRUE); //Radio 클릭 정보를 변수로 들고오기
	if (m_iType == 0) // 서버 선택했다면
	{
		//GetDlgItem : ID에 해당하는 콘트롤의 클래스 변수 포인터를 얻음
		GetDlgItem(IDC_BCONNECT)->EnableWindow(FALSE);
		GetDlgItem(IDC_BLISTEN)->EnableWindow(TRUE);
	}
	else //클라이언트 선택했다면
	{
		GetDlgItem(IDC_BCONNECT)->EnableWindow(TRUE);
		GetDlgItem(IDC_BLISTEN)->EnableWindow(FALSE);
	}
	m_isGameStarted = FALSE;  // 게임 종료
}

/* 받기 */
void CGAME2::OnReceive()
{
	char* pBuf = new char[1025];

	//최대 버퍼 크기를 정의
	int iBufSize = 1024;

	//소켓을 통해 실제로 받은 바이트수
	int iRcvd;

	iRcvd = m_Csocket.Receive((void*)pBuf, iBufSize); //데이터 수신
	if (iRcvd == SOCKET_ERROR) //수신 에러 발생시 아무런 동작 수행 안함 
	{
	}
	else
	{
		// 수신한 데이터를 CString으로 변환
		CString receivedMsg(pBuf);

		// 만약 수신한 메시지가 점수라면
		if (receivedMsg.Find(_T("서버")) != -1)
		{
			// 점수 메시지를 메시지 박스로 표시
			MessageBox(receivedMsg, _T("점수판"), MB_OK);
			EndDialog(0);
		}
		// 서버로부터 받은 메시지가 ListBox 초기화 메시지인지 확인
		else if (receivedMsg == _T("Game Start"))
		{
			m_ctlChat.ResetContent();  // ListBox 초기화
		}
		// 만약 수신한 메시지가 문제라면
		else if (receivedMsg.Find(_T(";")) != -1)
		{
			int semicolonPos1 = receivedMsg.Find(_T(";")); // 첫 번째 세미콜론 위치 찾기
			int semicolonPos2 = receivedMsg.Find(_T(";"), semicolonPos1 + 1); // 두 번째 세미콜론 위치 찾기
			int semicolonPos3 = receivedMsg.Find(_T(";"), semicolonPos2 + 1); // 세 번째 세미콜론 위치 찾기

			m_editQuiz1 = receivedMsg.Mid(0, semicolonPos1); // 첫 번째 문제 설정
			m_editQuiz2 = receivedMsg.Mid(semicolonPos1 + 1, semicolonPos2 - semicolonPos1 - 1); // 두 번째 문제 설정
			m_editQuiz3 = receivedMsg.Mid(semicolonPos2 + 1, semicolonPos3 - semicolonPos2 - 1); // 세 번째 문제 설정
			m_Countdown = receivedMsg.Mid(semicolonPos3 + 1); // 카운트다운 값 설정

			GetDlgItem(IDC_Quiz1)->SetWindowText(m_editQuiz1);
			GetDlgItem(IDC_Quiz2)->SetWindowText(m_editQuiz2);
			GetDlgItem(IDC_Quiz3)->SetWindowText(m_editQuiz3);
			GetDlgItem(IDC_Countdown)->SetWindowText(m_Countdown);
		}
		else
		{
			// 변환된 메세지를 리스트 박스에 추가
			CString formattedMsg;
			if (m_iType == 0)
			{
				formattedMsg.Format(_T("[클라이언트] : %s"), receivedMsg);
			}
			else
			{
				formattedMsg.Format(_T("[서버] : %s"), receivedMsg);
			}
			m_ctlChat.AddString(formattedMsg);

			// 클라이언트가 선택한 답 저장
			m_strClientAnswer = receivedMsg;

			if (m_isGameStarted == TRUE)
			{
				// 서버가 먼저 정답을 입력했는지 확인
				if (!m_bServerAnswered)
				{
					// 클라이언트가 정답을 입력하면 클라이언트 점수 증가
					m_clientScore += 1;
					m_bServerAnswered = FALSE; // 클라이언트가 답을 입력했음을 나타내는 플래그를 설정
				}
			}
		}
	}
	delete[] pBuf;
}

/* 게임 시작 버튼 */
void CGAME2::OnBnClickedBstart()
{
	m_bIsAnswered = FALSE; // 플래그 초기화
	m_serverScore = 0;
	m_clientScore = 0;
	m_isGameStarted = TRUE;  // 게임 시작
	SetTimer(1, 5000, NULL); // 10초 간격으로 타이머 설정(0,1,2,3)
	SetTimer(2, 1000, NULL); // 1초 간격으로 카운트다운 타이머 설정

	m_editQuiz1 = quizList1[quizIndex]; //첫 번째 문제 설정
	m_Countdown = "15"; // 카운트다운 초기값 설정

	// m_strAnswer 초기화
	m_strAnswer = _T("");

	// 게임이 시작될 때 클라이언트와 서버가 정답을 입력했는지 추적하는 변수를 초기화
	m_bClientAnswered = FALSE;
	m_bServerAnswered = FALSE;

	UpdateData(FALSE);

	SendQuiz();

	// ListBox 초기화
	m_ctlChat.ResetContent();

	ListBoxreset();

	// 게임 시작 버튼을 비활성화
	GetDlgItem(IDC_BSTART)->EnableWindow(FALSE);
}

/* 전송 버튼 */
void CGAME2::OnBnClickedBsend()
{
	UpdateData(TRUE);

	// 서버가 선택한 답 저장
	m_strServerAnswer = m_strAnswer;

	if (m_isGameStarted == TRUE)
	{
		// 클라이언트가 먼저 정답을 입력했는지 확인 
		if (!m_bClientAnswered)
		{
			m_bClientAnswered = FALSE;
			m_serverScore += 1;  // 서버가 정답을 입력하면 서버 점수 증가
		}
	}
	int iLen = strlen(CT2A(m_strAnswer)) + 1;
	//char 형태의 자료형으로 전송하기 위해
	char* buf = new char[iLen];
	memcpy(buf, CT2A(m_strAnswer), iLen);

	//buf=CT2A(m_strChat)로 쓰면 복사가 제대로 안됨
	int iSent = -1;
	iSent = m_Csocket.Send((void*)buf, iLen);
	if (iSent == SOCKET_ERROR)
	{
		MessageBox(_T("전송 오류"));
	}
	else
	{
		CString formattedMessage;
		if (m_iType == 0) // 서버인 경우
		{
			formattedMessage.Format(_T("[서버] : %s"), m_strAnswer);
		}
		else // 클라이언트인 경우
		{
			formattedMessage.Format(_T("[클라이언트] : %s"), m_strAnswer);
		}

		m_ctlChat.AddString(formattedMessage);
		// 메세지 전송 후 IDC_ANSWER Edit Control의 내용 삭제
		GetDlgItem(IDC_ANSWER)->SetWindowText(_T(""));
	}
}

/* 타이머 */
void CGAME2::OnTimer(UINT_PTR nIDEvent)
{
	// 타이머 ID가 1인 경우에 대한 처리를 추가
	if (nIDEvent == 1) // 설정한 타이머 ID가 1인 경우
	{
		m_bIsAnswered = false; // 새로운 문제를 시작하므로 플래그를 재설정합니다.
		if (quizIndex < 5) // 마지막 문제가 아닌 경우
		{
			
			SendQuiz();
			if (m_editQuiz1 == quizList1[quizIndex] && m_editQuiz2 != quizList2[quizIndex]) {
				m_editQuiz2 = quizList2[quizIndex]; // 두 번째 문제 설정
			}
			else if (m_editQuiz2 == quizList2[quizIndex] && m_editQuiz3 != quizList3[quizIndex]) {
				m_editQuiz3 = quizList3[quizIndex]; // 세 번째 문제 설정
			}
			else if (m_editQuiz3 == quizList3[quizIndex]) { // 마지막 문제가 화면에 출력된 경우
				quizIndex++; // 다음 문제의 인덱스를 계산
				m_editQuiz1 = quizList1[quizIndex]; // 다음 세트의 첫 번째 문제를 설정
				m_editQuiz2 = _T(""); // 두 번째 문제를 지웁니다.
				m_editQuiz3 = _T(""); // 세 번째 문제를 지웁니다.
				m_Countdown = "15"; // 카운트다운 초기화
			}
		}
		if (quizIndex >= 5) // 마지막 문제
		{
			KillTimer(1); // 타이머 중지
			KillTimer(2); // 카운트다운 타이머 중지
			quizIndex = 4; // 마지막 문제 유지

			//서버와 클라이언트의 점수를 비교하여 승패를 판정
			CString strResult;
			if (m_serverScore > m_clientScore)
			{
				strResult.Format(_T("서버가 이겼습니다. 서버: %d점, 클라이언트: %d점"), m_serverScore, m_clientScore);
			}
			else if (m_serverScore < m_clientScore)
			{
				strResult.Format(_T("클라이언트가 이겼습니다. 서버: %d점, 클라이언트: %d점"), m_serverScore, m_clientScore);
			}
			else
			{
				strResult.Format(_T("무승부입니다. 서버: %d점, 클라이언트: %d점"), m_serverScore, m_clientScore);
			}

			MessageBox(strResult, _T("총점"), MB_OK);

			// 클라이언트에게 게임 결과 전송
			int iLen = strlen(CT2A(strResult)) + 1;
			char* buf = new char[iLen];
			memcpy(buf, CT2A(strResult), iLen);
			m_Csocket.Send((void*)buf, iLen);

			EndDialog(0);  // 대화 상자 닫기
		}
		// IDC_ANSWER Edit Control을 제외하고 대화상자의 컨트롤을 업데이트합니다.
		GetDlgItem(IDC_Quiz1)->SetWindowText(m_editQuiz1);
		GetDlgItem(IDC_Quiz2)->SetWindowText(m_editQuiz2);
		GetDlgItem(IDC_Quiz3)->SetWindowText(m_editQuiz3);
		GetDlgItem(IDC_Countdown)->SetWindowText(m_Countdown);
	}
	else if (nIDEvent == 2) // 타이머 ID가 2인 경우 (카운트다운)
	{
		int countdown = _ttoi(m_Countdown); // CString을 int로 변환
		countdown -= 1; // 카운트다운 감소
		if (countdown < 0) // 카운트다운이 0 미만이면
		{
			countdown = 15; // 카운트다운을 초기화
		}
		m_Countdown.Format(_T("%d"), countdown); // int를 CString으로 변환
		GetDlgItem(IDC_Countdown)->SetWindowText(m_Countdown); // IDC_COUNTDOWN Edit Control을 업데이트
	}
	SendQuiz();
	CDialog::OnTimer(nIDEvent);
}

/* 문제 클라이언트에게 전송*/
void CGAME2::SendQuiz()
{
	// 문제와 카운트다운을 함께 전송합니다.
	CString quizToSend = m_editQuiz1 + _T(";") + m_editQuiz2 + _T(";") + m_editQuiz3 + _T(";") + m_Countdown;
	int iLen = strlen(CT2A(quizToSend)) + 1;
	char* buf = new char[iLen];
	memcpy(buf, CT2A(quizToSend), iLen);

	int iSent = -1;
	iSent = m_Csocket.Send((void*)buf, iLen);

	if (iSent == SOCKET_ERROR)
	{
		MessageBox(_T("문제 전송 오류"));
	}
}

/* 리스트박스 초기화 클라이언트에게 전송*/
void CGAME2::ListBoxreset()
{
	// ListBox 초기화 메시지를 클라이언트로 전송
	CString strReset = _T("Game Start");
	int iLen = strReset.GetLength() + 1;
	char* buf = new char[iLen];
	memcpy(buf, CT2A(strReset), iLen);
	m_Csocket.Send((void*)buf, iLen);
}


