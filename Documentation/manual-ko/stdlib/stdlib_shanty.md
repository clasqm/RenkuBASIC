# Shanty 관련 서브루틴

**다양한 그래픽 위젯을 표시하고 사용자로부터 정보를 얻습니다.**

이 서브루틴은 *shanty* 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지 않으며,
`pkgman install shanty` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로 설정해야
합니다. 이 루틴은 *shanty*의 사용 가능 여부를 확인하지 않습니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.

`import stdlib_shanty`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------

## ShantyCalendar$()
달력 위젯에서 날짜를 고릅니다.

**사용법**: `a$ = ShantyCalendar$(Title$,Text$, year$, month$, day$)`

- `Title$`: 제목 표시줄에 나타날 텍스트
- `Text$`: 위젯에 나타날 텍스트
- `year$`: 기본 연도 예: "1960"
- `month$`: 기본 월 예: "2" 또는 "02"
- `day$`: 기본 일 예: "11"

모두 빈 문자열로 줄 수 있으며, 그러면 내장 기본값이 사용됩니다. 시작 날짜는 오늘을
기본값으로 합니다.

선택한 날짜를 미국 형식 MM/DD/YY로 반환합니다.
`--date-format`은 고장 난 듯합니다.

**예제**

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyCalendar$ ("Date selector", "Pick a date", "1960", "2", "11")
```

![](imgs/shanty_date.png)

## ShantyColor$()

색 선택기를 표시합니다.

**사용법**: `a$ = ShantyColor$(Title$)`

- `Title$`: 제목 표시줄에 나타날 텍스트 (빈 문자열일 수 있음)

선택한 색 코드가 든 16진수 문자열을 반환합니다.

**예제**: `Print ShantyColor$("Pick a colour")`

## ShantyError()

"Error" 아이콘과 버튼 하나가 있는 대화 상자를 만듭니다.

**사용법**: `ShantyError (Text$)`

- Text$: 대화 상자에 나타날 텍스트

**예제**: `ShantyError ("This is an example of a Shanty error box\nNote how we can break it up with a LF")`

![](imgs/shanty_error.png)

## ShantyInfo()

"info" 아이콘과 버튼 하나가 있는 대화 상자를 만듭니다.

**사용법**: `ShantyInfo (Text$)`

- Text$: 대화 상자에 나타날 텍스트

**예제**: `ShantyInfo ("This is an example of a Shanty info box\nNote how we can break it up with a LF")`

![](imgs/shanty_info.png)

## ShantyNotify()

왼쪽 아래 모서리에 알림을 표시합니다.

**SHANTY가 고쳐질 때까지 이것을 사용하지 마십시오.**

참고로 Boxer에서는 완벽하게 동작합니다.

**사용법**: `ShantyNotify(Title$, Text$)`

- `Title$`: 제목 표시줄에 나타날 텍스트
- `Text$`: 위젯에 나타날 텍스트

## ShantyOpenFile$()

파일 열기 모드로 Shanty 파일 패널을 엽니다. 항목 하나만 선택할 수 있습니다.

**사용법**: `a$ = ShantyOpenFile$(Title$)`

- `Title$` - 제목 탭에 인쇄할 텍스트

**반환값**: 선택한 파일 이름을 문자열로 반환합니다.

**예제**:

```
#!  renkubasic
import stdlib_shanty:clear screen
FTitle$ = "Pick a file"
print ShantyOpenFile$(FTitle$)
```

![](imgs/shanty_openfile.png)

## ShantyOpenFolder$()

디렉터리 열기 모드로 Shanty 파일 패널을 엽니다. 항목 하나만 선택할 수 있습니다.

**사용법**: `a$ = ShantyOpenFolder$(Title$)`

- `Title$` - 제목 탭에 인쇄할 텍스트

**반환값**: 선택한 디렉터리 이름을 문자열로 반환합니다.

**예제**:

```
#!  renkubasic
import stdlib_shanty:clear screen
DTitle$ = "Pick a folder"
print ShantyOpenFolder$(DTitle$)
```

![](imgs/shanty_openfolder.png)

## ShantyQuestion()

버튼 두 개가 있는 메시지 대화 상자를 표시합니다.

**사용법**: `a= ShantyQuestion(text$, yes$, no$)`

- `text$`: 표시할 텍스트
- `yes$`: Yes/OK 버튼의 텍스트 (기본값: Yes)
- `no$`: No/Cancel 버튼의 텍스트 (기본값: No)

**반환값**: 예는 1, 아니오는 0

**예제:**

```
import stdlib_shanty: clear screen
print ShantyQuestion("Is this a question?", "Yes", "No")
```
![](imgs/shanty_question.png)

## ShantySaveFile$()

파일 저장 모드로 Shanty 파일 패널을 엽니다. 항목 하나만 선택할 수 있습니다.

**사용법**: `a$ = ShantySaveFile$(Title$, DefName$)`

- `Title$` - 제목 탭에 인쇄할 텍스트
- `DefName$` - 기본으로 채워질 파일 이름

**반환값**: 선택한 파일 이름을 문자열로 반환합니다.

**예제**:

```
#!  renkubasic
import stdlib_shanty:clear screen
FTitle$ = "Save a file"
print ShantySaveFile$(FTitle$, "test.txt")
```

![](imgs/shanty_savefile.png)

## ShantySaveFolder$()

디렉터리 저장 모드로 Shanty 파일 패널을 엽니다. 항목 하나만 선택할 수 있습니다.

**사용법**: `a$ = ShantySaveFolder$(Title$, DefName$)`

- `Title$` - 제목 탭에 인쇄할 텍스트
- `DefName$` - 기본으로 채워질 파일 이름

**반환값**: 선택한 디렉터리 이름을 문자열로 반환합니다.

**예제**:

```
#!  renkubasic
import stdlib_shanty:clear screen
DTitle$ = "Create a folder"
print ShantySaveFolder$(DTitle$, "testing")
```

![](imgs/shanty_savefolder.png)

## ShantyScale10()

0부터 10까지의 슬라이드 눈금이 있는 위젯을 표시합니다.

**사용법**: a= ShantyScale10(text$)

- `text$`: 위젯에 인쇄할 텍스트 (기본값: Adjust the scale value)

**반환값**: 선택한 값을 숫자 변수로 반환합니다.

참고: Cancel을 누르면 0을 반환합니다.

## ShantyScale100()

0부터 100까지의 슬라이드 눈금이 있는 위젯을 표시합니다.

**사용법**: a= ShantyScale100(text$)

**반환값**: 선택한 값을 숫자 변수로 반환합니다.

- `text$`: 위젯에 인쇄할 텍스트 (기본값: Adjust the scale value)

참고: Cancel을 누르면 0을 반환합니다.

## ShantyTextInfo()

텍스트 파일을 표시합니다. 편집할 수 없으며 도움말 파일 등을 표시하는 데 쓰입니다.

**사용법**: `ShantyTextInfo(FileName$, Title$)`

- `FileName$`: 표시할 파일
- `Title$`: 제목 표시줄의 텍스트

**예제**

```
#!  renkubasic
import stdlib_shanty
ShantyTextInfo ("stdlib_shanty.yab", "An Example")
```

![](imgs/shanty_textinfo.png)

## ShantyTextInfo$()

텍스트 파일을 표시합니다. ShantyTextInfo()와 비슷하지만 편집할 수 있습니다.

**반환값**: 편집한 텍스트를 문자열로 반환합니다.

**사용법**: `a$ = ShantyTextInfo(FileName$, Title$)`

- `FileName$`: 편집할 파일
- `Title$`: 제목 표시줄의 텍스트

## ShantyTextInput$()

사용자가 한 줄의 텍스트를 입력할 수 있는 위젯을 표시합니다.

**사용법**: `a$ = ShantyTextInput$(Title$, Text$, DefaultText$, hide)`

- `Title$`: 제목 표시줄에 나타날 텍스트
- `Text$`: 위젯에 나타날 텍스트
- `DefaultText$`: 입력 필드에 처음 나타날 텍스트
- `Hide`: 입력한 텍스트를 숨기려면 1, 아니면 0

모두 빈 문자열로 줄 수 있으며, 그러면 내장 기본값이 사용됩니다.

**예제 1**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "This is a test of the shanty text input box", "some text")
```

![](imgs/shanty_textinput1.png)

**예제 2**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "Enter a password", "", 1)
```

![](imgs/shanty_textinput2.png)

## ShantyWarning()

"Warning" 아이콘과 버튼 하나가 있는 대화 상자를 만듭니다.

**사용법**: `ShantyWarning (Text$)`

- Text$: 대화 상자에 나타날 텍스트

**예제**: `ShantyWarning ("This is an example of a Shanty warning box\nNote how we can break it up with a LF")`

![](imgs/shanty_warning.png)


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
