# 🧠 MFC Quiz Network Game

WinSock 기반 소켓 통신을 활용한  
멀티플레이 퀴즈 게임 프로젝트입니다.

---

## 📌 프로젝트 소개

MFC와 TCP/IP 소켓 통신 기반으로 구현한  
실시간 멀티플레이 퀴즈 게임입니다.

서버와 클라이언트 간 데이터를 실시간으로 송수신하여  
문제 동기화, 정답 입력 및 점수 계산 기능을 구현했습니다.

GUI 기반 인터페이스를 통해  
사용자가 문제를 확인하고 정답을 입력할 수 있도록 설계하였습니다.

---

## 🛠 Tech Stack

### Language
- C++

### Network
- WinSock
- TCP/IP Socket

### GUI
- MFC

### Environment
- Visual Studio
- Windows

---

## ✨ 주요 기능

- TCP/IP 기반 서버-클라이언트 통신
- 실시간 문제 동기화
- 정답 입력 및 전송 기능
- 점수 계산 기능
- 채팅 및 메시지 출력 기능
- 게임 결과 판정
- GUI 기반 게임 화면 구성
- 서버/클라이언트 연결 기능 구현

---

## 👨‍💻 담당 역할

- WinSock 기반 소켓 통신 구현
- 서버-클라이언트 연결 기능 구현
- 퀴즈 게임 로직 구현
- 문제 및 정답 동기화 기능 구현
- GUI 화면 구성 및 이벤트 처리
- 점수 계산 및 결과 처리 기능 구현

---

## 📷 Screenshots

### 🔌 Server & Client Connection

<p align="center">
  <img src="assets/screenshots/server-client-connection.png" width="700"/>
</p>

---

### 🎮 Quiz Gameplay

<p align="center">
  <img src="assets/screenshots/quiz-gameplay.png" width="700"/>
</p>

---

### 🔄 Question Synchronization

<p align="center">
  <img src="assets/screenshots/question-synchronization.png" width="700"/>
</p>

---

### 💬 Chat & Answer Transfer

<p align="center">
  <img src="assets/screenshots/chat-and-answer-transfer.png" width="700"/>
</p>

---

### 🏆 Final Result Screen

<p align="center">
  <img src="assets/screenshots/final-result-screen.png" width="700"/>
</p>

---

## 🎥 Demo Video

https://youtu.be/P3E6nt7Yox0

---

## 🧩 Network Architecture

```txt
Server
   │
TCP/IP Socket Communication
   │
Client
   │
Quiz Data Synchronization
```

---

## 📅 개발 기간

2023.09 ~ 2023.12