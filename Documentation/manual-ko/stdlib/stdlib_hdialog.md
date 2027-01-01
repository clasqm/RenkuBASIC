# Hdialog 관련 서브루틴

**다양한 그래픽 위젯을 표시하고 사용자로부터 정보를 얻습니다.**

이 서브루틴은 *hdialog* 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지 않으며,
`pkgman install hdialog` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로 설정해야
합니다. 서브루틴은 *hdialog*의 사용 가능 여부를 확인하지 않습니다.

이 라이브러리에서는 `hdialog`가 가장 적절한 너비와 높이를 자동으로 정하도록 하지만, 직접
다루고 싶으면 이 서브루틴을 개작할 수 있습니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_core`
`import stdlib_hdialog`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------

## HD_Checkbox$()

옵션이 있는 체크박스를 표시합니다.

**사용법**: a$ = `HD_CheckBox$(tab, Msg$, Options$, Title$)`

- *tab:* 1은 탭 표시, 0은 탭 없음 (모달처럼 보이지만 모달 동작은 아님)
- *Msg$:* 대화 상자에 표시할 메시지
- *Options$:* 하나를 골라야 하는 옵션 문자열입니다. 한 단어여야 하지만(공백 없음),
  밑줄이나 줄바꿈 없는 공백(유니코드 U+00A0)을 사용할 수 있습니다. 줄바꿈 없는 공백도
  반환되므로 분리할 준비를 하십시오! 아니면 그냥 한 단어 옵션을 고수하십시오.
- *Title$:* 탭이 있으면 탭에 인쇄될 내용입니다. 빈 문자열일 수 있습니다. 탭 없는 대화
  상자에서는 무시됩니다.

**반환값**: 선택한 옵션을 문자열로 반환합니다. 여러 개가 선택되면 LF로 구분하여
반환합니다.

**예제**:
```
import stdlib_core: import stdlib_hdialog
print HD_Checkbox$(1, "How good is RenkuBASIC?\nSelect one or more options", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_checkbox.png)

Msg$에 LF(`\n`)를 넣어 두 줄로 나눌 수 있는 방법을 보십시오.

## HD_Color$()

RenkuOS 색 선택기를 표시합니다.

**사용법**: `a$ = HD_Color$ (tab, Msg$, Title$)`

- *tab:* 1은 탭 표시, 0은 탭 없음 (모달처럼 보이지만 모달 동작은 아님)
- *Msg$:* 대화 상자에 표시할 메시지
- *Title$:* 탭이 있으면 탭에 인쇄될 내용입니다. 비어 있을 수 있습니다. 탭 없는 대화
  상자에서는 무시됩니다.

**반환값**: 선택한 색 코드를 16진수 형식의 RGB 문자열로 반환합니다.

**예제**:
```
import stdlib_core: import stdlib_hdialog
print HD_Color$(0, "Pick a colour","")
```

![](imgs/hdialog_color.png)

## HD_Info()

메시지를 표시합니다(RenkuOS의 버튼 하나짜리 `alert`와 비슷함).

**사용법**: HD_Info(tab, Msg$, Title$)
- *tab:* 1은 탭 표시, 0은 탭 없음 (모달처럼 보이지만 모달 동작은 아님)
- *Msg$:* 대화 상자에 표시할 메시지
- *Title$:* 탭이 있으면 탭에 인쇄될 내용입니다. 비어 있을 수 있습니다. 탭 없는 대화
  상자에서는 무시됩니다.

**반환값**: 없음

**예제**:
```
import stdlib_core: import stdlib_hdialog
HD_Info(1, "This is a hdialog Info widget\nNote how we can split the\ntext with a linefeed","Info!")
```

![](imgs/hdialog_info.png)

## HD_Input$()

한 줄 텍스트 입력 위젯을 표시합니다.

**사용법**: a$ = HD_Input(tab, Msg$, Title$)

- *tab:* 1은 탭 표시, 0은 탭 없음 (모달처럼 보이지만 모달 동작은 아님)
- *Msg$:* 대화 상자에 표시할 메시지
- *Title$:* 탭이 있으면 탭에 인쇄될 내용입니다. 비어 있을 수 있습니다. 탭 없는 대화
  상자에서는 무시됩니다.

**반환값**: 입력한 텍스트를 문자열로 반환합니다.

**예제**:
```
import stdlib_core: import stdlib_hdialog
print HD_Input$(1, "Send us your honest opinion of RenkuBASIC","RenkuBASIC customer feedback")
```

![](imgs/hdialog_input.png)

## HD_Radiobox$()

옵션이 있는 라디오 상자를 표시합니다. HD_Checkbox와 비슷하지만 옵션 하나만 선택할 수
있습니다.

**사용법**: a$ = `HD_RadioBox$(tab, Msg$, Options$, Title$)`

- *tab:* 1은 탭 표시, 0은 탭 없음 (모달처럼 보이지만 모달 동작은 아님)
- *Msg$:* 대화 상자에 표시할 메시지
- *Options$:* 하나를 골라야 하는 옵션 문자열입니다. 한 단어여야 하지만(공백 없음),
  밑줄이나 줄바꿈 없는 공백(유니코드 U+00A0)을 사용할 수 있습니다. 줄바꿈 없는 공백도
  반환되므로 분리할 준비를 하십시오! 아니면 그냥 한 단어 옵션을 고수하십시오.
- *Title$:* 탭이 있으면 탭에 인쇄될 내용입니다. 비어 있을 수 있습니다. 탭 없는 대화
  상자에서는 무시됩니다.

**반환값**: 선택한 옵션을 문자열로 반환합니다.

**예제**:
```
import stdlib_core: import stdlib_hdialog
print HD_Radiobox$(1, "How good is RenkuBASIC? Select one option", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_radiobox.png)

## HD_YesNo()

예 또는 아니오 옵션이 있는 질문 상자를 표시합니다.

**사용법**: a = HD_YesNo(tab, Msg$, Title$)
- *tab:* 1은 탭 표시, 0은 탭 없음 (모달처럼 보이지만 모달 동작은 아님)
- *Msg$:* 대화 상자에 표시할 메시지
- *Title$:* 탭이 있으면 탭에 인쇄될 내용입니다. 빈 문자열일 수 있습니다. 탭 없는 대화
  상자에서는 무시됩니다.

**반환값**: 예는 1, 아니오는 0

**예제**:
```
import stdlib_core: import stdlib_hdialog
print HD_YesNo(1, "Do you really, really like  RenkuBASIC?","RenkuBASIC customer feedback")
```

![](imgs/hdialog_yesno.png)


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
