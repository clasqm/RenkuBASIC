# 13\. 목록 위젯

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------

네 위젯은 많은 항목을 보여 줍니다. 목록 상자(일반 텍스트), 드롭 상자(선택 필드), 열
상자(선택적인 아이콘이 있는 표), 트리 상자(중첩 항목)입니다.

## 목록 상자

### listbox

`listbox x1, y1 to x2, y2, id$, scrollbarType, view$`는 목록을 만듭니다. 스크롤바
유형 0은 없음, 1은 세로, 2는 가로, 3은 둘 다입니다. 위치는 1부터 셉니다.

목록은 항목이 선택되면 `id$:_Select:n`을, 두 번 클릭하거나 Return으로 확인하면
`id$:_Invoke:n`을 보냅니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
listbox 10, 10 to 290, 200, "List", 1, "Main"
listbox add "List", "Apple"
listbox add "List", "Banana"
if (instr(message$, "_Select")) print listbox get$ "List", listbox get "List"
```
![listbox](../manual-images/13.0.png)

**listbox add**

`listbox add id$, item$`는 항목을 덧붙이고, `listbox add id$, position, item$`은
해당 위치에 삽입합니다.

```basic
listbox add "List", "Cherry"
listbox add "List", 1, "Apricot"
```
### listbox get과 listbox get$

`listbox get id$`는 선택한 항목의 번호를 반환하거나 0을 반환합니다.
`listbox get$ id$, position`은 항목의 텍스트를 반환합니다.

```basic
listbox select "List", 2
print listbox get$ "List", 2
```
### listbox count, remove, clear, sort

`listbox count id$`는 항목 수를 반환합니다. `listbox remove id$, position`은 하나를
삭제하고, `listbox clear id$`는 모두 삭제하며, `listbox sort id$`는 가나다순으로
정렬합니다(`"10"`이 `"2"`보다 먼저 옴). 정렬은 선택을 제거합니다.

```basic
listbox sort "List"
print listbox count "List"
```
### listbox select

`listbox select id$, position`은 항목을 선택하며, 0은 선택을 해제합니다. 이는 선택
메시지도 보냅니다.

```basic
listbox select "List", 1
```
## 드롭 상자

### dropbox

`dropbox x1, y1 to x2, y2, id$, label$, view$`는 메뉴 필드를 만듭니다. 레이블과 선택
목록을 여는 버튼입니다. 항목을 고르면 그 항목의 텍스트를 메시지로 보냅니다.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
dropbox 10, 10 to 190, 30, "Category", "Category:", "Main"
dropbox add "Category", "Audio"
dropbox add "Category", "Video"
if (instr(message$, "Category")) print dropbox get$ "Category", dropbox get "Category"
```
![dropbox](../manual-images/13.1.png)

**dropbox add, remove, clear, count**

`dropbox add id$, item$`는 항목을 덧붙이고, `item$`이 `"--"`이면 구분선을
추가합니다. `dropbox remove id$, position`은 항목을 삭제하고, `dropbox clear id$`는
모두 삭제하며, `dropbox count id$`는 항목 수를 반환합니다. 위치는 **0**부터 셉니다.

```basic
dropbox add "Category", "--"
dropbox add "Category", "Graphics"
print dropbox count "Category"
```
### dropbox get과 get$

`dropbox get id$`는 선택한 항목의 위치를 반환하고, `dropbox get$ id$, position`은
그 텍스트를 반환합니다. 선택한 항목은 메시지에서 번호가 아니라 텍스트로 보고됩니다.

```basic
print dropbox get$ "Category", 0
```
### dropbox select

`dropbox select id$, position`은 항목을 선택합니다. 위치는 0부터 셉니다.

```basic
dropbox select "Category", 1
```
선택한 항목을 제거하면 이웃 항목이 선택되며, 그 변화에 대한 메시지는 보내지
않습니다.

## 열 상자

columnbox는 표입니다. 행과 번호가 있는 열이 있고, 셀에 텍스트, 이미지, 아이콘이
들어갑니다. 프로그램은 행과 열을 정렬할 수 없습니다. `"no-sorting"`을 주지 않으면
사용자가 열 제목을 클릭하여 정렬할 수 있습니다.

### columnbox

`columnbox x1, y1 to x2, y2, id$, hasHScrollbar, options$, view$`는 표를 만듭니다.
columnbox에는 항상 세로 스크롤바가 있습니다. 쉼표로 조합할 수 있는 옵션은
`"movable"`, `"resizable"`, `"popup"`, `"removable"`, `"no-sorting"`,
`"no-border"`입니다. 열을 제거할 수 있게 하면 다시 가져올 수 있도록 `"popup"`을
허용하십시오.

메시지는 `id$:_Select:row`와 `id$:_Invoke:row`입니다.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
columnbox 10, 10 to 290, 290, "Table", true, "movable, resizable", "Main"
columnbox column "Table", "Name", 1, 140, 60, 120, "align-left"
columnbox column "Table", "Age", 2, 100, 40, 80, "align-right"
columnbox add "Table", 1, 1, 16, "Ada"
columnbox add "Table", 2, 1, 16, "36"
```
![columnbox](../manual-images/13.2.png)

**columnbox column**

`columnbox column id$, name$, number, maxWidth, minWidth, width, alignment$`는 열을
추가합니다. 정렬은 `"align-left"`, `"align-center"`, `"align-right"`입니다. 항목을
추가하기 전에 열이 있어야 합니다.

```basic
columnbox column "Table", "City", 3, 160, 60, 140, "align-left"
```
### columnbox add

`columnbox add id$, column, row, height, item$`은 항목을 셀에 놓으며, 필요하면 행을
만듭니다. `height`는 행 높이(픽셀)입니다(텍스트는 14 또는 16, 작은 아이콘은 18).
기존 항목은 덮어씁니다.

항목은 아이콘일 수도 있습니다.

- `"__Icon__=file$"`는 이미지 파일을 표시합니다.
- `"__Path__=file$"`는 파일의 큰 Tracker 아이콘을 표시합니다.
- `"__Mime__=signature$"`는 MIME 유형의 작은 아이콘을 표시합니다.

이 식별자는 대소문자를 구분합니다.

```basic
columnbox add "Table", 1, 2, 16, "Grace"
columnbox add "Table", 1, 3, 18, "__Mime__=application/x-person"
```
### columnbox get과 get$

`columnbox get id$`는 선택한 행의 번호를 반환하거나 0을 반환합니다.
`columnbox get$ id$, column, row`는 셀의 텍스트를 반환합니다(아이콘이면 식별자와
파일).

```basic
row = columnbox get "Table"
print columnbox get$ "Table", 1, row
```
### columnbox count와 count column

`columnbox count id$`는 행 수를 반환하고, `columnbox count column id$`는 열 수를
반환합니다.

```basic
print columnbox count "Table", columnbox count column "Table"
```
### columnbox remove와 remove column

`columnbox remove id$, row`는 행을 삭제하고,
`columnbox remove column id$, number`는 열을 삭제합니다.

```basic
columnbox remove "Table", 2
```
### columnbox clear와 select

`columnbox clear id$`는 모든 행을 제거합니다. `columnbox select id$, row`는 행을
선택하며, 0은 선택을 해제합니다.

```basic
columnbox select "Table", 1
```
### columnbox color

`columnbox color id$, part$, r, g, b`는 한 부분을 색칠합니다. `"text"`,
`"selection"`, `"selection-text"`, `"non-focus-selection"`, `"row-divider"`,
`"background"`입니다.

```basic
columnbox color "Table", "selection", 200, 200, 255
```
## 트리 상자

### treebox

`treebox x1, y1 to x2, y2, id$, scrollbarType, view$`는 중첩 항목을 보여 줄 수 있는
목록을 만듭니다.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
treebox 10, 10 to 290, 290, "Tree", 1, "Main"
treebox add "Tree", "Fruit"
treebox add "Tree", "Fruit", "Apple", true
```
![treebox](../manual-images/13.3.png)

**treebox add**

`treebox add id$, item$`는 최상위 항목을 추가합니다.
`treebox add id$, head$, item$, expanded`는 `head$` 아래에 항목을 추가하며, 펼치거나
접습니다.

```basic
treebox add "Tree", "Fruit", "Banana", false
```
### treebox remove

`treebox remove id$, position`은 최상위 항목을 제거하고,
`treebox remove id$, head$, item$`은 중첩 항목을 제거합니다.

```basic
treebox remove "Tree", "Fruit", "Banana"
```
### treebox get$, count, select, sort

`treebox get$ id$, position`은 항목을 반환하고, `treebox count id$`는 항목 수를
반환하며, `treebox select id$, position`은 하나를 선택하고, `treebox sort id$`는
가나다순으로 정렬합니다.

```basic
treebox sort "Tree"
print treebox get$ "Tree", 1
```
### treebox expand와 collapse

`treebox expand id$, head$`는 가지를 열고, `treebox collapse id$, head$`는 닫습니다.

```basic
treebox collapse "Tree", "Fruit"
treebox expand "Tree", "Fruit"
```
### treebox clear

`treebox clear id$`는 트리 전체를 제거합니다.

```basic
treebox clear "Tree"
```
---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
