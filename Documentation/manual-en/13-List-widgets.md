# 13\. List widgets

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------

Four widgets show many entries: the listbox (plain text), the dropbox (a choice
field), the columnbox (a table with optional icons) and the treebox (nested
entries).

## List boxes

### listbox

`listbox x1, y1 to x2, y2, id$, scrollbarType, view$` creates a list. Scrollbar
type 0 is none, 1 vertical, 2 horizontal, 3 both. Positions count from 1.

The list sends `id$:_Select:n` when an entry is selected and `id$:_Invoke:n`
when it is double-clicked or confirmed with Return.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
listbox 10, 10 to 290, 200, "List", 1, "Main"
listbox add "List", "Apple"
listbox add "List", "Banana"
if (instr(message$, "_Select")) print listbox get$ "List", listbox get "List"
```
### ![listbox](../manual-images/13.0.png)

**listbox add**

`listbox add id$, item$` appends an item; `listbox add id$, position, item$`
inserts it at a position.

```basic
listbox add "List", "Cherry"
listbox add "List", 1, "Apricot"
```
### listbox get and listbox get$

`listbox get id$` returns the number of the selected item, or 0. `listbox get$
id$, position` returns the text of an item.

```basic
listbox select "List", 2
print listbox get$ "List", 2
```
### listbox count, remove, clear and sort

`listbox count id$` returns the number of items. `listbox remove id$, position`
deletes one, `listbox clear id$` deletes all, and `listbox sort id$` sorts
alphabetically (so `"10"` comes before `"2"`). Sorting removes the selection.

```basic
listbox sort "List"
print listbox count "List"
```
### listbox select

`listbox select id$, position` selects an item; 0 removes the selection. This
also sends the selection message.

```basic
listbox select "List", 1
```
## Drop boxes

### dropbox

`dropbox x1, y1 to x2, y2, id$, label$, view$` creates a menu field: a label and
a button that opens a list of choices. Choosing an entry sends the entry's text
as a message.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
dropbox 10, 10 to 190, 30, "Category", "Category:", "Main"
dropbox add "Category", "Audio"
dropbox add "Category", "Video"
if (instr(message$, "Category")) print dropbox get$ "Category", dropbox get "Category"
```
### ![dropbox](../manual-images/13.1.png)

**dropbox add, remove, clear and count**

`dropbox add id$, item$` appends an entry; `item$` of `"--"` adds a separator. ```
dropbox remove id``$, position``` deletes an entry, ````dropbox clear id$```
deletes all and ````dropbox count id$` returns their number. Positions count from **
0**.

```basic
dropbox add "Category", "--"
dropbox add "Category", "Graphics"
print dropbox count "Category"
```
### dropbox get and get$

`dropbox get id$` returns the position of the selected entry, `dropbox get$ id$,
position` its text. A selected entry is reported in messages by its text, not
its number.

```basic
print dropbox get$ "Category", 0
```
### dropbox select

`dropbox select id$, position` selects an entry. Positions count from 0.

```basic
dropbox select "Category", 1
```
Note that removing the selected entry selects its neighbour, and no message is
sent about that change.

## Column boxes

A columnbox is a table: rows and numbered columns, with text, images or icons
in the cells. Rows and columns cannot be sorted by the program; the user may
sort by clicking a column title unless `"no-sorting"` was given.

### columnbox

`columnbox x1, y1 to x2, y2, id$, hasHScrollbar, options$, view$` creates the
table. A columnbox always has a vertical scrollbar. The options, which may be
combined with commas, are `"movable"`, `"resizable"`, `"popup"`, `"removable"`, `
"no-sorting"` and `"no-border"`. If columns may be removed, allow `"popup"` so
that they can be brought back.

Messages are `id$:_Select:row` and `id$:_Invoke:row`.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
columnbox 10, 10 to 290, 290, "Table", true, "movable, resizable", "Main"
columnbox column "Table", "Name", 1, 140, 60, 120, "align-left"
columnbox column "Table", "Age", 2, 100, 40, 80, "align-right"
columnbox add "Table", 1, 1, 16, "Ada"
columnbox add "Table", 2, 1, 16, "36"
```
### ![columnbox](../manual-images/13.2.png)

**columnbox column**

```columnbox column id``$, name$``, number, maxWidth, minWidth, width, alignment$```
adds a column. The alignment is `"align-left"`, `"align-center"` or `
"align-right"`. Columns must exist before items are added.

```basic
columnbox column "Table", "City", 3, 160, 60, 140, "align-left"
```
### columnbox add

`columnbox add id$, column, row, height, item$` places an item in a cell,
creating the row if needed; `height` is the row height in pixels (14 or 16 for
text, 18 for small icons). An existing item is overwritten.

An item may also be an icon:

- `"__Icon__=file$"` shows an image file;
- `"__Path__=file$"` shows the large Tracker icon of a file;
- `"__Mime__=signature$"` shows the small icon of a MIME type.

These identifiers are case sensitive.

```basic
columnbox add "Table", 1, 2, 16, "Grace"
columnbox add "Table", 1, 3, 18, "__Mime__=application/x-person"
```
### columnbox get and get$

`columnbox get id$` returns the number of the selected row or 0. `columnbox get$
id$, column, row` returns a cell's text (the identifier and file for icons).

```basic
row = columnbox get "Table"
print columnbox get$ "Table", 1, row
```
### columnbox count and count column

`columnbox count id$` returns the number of rows; `columnbox count column id$`
the number of columns.

```basic
print columnbox count "Table", columnbox count column "Table"
```
### columnbox remove and remove column

`columnbox remove id$, row` deletes a row; `columnbox remove column id$, number`
deletes a column.

```basic
columnbox remove "Table", 2
```
### columnbox clear and select

`columnbox clear id$` removes all rows. `columnbox select id$, row` selects a
row; 0 removes the selection.

```basic
columnbox select "Table", 1
```
### columnbox color

`columnbox color id$, part$, r, g, b` colours one part: `"text"`, `"selection"`, `
"selection-text"`, `"non-focus-selection"`, `"row-divider"` or `"background"`.

```basic
columnbox color "Table", "selection", 200, 200, 255
```
## Tree boxes

### treebox

`treebox x1, y1 to x2, y2, id$, scrollbarType, view$` creates a list that can
show nested items.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
treebox 10, 10 to 290, 290, "Tree", 1, "Main"
treebox add "Tree", "Fruit"
treebox add "Tree", "Fruit", "Apple", true
```
### ![treebox](../manual-images/13.3.png)

**treebox add**

`treebox add id$, item$` adds a top-level item; ```treebox add id``$, head$``,
item``$, expanded``` adds an item below `head$```, expanded or collapsed.

```basic
treebox add "Tree", "Fruit", "Banana", false
```
### treebox remove

`treebox remove id$, position` removes a top-level entry; \`treebox remove id$,
head``$, item$``` removes a nested one.

```basic
treebox remove "Tree", "Fruit", "Banana"
```
### treebox get$, count, select and sort

`treebox get$ id$, position` returns an entry; `treebox count id$` the number of
entries; `treebox select id$, position` selects one; `treebox sort id$` sorts
alphabetically.

```basic
treebox sort "Tree"
print treebox get$ "Tree", 1
```
### treebox expand and collapse

`treebox expand id$, head$` opens a branch, `treebox collapse id$, head$` closes
it.

```basic
treebox collapse "Tree", "Fruit"
treebox expand "Tree", "Fruit"
```
### treebox clear

`treebox clear id$` removes the whole tree.

```basic
treebox clear "Tree"
```
---------------------------------------------------------------
[Return to Index](./index.html)


