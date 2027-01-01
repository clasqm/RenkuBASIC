# RenkuBASIC 사용자 설명서

RenkuBASIC은 RenkuOS용 BASIC 인터프리터입니다. 이는 yab을 기반으로 하며, yab은
다시 yabasic을 기반으로 합니다. 이 언어는 두 언어와 대부분 호환되며, 이 설명서는
오늘날의 RenkuBASIC을 설명합니다.

각 장은 서로 관련된 키워드와 함수의 집합을 설명합니다. 모든 항목은 구문, 명령이
하는 일, 그리고 `.yab` 파일로 저장하여 `renkubasic`으로 실행할 수 있는 짧은
프로그램을 제공합니다. 예제는 가능한 한 설명서에서 앞서 설명한 기능만 사용합니다.
그렇지 않은 경우, 본문은 해당 기능을 설명하는 장으로 연결됩니다.

## 장

1.  [소개](01-Introduction.html) \- 프로그램 실행, 언어 개요, 주석, 변수, 직접 모드.
2.  [숫자](02-Numbers.html) \- 산술, 숫자 함수, 비트 연산, 난수, 숫자 변환.
3.  [문자열](03-Strings.html) \- 문자열 변수, 문자열 결합과 비교, 텍스트 추출과
    검색, 변환과 서식 지정.
4.  [루프, 조건 및 서브루틴](04-Loops_and-conditions.html) \- `if`, `switch`, 루프
    문, `goto`, `gosub`, `sub`, 라이브러리.
5.  [배열과 데이터](05-Arrays.html) \- `dim`, 배열 참조, `data`/`read`, 배열
    경계, 배열 지우기.
6.  [파일 처리](06-File_handling.html) \- 파일 열기, 읽기, 쓰기, `eof`, `seek`,
    `tell`, 파일 속성.
7.  [콘솔 인쇄와 입력](07-Console_printing.html) \- `print`, `input`, `using`을
    사용한 서식 지정, 화면 색, 커서 위치, `inkey$`.
8.  [시스템 상호작용](08-System_interactions.html) \- 다른 프로그램 실행, 날짜와
    시간, 대기, `peek`/`poke`, 클립보드, 파일 함수, 지역화, 내장 설명서.
9.  [경고와 파일 패널](09-Alerts_and_filepanels.html) \- `alert`와 `filepanel`.
10. [창](10-Windows.html) \- 응용 프로그램 창 열기, 닫기, 제어, 창에서 메시지 받기.
11. [뷰와 그리기](11-Views.html) \- 뷰, 박스뷰, 캔버스, 분할 뷰와 탭 뷰, `draw`
    명령.
12. [위젯](12-Widgets.html) \- 버튼, 체크박스, 슬라이더, 텍스트 컨트롤 및 기타
    단일 컨트롤.
13. [목록 위젯](13-List-widgets.html) \- 목록 상자, 드롭 상자, 열 상자, 트리 상자.
14. [메뉴](14-Menus.html) \- 메뉴 막대, 하위 메뉴, 팝업 메뉴.
15. [미디어 처리](15-Media_handling.html) \- 비트맵, 소리, 인쇄.
16. [기타](16-Miscellaneous.html) \- 코드 실행, 예약어, 이스케이프 시퀀스 및 기타
    여러 가지.
17. [표준 라이브러리](17-Standard_library.html) \- 루틴 모음에 대한 다소 거창한
    이름

## 부록

- [부록 A](Appendix-A.html) \- 모든 명령과 함수를 가나다순으로 정리하고, 이를
  설명하는 장으로 연결합니다.
- [부록 B](Appendix-B.html) \- RenkuBASIC에만 있는 명령과 함수.
- [부록 C](Appendix-C.html) \- RenkuBASIC에서 제거된 yab 명령과 함수.
- [부록 D](Appendix-D.html) \- `rkb_launcher` 스텁.
