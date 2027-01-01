# 12\. 위젯

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


위젯은 창 안의 컨트롤입니다. 버튼, 체크박스, 슬라이더 등입니다. 각 위젯은 좌표, id,
그리고 자신이 놓인 뷰의 id로 만들어지며, 각각 id를 담은 메시지를 보냅니다.

## 위젯이 프로그램과 소통하는 방법

위젯은 사용되었음을 id가 든 메시지로 알리고, 메시지 루프([10장](10-Windows.html#messages)
참조)가 그것을 받습니다.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "MyButton", "Hello", "Main"
while (not quitting)
    m$ = message$
    if (m$ = "MyButton|") alert "You pressed the button", "Ok", "info"
    if (instr(m$, "_QuitRequested")) quitting = true
wend
window close "Main"
```
메시지는 `|`로 끝나며 여러 개가 함께 도착할 수 있으므로, 권장하는 루프는
`token()`으로 문자열을 나눕니다 ([10장](10-Windows.html#messages) 참조). 각 위젯의 정확한
메시지는 아래 위젯마다 나와 있습니다.

위젯은 canvas가 아니라 창과 뷰에만 놓을 수 있습니다.

## 버튼

### button

`button x1, y1 to x2, y2, id$, label$, view$`는 누르면 id를 보내는 푸시 버튼을
만듭니다.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "Ok", "OK", "Main"
```
![button](../manual-images/12.0.png)

**button image**

이름과 달리 이 위젯은 실제 버튼을 표시하지 않습니다. 이미지를 표시하고 클릭할 수 있게
합니다. 버튼처럼 보이게 하려면 이미지를 그렇게 디자인해야 합니다.

`button image x, y, id$, pressed$, normal$, disabled$, view$`는 얼굴이 이미지 파일인
버튼을 만듭니다. 첫 이미지의 크기가 버튼 크기로 쓰입니다. `disabled$`는 `""`일 수
있습니다. Tracker에서 프로그램을 시작하면 상대 경로가 실패할 수 있으므로 절대 경로를
사용하십시오.

```basic
button image 10, 10, "IconButton", "/boot/home/pressed.png", "/boot/home/normal.png", "", "Main"
```
## 체크박스

### checkbox

`checkbox x, y, id$, label$, selected, view$`는 체크박스를 만들며, `id$:ON`과
`id$:OFF`를 보냅니다.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
checkbox 10, 10, "Check", "Select me", false, "Main"
if (message$ = "Check:ON|") print "selected"
```
![checkbox](../manual-images/12.1.png)

**checkbox image**

`checkbox image x, y, id$, on$, off$, disabledOn$, disabledOff$, selected, view$`는
상자와 레이블 대신 이미지를 사용합니다. 마지막 두 이미지는 `""`일 수 있습니다.

```basic
checkbox image 10, 10, "Check", "on.png", "off.png", "", "", false, "Main"
```
### checkbox set

`checkbox set id$, selected`는 코드에서 체크박스를 선택하거나 해제합니다.

```basic
checkbox set "Check", true
```
## 라디오 버튼

### radiobutton

`radiobutton x, y, id$, label$, activated, view$`는 라디오 버튼을 만듭니다. 한 뷰의
모든 라디오 버튼은 하나의 그룹을 이루며, 사용자는 그중 하나만 선택할 수 있습니다.
각각 자기 id를 보냅니다.

```basic
window open 100, 100 to 200, 200, "Main", "Main"
radiobutton 10, 10, "Radio1", "Classic", true, "Main"
radiobutton 10, 30, "Radio2", "Jazz", false, "Main"
```
![radiobutton](../manual-images/12.3.png)

**radiobutton set**

`radiobutton set id$, activated`는 코드에서 라디오 버튼을 선택하거나 해제합니다. 코드는
한 번에 여러 개를 선택할 수 있지만 거의 유용하지 않습니다.

```basic
radiobutton set "Radio2", true
```
## 슬라이더

### slider

`slider x1, y1 to x2, y2, id$, label$, min, max, view$`는 가로 슬라이더를 만듭니다.
옵션 문자열 `"block, vertical"` 또는 `"triangle, horizontal"` 등은 모양과 방향을
바꿉니다.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
slider 10, 10 to 190, 60, "Level", "Volume", 0, 10, "Main"
```
![slider](../manual-images/12.4.png)

레이블은 짧게 유지하십시오. 긴 레이블은 슬라이더를 그에 맞게 넓힙니다.

### slider get

`slider get id$`는 현재 값을 반환합니다.

```basic
print slider get "Level"
```
### slider set

`slider set id$, value`는 슬라이더를 움직입니다.
`slider set id$, location$, count`는 눈금을 추가하며, location은 `"none"`,
`"bottom"`, `"top"`, `"both"`(세로 슬라이더에서는 `"left"`, `"right"`)입니다.

```basic
slider set "Level", 5
slider set "Level", "both", 5
```
### slider label

`slider label id$, start$, end$`는 슬라이더의 양끝에 레이블을 붙입니다.

```basic
slider label "Level", "quiet", "loud"
```
### slider color

`slider color id$, part$, r, g, b`는 `"barcolor"`(채워진 부분) 또는
`"fillcolor"`(나머지)을 색칠합니다.

```basic
slider color "Level", "barcolor", 0, 128, 255
```
## 스핀 컨트롤

### spincontrol

`spincontrol x, y, id$, label$, min, max, step, view$`는 위아래 화살표가 있는 숫자
필드를 만듭니다.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
spincontrol 10, 10, "Spin", "Count", 0, 100, 5, "Main"
```
![spin control](../manual-images/12.5.png)

**spincontrol get과 spincontrol set**

`spincontrol get id$`는 현재 값을 반환하고, `spincontrol set id$, value`는 값을
설정합니다.

```basic
spincontrol set "Spin", 25
print spincontrol get "Spin"
```
## 상태 표시줄

### statusbar

`statusbar x1, y1 to x2, y2, id$, left$, right$, view$`는 양끝에 레이블이 있는 진행
표시줄을 만듭니다.

```basic
window open 100, 100 to 300, 150, "Main", "Main"
statusbar 10, 10 to 190, 40, "Bar", "Start", "End", "Main"
statusbar set "Bar", "Start", "End", 40
```
![status bar](../manual-images/12.6.png)

**statusbar set**

`statusbar set id$, left$, right$, value`는 표시줄을 `value`(0부터 100)까지 채웁니다.
`statusbar set id$, r, g, b`는 색을 칠합니다.

```basic
statusbar set "Bar", "half way", "done", 50
statusbar set "Bar", 0, 160, 0
```
## 정적 텍스트

### text

`text x, y, id$, text$, view$`는 텍스트 레이블을 놓습니다. 두 번째 좌표 쌍을 주면 그
영역 안에서 레이블을 정렬할 수 있습니다. `draw text`와 달리 `text`는 깜빡이지 않고,
내용을 바꿀 수 있으며, y 좌표는 기준선이 아니라 텍스트의 위쪽입니다.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
text 10, 10, "Label", "Hello World", "Main"
```
![text](../manual-images/12.7.png)

**text set**

`text set id$, alignment$`는 레이블을 만들 때 준 영역 안에서 정렬합니다.
`"Align-Left"`, `"Align-Center"`, `"Align-Right"`입니다.

```basic
text 10, 20 to 190, 40, "Label", "Centred", "Main"
text set "Label", "Align-Center"
```
## 텍스트 컨트롤

### textcontrol

`textcontrol x1, y1 to x2, y2, id$, label$, text$, view$`는 한 줄 텍스트 입력 필드를
만듭니다. 사용자가 Return을 누르면 `id$:text`를 보냅니다.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
textcontrol 10, 10 to 190, 35, "Name", "Name:", "", "Main"
if (instr(message$, "Name")) print textcontrol get$ "Name"
```
![textcontrol](../manual-images/12.8.png)

**textcontrol get$**

`textcontrol get$ id$`는 Return을 누르지 않았어도 텍스트를 반환합니다.

```basic
print textcontrol get$ "Name"
```
### textcontrol clear

`textcontrol clear id$`는 필드를 비웁니다.

```basic
textcontrol clear "Name"
```
### textcontrol set

`textcontrol set id$, block$`는 입력을 `*`로 숨기거나(`true`) 보여 줍니다(`false`).
`textcontrol set id$, text$`는 텍스트를 바꿉니다.
`textcontrol set id$, option$, value$`는 `"align"`(`left`, `center`, `right`),
`"exclude"` 또는 `"include"`(허용 문자), `"length"`(최대 문자 수), `"type"`
(`"number"`은 숫자와 마침표 허용, `"alphanumeric"`은 모두 허용), `"focus"`
(`true`/`false`), `"cursor"`(위치이며 필드에 포커스도 줌)를 설정합니다.

```basic
textcontrol set "Name", true
textcontrol set "Name", "length", "20"
textcontrol set "Name", "type", "number"
```
## 텍스트 편집기

### textedit

`textedit x1, y1 to x2, y2, id$, scrollbarType, view$`는 여러 줄 편집기를 만듭니다.
스크롤바 유형 0은 없음, 1은 세로, 2는 가로, 3은 둘 다입니다. 표준 레이아웃에서 모든
변을 따릅니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
textedit 10, 10 to 290, 190, "Edit", 3, "Main"
textedit add "Edit", "first line"
```
![textedit](../manual-images/12.9.png)

**textedit add**

`textedit add id$, text$`는 텍스트를 덧붙입니다. `textedit clear id$`는 모든 텍스트를
제거합니다. 둘 다 편집기가 편집 불가능할 때도 동작합니다.

```basic
textedit add "Edit", "another line"
```
### textedit get$와 textedit get

`textedit get$ id$`는 전체 텍스트를 반환하고, `textedit get$ id$, line`은 한 줄을
반환합니다. `textedit get id$, option$`은 숫자를 반환합니다. `"countlines"`,
`"countphysicallines"`, `"currentline"`, `"textlength"`, `"cursor-position"`,
`"vertical-scrollbar"`, `"horizontal-scrollbar"`, `"hasChanged"`입니다.
`"Line-Width"`와 `"Line-Height"` 옵션은 줄 번호를 받습니다.

`textedit get id$, "Find", text$`(또는 `"Case-Sensitive-Find"`)는 텍스트가 있는 줄의
번호를 반환하거나 0을 반환합니다.

```basic
print textedit get$ "Edit"
print textedit get "Edit", "countlines"
```
### textedit set

인수가 두 개이면 `textedit set`은 편집 명령을 수행합니다. `"cut"`, `"copy"`,
`"paste"`, `"clear"`, `"select-all"`, `"undo"`입니다.

참/거짓 값과 함께 쓰면 `"editable"`, `"wordwrap"`, `"autoindent"`, `"changed"`(저장 후
초기화하십시오), `"has-autocompletion"`, `"color-case-sensitive"`, `"focus"`를
설정합니다.

숫자와 함께 쓰면 `"autocomplete-start"`(완성이 시작되기 전 문자 수), `"Cursor"`
(오프셋), `"gotoline"`, `"select"`(줄), `"tabwidth"`, `"textwidth"`(둘 다 픽셀)를
설정합니다.

문자열과 함께 쓰면 `"font"`(`draw set`에서처럼), `"autocomplete"`(단어 추가),
`"align"`(`left`, `center`, `right`), 또는 문자열로 포인트 크기를 주는 `"plain"`,
`"fixed"`, `"bold"`를 설정합니다.

```basic
textedit set "Edit", "editable", false
textedit set "Edit", "font", "system-fixed"
textedit set "Edit", "gotoline", 1
```
### textedit color

`textedit color id$, part$, r, g, b`는 `"bgcolor"`, `"textcolor"`, `"color1"`부터
`"color4"`까지, 또는 `"char-color"`를 설정합니다.
`textedit color id$, part$, command$`는 구문 강조에 단어를 추가하며, `"char-color"`는
첫 문자만 강조합니다.

```basic
textedit color "Edit", "color1", 0, 0, 200
textedit color "Edit", "color1", "print"
```
## 하이퍼링크

### texturl

`texturl x, y, id$, label$, address$, view$`는 주소(웹, 이메일, FTP)에 대한 시스템
처리기를 실행하는 클릭 가능한 링크를 놓고, 상황 메뉴와 끌기를 제공합니다.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
texturl 10, 10, "Link", "RenkuOS wiki", "https://wayofrenkuos.miraheze.org", "Main"
```
![hyperlink](../manual-images/12.10.png)

**texturl color**

`texturl color id$, part$, r, g, b`는 `"Label"`, `"Click"`,
`"Mouse-over"` 색을 설정합니다.

```basic
texturl color "Link", "Label", 0, 0, 200
```
## 색 선택기

### colorcontrol

`colorcontrol x, y, id$, view$`는 표준 색 선택기(276 × 54픽셀)를 만듭니다. 메시지를
보내지 않으므로 `colorcontrol get`으로 읽고 `colorcontrol set`으로 설정하십시오.

```basic
window open 100, 100 to 426, 176, "Main", "Main"
colorcontrol 10, 10, "Picker", "Main"
colorcontrol set "Picker", 255, 255, 255
print colorcontrol get "Picker", "red"
```
![colorcontrol](../manual-images/12.11.png)

`colorcontrol get id$, part$`는 `"red"`, `"green"`, `"blue"`를 각각 0부터 255로
반환합니다.

## 달력

### calendar

`calendar x, y, id$, format$, date$, view$`는 드롭다운 달력이 있는 날짜 필드를
만듭니다. 형식은 `"DDMMYYYY"` 또는 `"MMDDYYYY"` 뒤에 `.`, `/` 또는 `\-`를 붙입니다.
예: `"DDMMYYYY."`. 빈 날짜는 오늘을 뜻합니다. 달력은 메시지를 보내지 않습니다.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
calendar 10, 10, "Cal", "DDMMYYYY.", "", "Main"
```
![calendar](../manual-images/12.12.png)

**calendar get$와 calendar set**

`calendar get$ id$`는 선택한 날짜를 달력 자체 형식으로 반환하고,
`calendar set id$, date$`는 같은 형식으로 설정합니다.

```basic
calendar set "Cal", "07.12.2026"
print calendar get$ "Cal"
```
## 옵션과 툴팁

### option set

`option set id$, option$`와 `option set id$, option$, value`는 컨트롤을 조정합니다.


|옵션          |값         |효과                                                  |
|---|---|---|
|`"Auto-Resize"`|`\-`       |뷰를 선호 크기로 조정합니다                            |
|`"Focus"`     |true/false |키보드 포커스를 주거나 제거합니다                      |
|`"Enabled"`   |true/false |컨트롤을 활성화하거나 비활성화합니다                  |
|`"Label"`     |텍스트     |컨트롤의 레이블을 바꿉니다                             |
|`"Visible"`   |true/false |컨트롤을 보이거나 숨깁니다                             |
|`"Bgcolor"`   |색 이름    |배경을 바꿉니다. 예: `"B_PANEL_BACKGROUND_COLOR"`      |

여기의 컨트롤은 체크박스, 라디오 버튼, 슬라이더, 텍스트 컨트롤, 버튼, 색 선택기, 스핀
컨트롤, 달력입니다.

```basic
option set "Ok", "Enabled", false
option set "Ok", "Label", "Not now"
option set "Name", "Focus", true
```
### option color

`option color view$, "BGColor", r, g, b`는 모든 뷰의 배경을 설정합니다. `draw set`과
달리 뷰 자체를 바꾸므로 다시 그려도 유지됩니다.

```basic
option color "Main", "BGColor", 240, 240, 240
```
### tooltip

`tooltip id$, text$`는 마우스가 뷰나 위젯 위에 머물 때 한 줄 힌트를 보여 줍니다. 빈
텍스트는 툴팁을 제거합니다.

```basic
tooltip "Ok", "Save the file and close the window"
```
### tooltip color

`tooltip color "bgcolor"|"textcolor", r, g, b`는 프로그램의 모든 툴팁 색을 바꿉니다.

```basic
tooltip color "bgcolor", 0, 0, 0
tooltip color "textcolor", 255, 255, 255
```
---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
