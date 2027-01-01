# KDialog 관련 서브루틴

**다양한 그래픽 위젯을 표시하고 사용자로부터 정보를 얻습니다.**

이 서브루틴은 *kdialog* 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지 않으며,
KDE 앱 설정에 따라 `pkgman install kdialog` 또는 `pkgman install kdialog_kf6` 명령으로
설치하거나 앱의 `.PackageInfo.`에 의존성으로 설정해야 합니다. 서브루틴은 *kdialog*의 사용
가능 여부를 확인하지 않습니다.

KDE 대화 상자는 **모든** 작업 공간에 나타납니다. 이 동작이 싫으면 다른 라이브러리를
살펴보십시오.


이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_kdialog`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------

## KdlgErrorBox()

STOP 아이콘이 있는 기본 kdialog 메시지 상자입니다.

**사용법**: `KdlgErrorBox(Title$, Text$)`
- Title$는 위젯의 탭에 인쇄됩니다. 빈 문자열일 수 있습니다.
- Text$는 위젯 본문에 인쇄됩니다.

반환값 없음

**예제**: `KdlgErrorBox("Test1", "This is a test of the kdialog\nerror function in RenkuBASIC.")`

![](imgs/kdialog_errorbox.png)

## KdlgImgBox()

위젯에 이미지 파일을 표시합니다.

**사용법**: `KdlgImgBox (Title$, Picture$)`

- Title$는 위젯의 탭에 인쇄됩니다. 빈 문자열일 수 있습니다.
- Picture$는 위젯 본문에 표시됩니다. 전체 경로를 주어야 하고 확장자도 필요합니다.
  PNG와 JPG에서 테스트했습니다. 이것은 RenkuOS 기본이 아니라 KDE 이미지 변환이라는 점을
  기억하십시오. 이상한 이미지 형식으로 무리하지 마십시오.

표시하기 전에 이미지 크기를 조정하십시오! 이는 이미지를 픽셀 하나하나 그대로 보여 주는
아주 단순한 루틴입니다.

반환값 없음

**예제**: KdlgImgBox ("This is a test", "/boot/home/Desktop/Documents/Images/CAM_1528.png")

![](imgs/kdialog_imgbox.png)

## KdlgMsgBox()

INFO 아이콘이 있는 기본 kdialog 메시지 상자입니다.

사용법: `KdlgMsgBox(Title$, Text$)`
- Title$는 위젯의 탭에 인쇄됩니다. 빈 문자열일 수 있습니다.
- Text$는 위젯 본문에 인쇄됩니다.

반환값 없음

**예제**: `KdlgMsgBox("Test1", "This is a test of the kdialog\nmsgbox function in RenkuBASIC.")`

## KdlgNotify()

화면 왼쪽 위에 일정 기간 동안 또는 클릭할 때까지 임시 메시지 상자를 만듭니다.

**사용법**: `KdlgNotify (Text$, duration)`

- `Text$` - 위젯 본문에 인쇄됩니다.
- `duration` - 위젯이 유지되는 초 수, 0이면 클릭할 때까지 화면에 유지됩니다.

**예제 1**: `KdlgNotify("This is a test", 5)`
**예제 2**: `KdlgNotify("This is a test", 0)`

## KdlgSorrryBox()

WARNING 아이콘이 있는 기본 kdialog 메시지 상자입니다.

사용법: `KdlgSorrryBox(Title$, Text$)`
- Title$는 위젯의 탭에 인쇄됩니다. 빈 문자열일 수 있습니다.
- Text$는 위젯 본문에 인쇄됩니다.

반환값 없음

**예제**: `KdlgSorrryBox("Test1", "This is a test of the kdialog\nsorrry function in RenkuBASIC.")`

## KdlgTextBox()

위젯에 텍스트 파일을 표시합니다.

**사용법**: `KdlgTextBox (Title$, Textfile$)`

- **Title$** - 위젯의 탭에 인쇄됩니다. 빈 문자열일 수 있습니다.
- **Textfile$** - 위젯에 인쇄될 파일입니다.

**예제**: `KdlgTextBox ("Programming Inception", "stdlib_kdialog.yab"))`

![](imgs/kdialog_textbox.png)

## KdlgWarningYesNo()

질문과 Yes 및 No 버튼이 있는 위젯을 표시합니다. KdlgYesNo()와 같지만 아이콘이
다릅니다.

**사용법:** `KdlgWarningYesNo(text$, title$, yes$, no$)`

- `text$`: 위젯에 인쇄되는 실제 질문입니다. 필수입니다.
- `title$`: 제목 탭에 인쇄될 텍스트입니다(기본값: Kdialog).
- `yes$`: Yes 버튼의 텍스트입니다(기본값: Yes).
- `no$`: No 버튼의 텍스트입니다(기본값: No).

**반환값:** 예는 1, 아니오는 0

## KdlgYesNo()

질문과 Yes 및 No 버튼이 있는 위젯을 표시합니다.

**사용법:** `KdlgYesNo(text$, title$, yes$, no$)`

- `text$`: 위젯에 인쇄되는 실제 질문입니다. 필수입니다.
- `title$`: 제목 탭에 인쇄될 텍스트입니다(기본값: Kdialog).
- `yes$`: Yes 버튼의 텍스트입니다(기본값: Yes).
- `no$`: No 버튼의 텍스트입니다(기본값: No).

**반환값:** 예는 1, 아니오는 0

**예제**

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "", "", "") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno.png)

하지만 영어를 못 하는 사람은 그것에 어떻게 응답할까요? 조금 더 사용자 친화적이고
재미있게 만들어 봅시다.

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "Language check", "Of Course!!", "?????") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno1.png)


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
