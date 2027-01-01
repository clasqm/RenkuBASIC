# RenkuBASIC 기본 서브루틴

**여러 BASIC 루틴을 사용합니다.**

이 서브루틴은 BASIC으로 작성되었으며, 몇몇 경우 RenkuOS에 기본 설치되는 `ncurses`의
일부인 `tput`과 몇 가지 일반 GNU 유틸리티 외에는 외부 유틸리티가 필요 없습니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_core`
`import stdlib_native`

--------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------
## ArraySort()
1차원 숫자 배열을 정렬합니다.

**사용법**: `ArraySort(a())`

`a() = ArraySort(a())`는 동작하지 않으므로 시도하지 마십시오.
배열은 전역이어야 합니다. 지역 배열에서는 일관되지 않은 결과가 나왔습니다.

## ArraySort$()
1차원 문자열 배열을 정렬합니다(대소문자 무시).

**사용법**: `ArraySort$(a$())`

`a$() = ArraySort$(a$())`는 동작하지 않으므로 시도하지 마십시오.
배열은 전역이어야 합니다. 지역 배열에서는 일관되지 않은 결과가 나왔습니다.

## BoxHat (Kolumn, Row, Label$)

RenkuOS 제목 탭처럼 보이는 "모자"를 `box` 위에 (보통) 그립니다. RenkuOS 자체 탭과
조화를 이루도록 항상 노랑 위에 검정입니다.

이 루틴은 이 라이브러리의 기본 "box" 명령에 이미 통합되어 있지만 직접 만들 때도 사용할
수 있습니다.

**사용법**: `BoxHat (Kolumn, Row, Label$)`
- *Row*: 상자 모자를 위에서 시작할 위치, 1부터
- *Kolumn*: 상자 모자를 왼쪽에서 시작할 위치, 1부터
- *Label$*: 인쇄할 텍스트

## Capitalize$()

전체를 먼저 소문자로 바꾼 다음 문자열의 각 단어 첫 글자를 대문자로 만듭니다.

Matthew R. Usner의 QBASIC 루틴에서 개작/차용했습니다.

**사용법:** Capitalize$(Orig$)

**예제**

```
import stdlib_native
print Capitalize$("this is a CLEAR case of capitalization")
```

`Capitalise$()`도 받아들이지만 CamelCase 형태만 가능합니다.

## ColorSelector()

기본 색 선택 상자를 표시합니다.

Kdialog, Shanty 등의 색 선택기와 달리 이 기본 색 선택기는 `RenkuBASIC`이 다룰 수 있는
색만 다룹니다. 검정 배경에 검정 텍스트 같은 터무니없는 조합은 받아들이지 않습니다.

루틴은 코드를 출력하며, 이를 `PrintInColor()` 또는 `PrintAtInColor()`에 넘길 수 있습니다.

**사용법:** `a = ColorSelector()`

**반환값:** 다른 루틴이 해석할 수 있는 숫자 변수

**예제**

```
import stdlib_core: import stdlib_native
clear screen
a = ColorSelector()
b$ = LoremIpsum$()
clear screen
PrintInColor(a, b$) 
PrintAtInColor(0,10, 32, b$) 
inkey$
```

![](imgs/native_color_selector.png)

코드를 이미 알고 있거나 사용자가 선택했다면 루틴에 넘기고 선택기를 건너뛸 수 있습니다.

`a = ColorSelector(32)`

이 경우 0을 넘기면 선택기가 다시 나타납니다.

`ColourSelector()`도 사용할 수 있지만 CamelCase 형태만 가능합니다.

## CountIn()

문자열 `String$` 안에서 부분 문자열 `LookFor$`가 발견된 횟수를 반환합니다.

**사용법:** CountIn(Search$, LookFor$, ignorecase)

`ignorecase`: 1은 대소문자 무시 검색, 0(또는 생략)은 대소문자 구분 검색입니다.

**예제**

```
import stdlib_native
print CountIn("AbracadabraABRACADABRA", "ra") // case-sensitive
print CountIn("AbracadabraABRACADABRA", "ra",1) // case-insensitive
```

Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

## Dissolve()

또 다른 화면 지우기 방법

**사용법:** Dissolve(waitfor)

* `waitfor`: 지연 계수이며 1만분의 1초 단위입니다. 최솟값 1, 기본값 5.

**예제:**

```
import stdlib_core: import stdlib_native: clear screen
for f = 1 to 5: LoremIpsum(): next f: wait 2
Dissolve(4): inkey$: exit
```
Matthew R. Usner의 QuickBASIC 루틴에서 영감을 받았지만, 여기 남은 그의 코드는 많지
않습니다.

## HollowBox ()

RenkuOS 스타일의 빈 상자를 화면에 그립니다.

**사용법**: `HollowBox (Kolumn, Row, Width, Height, BoxColor$, Bordercolor$, Label$)`
- *Row*: 상자를 위에서 시작할 위치, 1부터 — 노란 탭을 위한 공간을 남기십시오!
- *Kolumn*: 상자를 왼쪽에서 시작할 위치, 1부터
- *Width*: 상자의 너비 — TerminalWidth로 터미널 오른쪽 가장자리를 넘지 않는지
  확인하십시오.
- *Height*: 상자의 높이 — TerminalHeight로 터미널 아래쪽 가장자리를 넘지 않는지
  확인하십시오.
- *BoxColor$*: 상자의 색
- *BorderColor$*: 테두리의 색 — 다음 색을 사용할 수 있습니다: "black", "blue",
  "green", "cyan", "red", "magenta", "white", "reverse".
- *Label$*: 노란 탭의 레이블. 탭을 원하지 않으면 빈 문자열로 두십시오.

예제:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
HollowBox (25, 12, 40,10,"blue", "red", "Another example") : inkey$
```
![](imgs/native_hollowbox.png)

## InfoBox()

정보 텍스트가 있는 상자를 표시합니다.

텍스트는 항상 45열로 줄바꿈되고 Terminal 가운데에 배치됩니다. 위젯은 내용에 따라 세로
크기가 조정되지만 사용자의 Terminal은 80×25일 수 있습니다. 약 900자까지 쓸 수
있습니다. 전쟁과 평화를 넣지 마십시오!

**사용법**: `InfoBox(text$, label$)`

- `texts$`: 서식을 지정할 텍스트
- `label$`: 위젯 제목 탭의 레이블. 탭을 원하지 않으면 빈 문자열로 두십시오.

**예제:**

```
import stdlib_native: clear screen
a$ = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."
InfoBox(a$, "Lorem Ipsummmmm...")
inkey$ : exit
```

![](imgs/native_infobox.png)

## InvertString$()

"12345"는 "54321"을 반환합니다.

Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

**사용법**: `a$ = InvertString$(StringToInvert$)`

**예제**: `clear screen: print InvertString$ ("abcdefghijklmnopqrstuvwxyz")`

## PrintAtInColor()

지정한 위치에 지정한 색으로 문자열을 인쇄합니다.

이 루틴은 `ColorSelector()`에서 얻은 색 코드를 사용하거나, 이 시점에서 코드를 직접
넘길 수 있습니다.

**사용법:** PrintAtInColor(x,y, code, text$)

**예제:** `ColorSelector()` 참조

`PrintAtInColour()`도 사용할 수 있지만 CamelCase 형태만 가능합니다.

## PrintCentered()

커서의 현재 세로 위치에서 화면 가운데에 문자열을 인쇄합니다.

커서가 현재 왼쪽 여백에 있다고 가정합니다.

전체 줄이 덮어쓰입니다.

**사용법:** `PrintCentered(astring$, revprint)`

* `revprint`: 0(또는 생략)은 일반 인쇄, 1은 반전 인쇄

`revprint`에 다른 코드를 주면 `ColorSelector()`에서 얻은 색 코드로 해석합니다.

`PrintCentred()`도 받아들이지만 CamelCase 형태만 가능합니다.

**예제**

```
clear screen: import stdlib_native
PrintCentered("Abracadabra ABRACADABRA",0)
PrintCentered("Abracadabra ABRACADABRA",1)
PrintCentred("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printcentered.png)

## PrintInColor()

현재 커서 위치에 지정한 색으로 문자열을 인쇄합니다.

이 루틴은 `ColorSelector()`에서 얻은 색 코드를 사용하거나, 이 시점에서 코드를 직접
넘길 수 있습니다.

**사용법:** PrintInColor(code, text$)

**예제:** `ColorSelector()` 참조

`PrintInColour()`도 사용할 수 있지만 CamelCase 형태만 가능합니다.

## PrintRight()

커서의 현재 세로 위치에서 화면 오른쪽에 맞춰 문자열을 인쇄합니다.

커서가 현재 왼쪽 여백에 있다고 가정합니다.

전체 줄이 덮어쓰입니다.

**사용법:** `PrintRight(thestring$, revprint)`

* `revprint`: 0(또는 생략)은 일반 인쇄, 1은 반전 인쇄

`revprint`에 다른 코드를 주면 `ColorSelector()`에서 얻은 색 코드로 해석합니다.

**예제**

```
clear screen: import stdlib_native
PrintRight("Abracadabra ABRACADABRA",0)
PrintRight("Abracadabra ABRACADABRA",1)
PrintRight("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printright.png)

## Reverse$()

문자열을 뒤집습니다.

ABCDE는 EDCBA를 반환합니다.

**사용법:** a$ = Reverse$(Text$)

**예제**

```
import stdlib_native
print Reverse$("this is a CLEAR case of reversion")
```

Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

## RotateLeft$()

"1234567890"은 "2345678901"을 반환합니다.

Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

**사용법**: a$ = RotateLeft$(text$)

## RotateRight()

"1234567890"은 "0123456789"를 반환합니다.

Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

**사용법**: a$ = RotateRight$(text$)

## SolidBox()

RenkuOS 스타일의 채워진 상자를 화면에 그립니다.

**사용법**: `SolidBox (Kolumn, Row, Width, Height, BoxColor$, Label$)`

- *Row*: 상자를 위에서 시작할 위치, 1부터 — 노란 탭을 위한 공간을 남기십시오!
- *Kolumn*: 상자를 왼쪽에서 시작할 위치, 1부터
- *Width*: 상자의 너비 — TerminalWidth로 터미널 오른쪽 가장자리를 넘지 않는지
  확인하십시오.
- *Height*: 상자의 높이 — TerminalHeight로 터미널 아래쪽 가장자리를 넘지 않는지
  확인하십시오.
- *BorderColor$*: 테두리의 색 — 다음 색을 사용할 수 있습니다: "black", "blue",
  "green", "cyan", "red", "magenta", "white", "reverse".
- *Label$*: 노란 탭의 레이블. 탭을 원하지 않으면 빈 문자열로 두십시오.

터미널이 80×25보다 작으면 실패합니다. 미안하지만 여기서는 합리적인 크기를 가정해야
합니다. 사용자에게 터미널 크기를 바꾸라고 경고를 표시할 수 있습니다.

예제:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
```
![](imgs/native_solidbox.png)

## ShadowBox()

모자 없이 반전 색으로 된 상자이며, "그림자"를 만드는 데 사용합니다.

저는 위에 그려질 일반 상자에서 한 칸 아래, 두 칸 오른쪽에 두는 것을 좋아하지만, 직접
실험해 보십시오.

밝은 배경에서 가장 잘 보입니다.

**사용법**: `ShadowBox(Kolumn, Row, Width, Height)`

**예제**

```
#!  renkubasic
import stdlib_native: clear screen
ShadowBox (7,6,50,8)
SolidBox (5,5,50,8,"cyan", "An example"): inkey$
```

![](imgs/native_shadowbox.png)

## SlideL2RBottom()

왼쪽 아래에서 시작하여 텍스트를 왼쪽에서 오른쪽으로 밉니다.

**사용법:** `SlideL2RBottom(text$, inverse, delay)`

`text$`: 미는 텍스트
`inverse`: 0은 일반 텍스트, 1은 반전 색
`delay`: 글자 사이의 지연. 기본값: 0.1초

**참고**: 이 루틴은 텍스트 줄이 위로 스크롤되는 것을 피하기 위해 맨 아래 오른쪽 셀까지
밀지 않습니다.

## SlideL2RTop()
왼쪽 위에서 시작하여 텍스트를 왼쪽에서 오른쪽으로 밉니다.
## TeleType()

텍스트를 천천히 씁니다.

현재 커서 위치에서 시작하여 한 번에 한 글자씩 텍스트를 인쇄합니다. 지연은 밀리초
(1/1000초) 단위이며(지연 1000 = 1초), 0 이하의 값을 주면 기본값 50/1000초가
사용됩니다. SUB 중에 키를 누르면 남은 문자열이 지연 없이 인쇄됩니다.

**사용법:** TeleType(Text$, Delay)

+ `Text$`: 쓸 텍스트
+ `Delay`: 밀리초 단위 지연(기본값 50)


**예제**

```
import stdlib_core: import stdlib_native: clear screen
a$ = LoremIpsum$()
TeleType(a$, 200)
TeleTypePlus(a$, 200)
inkey$
```
Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

## TeleTypePlus()

텍스트를 천천히 씁니다.

위의 TeleType과 같지만 공백과 구두점에 추가 대기 상태를 넣어 다른 쪽에서 사람이
타이핑하는 듯한 느낌을 높입니다. 미묘한 차이입니다.

## TextBox()

텍스트 파일을 표시합니다.

이 명령은 `less`로 텍스트 파일을 표시하고, 대체로 `more`를 사용합니다.

`stdlib_files` 라이브러리를 불러와야 합니다.

**사용법:** `TextBox(filename$)`

**예제**

```
import stdlib_core: import stdlib_native: import stdlib_files: clear screen
TextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

## TextInputBottom$()

터미널 아래쪽에 사용자가 응답을 입력할 수 있는 위젯을 만듭니다.

**사용법**: a$ = TextInputBottom$(text$, label$)

- `text$`: 위젯에 인쇄할 텍스트 또는 질문
- `label$`: 노란 탭의 레이블. 탭을 원하지 않으면 빈 문자열로 두십시오.

**예제**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputBottom$(b$, "The question is ...")
print at (0,0) a$
inkey$:exit
```

![](imgs/native_textinputbottom.png)

## TextInputTop$()

터미널 위쪽에 사용자가 응답을 입력할 수 있는 위젯을 만듭니다.

**사용법:** a$ = TextInputTop$(text$)

- `text$`: 위젯에 인쇄할 텍스트 또는 질문

이 위젯은 노란 레이블을 받지 않습니다. 시도해 봤지만 우스꽝스러워 보였습니다.

**예제**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputTop$(b$)
print at (0,20) a$;
inkey$:exit

```

![](imgs/native_textinputtop.png)

## TodaysDate$()

현재 날짜를 더 사람에게 친숙한 형식으로 제시합니다.

미안하지만 영어에서만 동작합니다. 번역을 보내 주고 싶으면 보내 주십시오.

**사용법**: `TodaysDate$(form)`

`form`이 0(또는 생략)이면 결과는 숫자와 문자가 섞인 형식입니다. 아마 그 이름이 있을
것입니다.

```
print TodaysDate$(0)

Sunday, the 3rd of August, 2025
```

`form`에 다른 값을 주면 날짜가 완전히 단어로 번역됩니다. 조금 느릴 수 있습니다.

```
Print TodaysDate$(1)

Sunday, the third of August, 2025
```

## TriggerStrip()

터미널 아래쪽에 한 줄 띠를 두며, 최대 네 개의 '버튼'을 넣습니다.

그 위에 지침이 있는 선택적 두 번째 띠를 둘 수도 있습니다.

**사용법:** `TriggerStrip(instructions$, trigger1$, trigger2$, trigger3$, trigger4$)`

- `instructions$`: 있으면 버튼 위에 간단한 지침이 있는 두 번째 띠를 만드는 데 사용됩니다.
- `trigger1$`부터 `trigger4$`: '버튼'의 텍스트입니다. 네 개가 모두 필요 없으면(예: OK
  버튼 하나만) 뒤에서부터 나머지를 빈 문자열로 둘 수 있습니다!

**예제**

`TriggerStrip()`은 단독으로 사용할 수 있습니다.

```
import stdlib_native: clear screen
TriggerStrip("How likely are you to use this widget?", "Certain", "Probably", "Possibly", "")
inkey$
```

![](imgs/native_triggerstrip.png)

또는 `InfoBox`와 함께 사용할 수 있습니다.

```
import stdlib_native: clear screen
abouttstrip$ = "The TriggerStrip routine puts a one-line strip at the bottom of the Terminal, "
abouttstrip$ = abouttstrip$ + "with up to four 'buttons'. It can also have "
abouttstrip$ = abouttstrip$ + "an optional second strip above it with instructions. "
abouttstrip$ = abouttstrip$ + "How likely are you to use this widget?"
InfoBox(abouttstrip$, "About TriggerStrip$")
TriggerStrip("", "Certain", "Probably", "Possibly", "Unlikely")
inkey$
```

![](imgs/native_triggerstripinfobox.png)



---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
