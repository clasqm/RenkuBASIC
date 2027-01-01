# 10\. 창

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------

그래픽 인터페이스가 있는 RenkuBASIC 프로그램은 창을 하나 이상 열고, 그 안에 위젯과
그림을 넣은 다음, 루프에서 메시지를 읽습니다.

## window open

`window open x1, y1 to x2, y2, id$, title$`는 화면 좌표 `(x1, y1)`에 창을 열고 오른쪽
아래 모서리를 `(x2, y2)`에 둡니다. `id$`는 이후 모든 명령에서 창을 부르는 이름입니다.
창은 뷰이기도 하므로 그리거나 위젯을 채울 수 있습니다. `title$`는 탭의 텍스트이며 빈
값일 수 있습니다.

```basic
window open 100, 100 to 400, 300, "Main", "My first window"
sleep 10
window close "Main"
```
![첫 번째 창](../manual-images/10.0.png)

프로그램이 창을 그릴 기회를 줄 때까지 아무것도 표시되지 않습니다. `message$`를
호출하면 그렇게 됩니다(아래 참조). `sleep` 명령도 동작합니다.

창이 시작할 때 그릴 것이 많으면 음수 좌표로 화면 밖에서 열고 내용을 채운 다음,
`window set ..., "MoveTo", x, y`로 제자리로 옮길 수 있습니다.

## window close

`window close id$`는 창을 닫고 그 안의 모든 것(위젯, 뷰, 그림)을 삭제합니다. 이후 그
id는 무효이며 사용하면 오류가 나므로, 자체 목록에서도 제거하십시오.

```basic
window open 300, 300 to 500, 420, "Small", "Small"
window close "Small"
```
## window count

`window count`는 응용 프로그램의 열린 창 수를 반환합니다.

```basic
window open 100, 100 to 200, 200, "One", "One"
window open 300, 100 to 400, 200, "Two", "Two"
print window count
```
`2`를 인쇄합니다.

## window get

`window get id$, option$`은 창의 속성 하나를 반환합니다. 옵션은 다음과 같습니다.


|옵션                             |반환값                                  |
|---|---|
|`"Position-X"`, `"Position-Y"`   |화면을 기준으로 한 왼쪽 위 모서리       |
|`"Width"`, `"Height"`            |현재 크기                               |
|`"Minimum-Width"`, `"Minimum-Height"`|허용된 최소 크기                      |
|`"Maximum-Width"`, `"Maximum-Height"`|허용된 최대 크기                      |
|`"Exists"`                       |창이 있으면 1, 없으면 0                 |
|`"Minimized-To-Deskbar"`         |창이 최소화되었으면 1                   |

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print window get "Main", "Width"
print window get "Main", "Exists"
```
## window set

`window set id$, option$`는 선택적인 숫자나 값을 함께 사용하여 창의 모양과 동작을
바꿉니다.

인수 없는 옵션:


|옵션                               |효과                                         |
|---|---|
|`"Activate"`, `"Deactivate"`       |창을 앞으로 가져오거나 뒤로 보냅니다         |
|`"Minimize"`                       |최소화하거나 최소화된 창을 복원합니다        |
|`"Maximize"`                       |창을 확대합니다                              |
|`"Enable-Updates"`, `"Disable-Updates"`|그리기 갱신을 켜거나 끕니다             |

`x, y`가 있는 옵션: `"ResizeTo"`, `"MoveTo"`, `"MinimumTo"`, `"MaximumTo"`.

```basic
window set "Main", "MinimumTo", 200, 150
window set "Main", "MoveTo", 50, 50
```
문자열 값이 있는 옵션:

- `"Look"`: `"Document"`, `"Titled"`(기본값), `"Floating"`, `"Modal"`, `"Bordered"`,
  `"No-Border"`;
- `"Feel"`: `"Normal"`(기본값), `"Modal-App"`, `"Modal-All"`, `"Floating-App"`,
  `"Floating-All"`;
- `"Flags"`: `"Not-Closable"`, `"Not-Zoomable"`, `"Not-Minimizable"`,
  `"Not-H-Resizable"`, `"Not-V-Resizable"`, `"Not-Resizable"`,
  `"Accept-First-Click"`, `"Reset"`의 임의 조합;
- `"Workspace"`: `"Current"`(기본값) 또는 `"All"`;
- `"Title"`: 새 제목.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
window set "Main", "Look", "Document"
window set "Main", "Flags", "Not-Resizable"
window set "Main", "Title", "Renamed"
```
`"Modal-All"` 창은 전체 시스템을 막습니다. 프로그램에 정말로 그것이 필요하지 않으면
피하십시오.

## pcworkspaces

`pcworkspaces`는 시스템에 설정된 작업 공간 수를 반환합니다.

```basic
print "You have ", pcworkspaces, " workspaces"
```
## 메시지

### message$

`message$`는 마지막 호출 이후 도착한 메시지를 `|`로 구분된 하나의 문자열로
반환합니다. 절대 블록하지 않으며, 아무 일도 없었으면 `""`를 반환합니다. 호출로 큐가
비워지므로 메시지는 한 번만 보입니다. 즉시 저장하거나 나누십시오.

처리해야 하는 메시지:


|메시지                           |의미                                             |
|---|---|
|`_QuitRequested`                 |응용 프로그램에 종료 요청이 왔습니다             |
|`id$:_QuitRequested`             |창의 닫기 버튼이 눌렸습니다                       |
|`id$:_Activated`, `id$:_Deactivated`|창이 포커스를 얻거나 잃었습니다               |
|위젯 id와 값                     |위젯이 사용되었습니다 (12장과 13장 참조)          |
|`_Scripting:...`                 |다른 프로그램의 메시지 (`message send` 참조)      |

권장하는 루프는 전체 문자열을 토큰으로 나누어 각 부분을 처리하는 것입니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim m$(8)
while (not quitting)
    for i = 1 to token(message$, m$(), "|")
        if (m$(i) = "Main:_QuitRequested" or m$(i) = "_QuitRequested") quitting = true
    next i
wend
window close "Main"
```
`message$`는 창과 위젯에 그릴 시간도 주므로, 메시지에 관심이 없는 그리기 프로그램도
정기적으로 호출해야 합니다.

### message send

`message send signature$, text$`는 다른 RenkuBASIC 프로그램에 메시지를 보내며, 받는
프로그램은 이를 `_Scripting:text$`로 받습니다. 성공하면 0, 프로그램을 찾지 못하면 1,
큐가 가득 차면 2, 시간 초과면 3, 기타 오류이면 4를 반환합니다.

```basic
r = message send "application/x-vnd.myapp", "hello"
print "result: ", r
```
프로그램의 서명은 `application/x-vnd.renkubasic-app`이며, 파일 상단(처음 1킬로바이트)
근처의 주석이 서명을 지정하면 그 서명을 사용합니다. 주석은 줄의 첫 문자로 `#`로
시작하거나 `//`로 시작해야 하며, `mimetype`이라는 단어는 대소문자를 가리지 않습니다.

```basic
#mimetype "application/x-vnd.Pong.yab"
// mimetype "application/x-vnd.myapp"
```
두 응용 프로그램은 서명을 공유할 수 없으므로 기본 서명으로는 한 번에 한 프로그램만
실행할 수 있습니다. 다른 프로그램과 나란히 실행되어야 하는 즉시 각 프로그램에 고유한
서명을 주십시오. 고전적인 Ping과 Pong 데모 프로그램 쌍은 `Pong.yab`에
`application/x-vnd.Pong.yab` 서명을 주고 `Ping.yab`에서 그것으로 메시지를 보내는
방식으로 이를 합니다.

```basic
#mimetype "application/x-vnd.Pong.yab"
window open 400, 100 to 600, 300, "Pong", "Pong"
while (not quitting)
    m$ = message$
    if (instr(m$, "_Scripting")) print "got ", m$
    if (instr(m$, "Quit")) quitting = true
wend
window close "Pong"
```
## 마우스

### ismousein()

`ismousein(view$)`은 마우스 포인터가 지정한 뷰 위에 있는 동안 1을 반환합니다. 창이
활성이 아니어도 그렇습니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print ismousein("Main")
```
### mouse message$()

`mouse message$(view$)`는 뷰 기준 좌표와 각 버튼의 1 또는 0을
`"x:y:left:middle:right"`로 반환합니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim p$(5)
token(mouse message$("Main"), p$(), ":")
print "mouse at ", p$(1), ",", p$(2)
```
### mouse message$

뷰 없이 사용하는 `mouse message$`는 포인터가 위에 있는 뷰의 이름을 앞에 붙인 같은
정보를 반환합니다. `"view:x:y:left:middle:right"`입니다.

```basic
print mouse message$
```
### mouse set

`mouse set option$`은 포인터를 바꿉니다. `"Hide"`는 숨기고, `"Show"`는 다시 보여
주며, `"Obscure"`는 움직일 때까지 숨깁니다. `"CROSSHAIR"`, `"CROSSHAIR2"`, `"FACE"`,
`"CLOCK1"`부터 `"CLOCK6"`까지, `"WAIT"` 옵션은 모양을 바꿉니다.

```basic
mouse set "Hide"
sleep 2
mouse set "Show"
```
## 키보드

### keyboard message$()

`keyboard message$(view$)`는 뷰에 포커스가 있는 동안 누른 키를 반환하거나 `""`를
반환합니다. 일반 키는 자기 자신을, 기능 키는 `f1`부터 `f24`까지, 특수 키는 `enter`,
`backspace`, `del`, `esc`, `pageup`, `pagedown`, `tab`을 반환합니다. 텍스트 위젯을
방해하지 않도록 먼저 뷰에 포커스를 주십시오.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
option set "Main", "Focus", true
print keyboard message$("Main")
```
### shortcut

`shortcut view$, keys$, message$`는 뷰에 포커스가 있는 동안 키 조합을 누르면
메시지를 보냅니다. 마지막 글자가 키이며, 앞의 `S`, `C`, `O`는 Shift, Control, Option을
추가합니다. 명령 키(Alt, 사용자가 바꿨으면 Control)는 항상 포함됩니다. `"B"`는 Alt-B,
`"SQ"`는 Shift-Alt-Q입니다.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
shortcut "Main", "B", "About"
option set "Main", "Focus", true
if (instr(message$, "About")) alert "About this program", "Ok", "info"
```
Alt-X, Alt-C, Alt-V, Alt-A는 시스템 자체의 잘라내기, 복사, 붙여넣기, 모두 선택
단축키이고, Alt-W와 Alt-Q는 창을 닫고 프로그램을 종료합니다. 이 조합에 다른 의미를
주지 마십시오. `shortcut`은 시스템이 이미 사용하지 않는 키를 위한 것입니다. 표준
작업에는 사용자가 볼 수 있으므로 일반적인 단축키가 있는 메뉴 항목을 사용하십시오
([14장](14-Menus.html#shortcuts-and-localization) 참조).

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
