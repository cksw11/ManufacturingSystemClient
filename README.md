# MFC와 FLASK를 활용한 제조 데이터 관리 및 통신 시스템

MySQL에 쌓이는 PCB 생산 데이터를 조회하고, 그래프로 확인하고, CSV로 저장해 메일로 보내는 Windows 프로그램입니다.

- 수행 기간: 2025. 09. 27 ~ 2025. 10. 17
- 인원: 5명 (팀 프로젝트)
- 담당: MFC 화면 설계, MFC와 DB 연결, CSV 저장, 메일 전송
- 팀원과 함께 구현: 사용자 관리, 장비 제어
- 개발 환경: C++(MFC), Visual Studio 2022, MySQL(ODBC)

FLASK 서버는 다른 팀원이 담당했으며, 이 저장소에는 MFC 프로그램만 있습니다.

## 주요 기능

| 기능 | 내용 | 코드 |
|---|---|---|
| 데이터 조회 | 연, 월, 일별 생산량과 불량 합계 조회. 오늘 수치는 일별 집계에 실시간 검출 기록을 합산 | `CDataForm` |
| 그래프 | 일일, 월간 도넛 차트와 시간대별 꺾은선 그래프. Y축은 가장 큰 수치에 맞춰 조절 | `CGraphForm` |
| CSV 저장 | 날짜, 라인, 생산품, 생산 부품, 생산량, 불량, 합계 저장 | `CDataForm` |
| 메일 전송 | libcurl로 CSV 파일을 첨부해 발송하고 결과를 로그에 기록 | `DataManager`, `OutputWnd` |
| 실시간 모니터링 | Redis로 받은 카메라 영상 표시 | `CMonitoringForm` |
| 사용자 관리 | 사용자 조회, 추가, 삭제, 역할 변경 | `CUserSelectDlg` |
| 장비 제어 | 팬과 컨베이어 켜기, 끄기 | `CFactoryControlDlg` |

## 실행 준비

1. MySQL ODBC 9.4 Unicode Driver를 설치합니다.
2. vcpkg로 curl, OpenCV, redis-plus-plus를 설치합니다. 프로젝트의 기본 경로는 `C:\dev\vcpkg\installed\x64-windows`입니다.
3. 코드의 `YOUR_DB_PASSWORD`, `YOUR_APP_PASSWORD`, `your_id@naver.com`과 서버 IP를 본인 환경에 맞게 바꿉니다.
4. `ManufacturingSystemClient.sln`을 열고 x64로 빌드합니다.

## 저장소 안내

비공개로 보관하던 팀 프로젝트의 최종본에서 접속 정보를 지우고, 주석을 정리해 공개한 저장소입니다.
