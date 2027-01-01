# 11\. 뷰와 그리기

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------

뷰는 창을 영역으로 나눕니다. 각 뷰에는 id가 있고, 왼쪽 위 모서리가 0,0부터 시작하는
자체 좌표계가 있으며, 그림, 위젯, 추가 뷰를 담을 수 있습니다. 창 자체도 뷰이므로 많은
간단한 프로그램은 위젯을 창에 직접 그리는 것으로 충분합니다. 하지만 뷰를 중간 구조로
사용하면 장점이 있습니다. 더 이상 필요 없을 때 위젯이 모두 포함된 뷰를 파괴할 수
있습니다.

## view

`view x1, y1 to x2, y2, id$, parent$`는 `parent$` 안에 일반 뷰를 만듭니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw set "bgcolor", 220, 220, 255, "Area"
```
이것은 가장 기본적인 종류의 뷰입니다. 존재한다는 시각적 표시를 주지 않습니다.

**view get**

`view get id$, option$`은 속성을 반환합니다. `"Position-X"`, `"Position-Y"`,
`"Width"`, `"Height"`, `"Exists"`, `"Focused"`입니다. 마지막 두 개는 1 또는 0을
반환합니다.

```basic
print view get "Area", "Width"
print view get "Area", "Focused"
```
### view remove

`view remove id$`는 뷰와 그 안의 모든 것을 삭제합니다. 창 자체는 이렇게 제거할 수
없으므로 `window close`를 사용하십시오. 다른 곳에 메뉴나 드롭 상자가 있는 상태에서 뷰를
제거하면 내부 정보가 지워질 수 있으며, 메뉴 단축키가 있는 뷰는 절대 제거하면 안
됩니다. 창 id$와 달리 뷰 id$는 제거 후 다시 사용할 수 있습니다.

```basic
view 10, 10 to 100, 100, "Temp", "Main"
view remove "Temp"
```
### view dropzone

`view dropzone id$`는 뷰가 그 위에 떨어뜨린 파일을 받도록 합니다. 떨어진 경로는
메시지로 도착하며, 여러 파일을 떨어뜨리면 역순으로 옵니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Drop", "Main"
view dropzone "Drop"
if (instr(message$, "Drop")) print "a file was dropped on Drop"
```
### view scale

`view scale id$, option$, factor`는 뷰와 그 안에 그려진 모든 것의 크기를 조정합니다.
factor 1.0이 보통 크기입니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw rect 0, 0 to 100, 100, "Area"
view scale "Area", "Scale", 0.5
```
### view replicant

`view replicant id$`는 `id$` 뷰를 레플리컨트 컨테이너로 만듭니다. 그러면 레플리컨트를
뷰 위로 끌어다 놓을 수 있습니다. 레플리컨트는 뷰의 경계 안에 머뭅니다. 뷰는 이미
존재해야 합니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```



## boxview

`boxview x1, y1 to x2, y2, id$, label$, lineType, parent$`는 레이블이 있는 테두리를
가진 뷰를 만듭니다. 선 유형 0은 테두리 없음, 1은 단순 선, 2는 장식 선입니다. 레이블이
비어 있으면 레이블을 표시하지 않습니다. boxview의 사용 가능한 영역은 테두리 안쪽
조금 안에서 시작하므로 그리기가 테두리를 덮지 않으며, 자식은 그 안쪽 영역을 기준으로
한 좌표를 사용합니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
boxview 10, 10 to 190, 190, "Box", "Options", 0, "Main"
```
### boxview set

`boxview set id$, option$, value$`는 `"Label"` 또는 `"Line"` 유형을 바꿉니다.

```basic
boxview set "Box", "Label", "Settings"
boxview set "Box", "Line", "1"
```
![boxview](../manual-images/11.0.png)

boxview는 `view remove`로 제거합니다.

## canvas

`canvas x1, y1 to x2, y2, id$, parent$`는 비트맵에 그리는 뷰이므로 깜빡이지 않고
`draw flush`가 필요 없습니다. 크기가 고정되어 있고 크기를 조정할 수 없으며, 흰색으로
시작하고 기본 그리기 색은 검정입니다. `draw flush`는 canvas를 지울 수 없습니다. 그리기가
곧바로 비트맵에 들어가므로 비울 큐가 없습니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
canvas 10, 10 to 190, 190, "Pad", "Main"
draw circle 90, 90, 60, "Pad"
```
![canvas](../manual-images/11.14.png)

**layout**

`layout layout$, view$`는 이 명령 뒤에 뷰의 창에 만들어지는 위젯의 크기 조정 동작을
정합니다. 그림은 영향을 받지 않습니다.

- `"Standard"`: 위젯이 아래쪽과 오른쪽 가장자리를 따르며, 목록 상자와 텍스트 편집은
  예외로 모든 변을 따릅니다.
- `"All"`: 모든 변을 따르고 크기를 조정합니다.
- `"None"`: 위쪽과 왼쪽 가장자리를 따릅니다.
- 가로 부분과 세로 부분의 조합(이 순서대로): `"Left"`, `"Right"`, `"Left, Right"`,
  `"H-Center"`, 그리고 `"Top"`, `"Bottom"`, `"Top, Bottom"`, `"V-Center"`. 예:
  `"Right, Top"`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
layout "All", "Main"
button 10, 10 to 100, 40, "Ok", "Ok", "Main"
```
## 스크롤바

`scrollbar id$, type, view$`는 뷰를 스크롤 가능하게 만듭니다. `scrollbar get`은
위치를 반환하고, `scrollbar set`은 테두리, 위치, 범위, 단계 크기를 바꿉니다.

```basic
window open 100, 100 to 300, 300, "MainWindow", "Main"
view 0,0 to 185,200, "Main", "MainWindow"
scrollbar "Box", 1, "Main"
print scrollbar get "Box", "Vertical"
```
![스크롤바가 있는 뷰](../manual-images/11.1.png)

위 예제에서 보듯이 뷰는 스크롤바를 위해 약 15픽셀의 공간을 남겨야 합니다. 스크롤바는
뷰 자체의 일부가 아니라 옆(또는 아래)에 붙습니다.

`scrollbar set`은 테두리 옵션(`"no-border"`, `"plain-border"`, `"fancy-border"`) 또는
`"Vertical Position"`, `"Horizontal Position"`, 최소와 최대가 있는
`"Vertical Range"`, `"Horizontal Range"`, 작은 단계와 큰 단계가 있는
`"Vertical Steps"`, `"Horizontal Steps"` 옵션을 받습니다. 기본값은 위치 0, 범위 1000,
단계 1과 10입니다.

```basic
scrollbar set "Box", "plain-border"
scrollbar set "Box", "Vertical Range", 0, 500
scrollbar set "Box", "Vertical Steps", 5, 50
```
창도 뷰의 일종이지만 창에 스크롤바를 직접 추가할 수는 없습니다.

뷰를 정말로 스크롤하고 싶은지 신중하게 생각하십시오. 제대로 만들기 어려우며, 사용자가
크기를 바꾼 뒤 창 한가운데에 스크롤바가 남을 수 있습니다. 창이 모든 위젯에 비해 크지
않으면 탭 뷰로 나누는 것이 더 나을 수 있습니다(아래 참조). 많은 위젯에는 자체
스크롤바도 있습니다.

## 분할 뷰

`splitview x1, y1 to x2, y2, id$, vertical, normalStyle, parent$`는 끌 수 있는 구분선으로
분리된 두 뷰 `id$1`과 `id$2`를 만듭니다. `vertical`은 세로 구분선(나란히)을,
`normalStyle`은 두꺼운 구분선을 고릅니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
splitview 10, 10 to 390, 290, "Split", true, true, "Main"
draw set "bgcolor", 220, 220, 255, "Split1"
draw set "bgcolor", 255, 240, 220, "Split2"
```
![splitview](../manual-images/11.2.png)

`splitview get id$, "Divider"`는 구분선 위치를 반환하고,
`splitview set id$, "Divider", position`은 위치를 옮기며,
`splitview set id$, "MinimumSizes", a, b`는 이동 범위를 제한합니다.

```basic
splitview set "Split", "Divider", 100
print splitview get "Split", "Divider"
```
## 스택 뷰

`stackview x1, y1 to x2, y2, id$, count, parent$`는 서로 겹쳐진 `count`개의 뷰를
`id$1`, `id$2` 등의 이름으로 만듭니다. 한 번에 하나만 보입니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
stackview 10, 10 to 390, 290, "Stack", 3, "Main"
draw set "bgcolor", 255, 200, 200, "Stack1"
draw text 20, 40, "first", "Stack1"
```
![stackview](../manual-images/11.3.png)

`stackview set id$, n`은 `n`번 뷰를 보여 주고, `stackview get id$`는 보이는 뷰의
번호를 1부터 세어 반환합니다.

```basic
stackview set "Stack", 2
print stackview get "Stack"
```
## 탭 뷰

`tabview x1, y1 to x2, y2, id$, position$, parent$`는 탭이 있는 뷰를 만듭니다. 탭은
`"top"`, `"bottom"`, `"left"`, `"right"`에 있을 수 있습니다. `tabview add id$,
tabName$`으로 탭을 추가하며, 각 탭의 내용을 위한 `id$1`, `id$2`, ... 뷰도 만듭니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
tabview 10, 10 to 390, 290, "Tabs", "top", "Main"
tabview add "Tabs", "First"
tabview add "Tabs", "Second"
draw text 20, 40, "content", "Tabs1"
```
![tabview](../manual-images/11.4.png)

`tabview set id$, n`은 탭을 선택하고, `tabview get id$`는 현재 탭을 반환합니다.

```basic
tabview set "Tabs", 2
print tabview get "Tabs"
```
## 그리기

모든 그리기 명령은 마지막에 대상을 받습니다. 뷰, canvas 또는 비트맵입니다. 좌표는
대상 기준입니다.

### draw set

`draw set`은 색, 투명도, 채우기 스타일, 글꼴을 바꿉니다.

색은 `"bgcolor"`, `"lowcolor"`, `"highcolor"`이며, 각각 뒤에 0부터 255까지의 빨강, 초록,
파랑 값이 옵니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
draw set "bgcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw text 20, 80, "yellow on blue", "Main"
```
`draw set alpha, n`(0은 투명, 255는 불투명)은 이미지가 아니라 그리기 기본 요소에
영향을 줍니다. 투명 그리기는 올바르게 인쇄되지 않습니다.

`draw set stroke, pattern$, target$`은 윤곽선(`true`) 또는 채우기(`false`)와 패턴
`"HighSolidFill"`, `"LowSolidFill"`, `"CheckeredFill"` 또는 8개의 ASCII 문자로 된 사용자
8×8 패턴 중 하나를 고릅니다.

`draw set font$, target$`은 그리기 글꼴을 설정합니다.
`"Family, Style, Size, Option, Rotation, Shear"`(option은 `bold`, `italic`, `outlined`,
`underscore`, `strikeout`, `regular` 중 하나; rotation은 도 단위; shear는 45부터 135) 또는
시스템 글꼴 바로 가기입니다.

- `"system-plain"`, `"system-bold"`, `"system-fixed"`
- `"system-italic"`, `"system-underline"`, `"system-strikeout"`
- `"system-plain-double"`, `"system-bold-double"`, `"system-fixed-double"`
- `"system-italic-double"`, `"system-underline-double"`, `"system-strikeout-double"`

italic, underline, strikeout 바로 가기는 그 스타일의 일반 시스템 글꼴을 씁니다.
`-double` 바로 가기는 기본 글꼴 크기의 두 배를 씁니다. 같은 바로 가기는 텍스트 편집의
글꼴을 정하는 `textedit set`에서도 동작합니다.

```basic
draw set "bgcolor", 0, 0, 100, "Main"
draw set "lowcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw set "Zurich, Roman, 25", "Main"
draw text 20, 80, "RenkuBASIC", "Main"
```
### draw dot

`draw dot x, y, target$`는 픽셀 하나를 그립니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
for i = 0 to 280
    draw dot i, 100 + 50 * sin(i / 20), "Main"
next i
```
![draw dot](../manual-images/11.5.png)

### draw line

`draw line x1, y1 to x2, y2, target$`는 직선을 그립니다.

```
window open 100, 100 to 400, 300, "Main", "Main"
draw line 10, 10 to 280, 180, "Main"
```
![draw line](../manual-images/11.6.png)

### draw rect와 draw roundrect

`draw rect x1, y1 to x2, y2, target$`는 사각형을 그립니다.
`draw roundrect x1, y1 to x2, y2, rx, ry, target$`는 모서리를 둥글게 합니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw rect 10, 10 to 100, 60, "Main"
draw roundrect 120, 10 to 220, 60, 10, 10, "Main"
```
![draw rect](../manual-images/11.7.png)

### draw circle와 draw ellipse

`draw circle x, y, radius, target$`는 `(x, y)`를 중심으로 원을 그립니다.
`draw ellipse x, y, radiusX, radiusY, target$`는 타원을 그립니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw circle 80, 100, 50, "Main"
draw ellipse 200, 100, 60, 30, "Main"
```
![draw circle](../manual-images/11.8.png)

### draw arc

`draw arc x, y, rx, ry, startAngle, span, target$`는 타원의 일부를 그립니다. 각도는
도 단위이며 반시계 방향이고, 0은 오른쪽입니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw arc 140, 100, 80, 80, 270, 90, "Main"
```
![draw arc](../manual-images/11.9.png)

### draw curve

`draw curve x1, y1, x2, y2, x3, y3, x4, y4, target$`는 네 제어점을 지나는 베지어
곡선을 그립니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw curve 10, 150, 75, 60, 150, 20, 250, 140, "Main"
```
![draw curve](../manual-images/11.10.png)

### draw triangle과 draw polygon

`draw triangle x1, y1, x2, y2, x3, y3, target$`는 삼각형을 그립니다.
`draw polygon x1, y1, x2, y2, x3, y3, x4, y4, target$`는 최대 네 점의 다각형을
그립니다(사용하지 않는 점은 0, 0으로 줍니다).

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw triangle 40, 60, 80, 20, 120, 60, "Main"
draw polygon 150, 60, 190, 20, 230, 60, 190, 100, "Main"
```
![draw triangle](../manual-images/11.11.png)

### draw text

`draw text x, y, text$, target$`는 왼쪽 기준선이 `(x, y)`인 텍스트를 그립니다.
텍스트는 lowcolor로 안티앨리어싱되므로 선명한 텍스트를 원하면 lowcolor를 배경색으로
설정하십시오.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw set "bgcolor", 255, 200, 200, "Main"
draw set "lowcolor", 255, 200, 200, "Main"
draw set "highcolor", 0, 0, 0, "Main"
draw text 20, 50, "Drawn text", "Main"
```
![draw text](../manual-images/11.12.png)

### draw get과 draw get$

`draw get "Text-Width", text$, target$`는 현재 글꼴에서 문자열의 너비를 반환하고,
`draw get "Max-Text-Height", target$`는 기준선 아래 부분을 포함한 글꼴의 최대 높이를
반환합니다.

`draw get$ "FontFamily"`는 모든 글꼴 패밀리를 `|`로 구분하여 반환하고,
`draw get$ family$`는 패밀리에서 사용할 수 있는 스타일을 반환합니다.

```basic
w = draw get "Text-Width", "Hello", "Main"
h = draw get "Max-Text-Height", "Main"
print w, "x", h
```
### draw flush

`draw flush target$`는 뷰에 그려진 모든 것을 지웁니다. canvas나 비트맵에서는 동작하지
않으며 위젯에 영향을 주지 않습니다.

```basic
draw line 0, 0 to 100, 100, "Main"
draw flush "Main"
```
### draw image

`draw image x, y, file$, target$`는 이미지 파일을 불러와 원래 크기로 그립니다.
`to x2, y2`를 붙이면 그 사각형에 맞게 크기를 조정합니다. 좌표 -1은 가로세로 비율을
유지하며, 두 좌표 모두 -1이면 크기를 조정하지 않습니다.

함수는 성공하면 0, 파일이 없으면 1, 시스템에 그 형식의 변환기가 없으면 2, 변환이
실패하면 3, 비트맵을 분리할 수 없으면 4를 반환합니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
err = draw image 10, 10 to 290,190, "engl_003.jpg", "Main"
if (err) print "could not load the picture: ", err
```
![draw image](../manual-images/11.13.png)

### draw bitmap

`draw bitmap x, y, bitmap$, mode$, target$`는 비트맵을 그립니다. `mode$`는 투명도를
무시하는 `"Copy"` 또는 투명도를 따르는 `"Alpha"`입니다. `to x2, y2`가 있는 형식은
비트맵 크기를 조정하며, -1 규칙은 `draw image`와 같습니다.

```basic
draw bitmap 10, 10, "Picture", "Alpha", "Main"
```
비트맵 자체는 [15장](15-Media_handling.html#bitmaps)에서 만들고 채웁니다.

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
