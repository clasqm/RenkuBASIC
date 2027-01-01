# 대화 상자 관련 서브루틴

**다양한 텍스트 기반 위젯을 표시하고 사용자로부터 정보를 얻습니다.**

이 서브루틴은 *dialog* 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지 않으며,
`pkgman install dialog` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로 설정해야
합니다. 서브루틴은 `dialog`의 사용 가능 여부를 확인하지 않습니다.

유감스럽게도 RenkuOS 버전의 dialog에는 위젯이 그려진 직후 검은 선을 만드는 버그가 있고,
가끔 흰 선이 하나 더 생기기도 합니다. 이를 피하는 유일한 방법은 위젯 전체를 전체 화면으로
만드는 것이지만 모든 위젯에서 동작하지는 않습니다. 그 정도는 참을 수 있다면 `dialog`가
가장 빠른 위젯 집합입니다(`stdlib_native`의 위젯은 제외입니다. 슬쩍 눈치를 주죠).

`dialog 위젯`의 색을 바꾸려면 자체 `dialogrc` 파일을 작성해야 합니다.

dialog 위젯은 마우스를 인식합니다!

`RenkuBASIC`의 서브루틴은 대소문자를 구분하지만, 이 라이브러리는
NAMEOFSUBROUTINE, nameofsubroutine, NameOfSubroutine을 모두 받아들입니다. CamelCase로
알려진 마지막 형식이 원래 형태이며 가장 빠릅니다. 나머지 둘은 보통 그것을 가리킬 뿐입니다.
이 상황은 도입 기간에만 지속됩니다. `RenkuBASIC` 1.0에 이르면 라이브러리 최적화가
우선시되어 CamelCase 형식만 남을 것입니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_core`
`import stdlib_dialog`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------
## DialogClear()
화면을 `dialog` 기본 색으로 지웁니다.

이미 많은 루틴에 포함되어 있지만 두 번 해도 해롭지 않습니다.

## DialogEditBox$()
전체 Terminal 텍스트 보기/편집 인터페이스를 엽니다.

편집한 텍스트가 담긴 문자열(사용자가 OK를 누름) 또는 빈 문자열(사용자가 취소함)을
반환합니다.

*사용법*: `a$ = DialogEditBox$(FileToEdit$, Title$, editable)`

- `FileToEdit$`는 이미 존재해야 하며, 아니면 오류가 납니다.
- `Title$`는 빈 문자열일 수 있습니다.
- editable: 1은 예, 0은 아니오

**예제**

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
a$ =  DialogEditBox$("testdialog.bas", "testing 1 2 3", 0)
```

![](imgs/dialog_editbox.png)

## DialogInfoBox()

메시지를 표시하고 즉시 종료합니다.

**사용법**: `DialogInfoBox(text$)`

**반환값**: 없음

## DialogInputBox$()

메시지와 응답을 쓸 수 있는 한 줄 영역이 있는 상자를 표시합니다.

**사용법**: `a$ = DialogInputBox$(text$, ok$, cancel$)`

- `text$`: 위젯에 쓸 텍스트
- `ok$`: OK 버튼의 텍스트 (기본값 OK)
- `cancel$`: Cancel 버튼의 텍스트 (기본값 Cancel)

**예제**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogInputBox$("Write a line of text here.")
```

![](imgs/dialog_inputbox.png)

## DialogMsgBox()

메시지 상자를 표시합니다.

**사용법**: `DialogMsgBox(text$, ok$)`

- `text$`: 질문
- `ok$`: OK 버튼 레이블 (기본값 "Yes")

**예제**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogMsgBox("Help, I am being kept prisoner in a dialog factory!", "So what?")
```

![](imgs/dialog_msgbox.png)

## DialogPasswordBox$()

메시지와 가려진 응답을 쓸 수 있는 한 줄 영역이 있는 상자를 표시합니다.

**사용법**: `a$ = DialogPasswordBox$(text$, ok$, cancel$)`

- `text$`: 위젯에 쓸 텍스트
- `ok$`: OK 버튼의 텍스트 (기본값 OK)
- `cancel$`: Cancel 버튼의 텍스트 (기본값 Cancel)

**예제**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogPasswordBox$("Type your password (will not be displayed):")
```

![](imgs/dialog_passwordbox.png)

## DialogTailBox()

파일의 마지막 열 줄을 표시하고 그 파일의 변화를 반영합니다.

이 루틴은 텍스트 파일의 마지막 열 줄을 상자에 표시하며, 파일의 **끝**에 줄이 추가되면
변화를 표시합니다. 본질적으로 `tail -s` 명령의 `dialog` 판입니다.

프로그램이 로그 파일을 유지하거나 다른 종류의 내부 진행 정보를 만들 때 유용할 수
있습니다.

RenkuBASIC에는 `dialog --tailboxbg`에 해당하는 루틴이 없지만, 이 코드로 만드는 것은 그리
어렵지 않을 것입니다.

**사용법**: `DialogTailBox(filename$)`

**예제**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTailBox("/boot/home/Desktop/readme.md")
```

![](imgs/dialog_tailbox.png)

## DialogTextBox()

텍스트 파일의 내용이 있는 상자를 표시합니다.

**사용법**: `DialogTextBox(filename$)`

**예제**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

![](imgs/dialog_textbox.png)

## DialogYesNo()

텍스트(보통 질문)와 예/아니오로 답할 수 있는 대화 상자를 표시합니다.

**사용법**: `a = DialogYesNo(text$, yes$, no$)`

- `text$`: 질문
- `yes$`: Yes 버튼 레이블 (기본값 "Yes")
- `no$`: No 버튼 레이블 (기본값 "No")

yes$와 no$ 변수의 첫 번째 **대문자**가 그 버튼의 단축키가 되므로 서로 다른지
확인하십시오.

**반환값**: 예는 1, 아니오는 0

**예제**:

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
print DialogYesNo("Will you help me escape from captivity in the dialog factory?", "Don't think so", "Yeah, OK")

```

![](imgs/dialog_yesno.png)


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
