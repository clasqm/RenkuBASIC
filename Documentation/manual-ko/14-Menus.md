# 14\. 메뉴

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------

창에는 메뉴 막대가 있을 수 있습니다. 메뉴는 항목 하나씩 만들어집니다. 첫 `menu` 호출이
막대를 만들고, 다음 호출은 같은 메뉴나 새 메뉴에 항목을 추가하며, 각 항목은 선택될 때
메시지를 보냅니다.

## menu

`menu head$, item$, shortcut$, view$`는 `view$`의 `head$` 메뉴에 `item$`을
추가합니다. `"--"` 항목은 구분선입니다. 단축키는 글자이며, 앞에 `S`(Shift),
`C`(Control), `O`(Option)가 올 수 있습니다. 명령 키(보통 Alt)는 항상 포함됩니다.
`"Q"`는 Alt-Q, `"SQ"`는 Shift-Alt-Q입니다. `"SO"`, `"SC"`, `"SCO"` 조합은 지원되지
않습니다.

선택된 항목은 `view$:head$:item$`을 보냅니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
menu "File", "About...", "", "Main"
menu "File", "--", "", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = "Main:File:Quit|") print "quit chosen"
```
![menu](../manual-images/14.0.png)

여기서 바퀴를 다시 발명할 필요는 정말로 없습니다. 일반적인 메뉴 제목(`File`, `Edit`,
`View`, `Help`)과 보통 단축키를 사용하십시오. Alt-N 새로 만들기, Alt-O 열기, Alt-S
저장, Alt-W 닫기, Alt-Q 종료, Alt-Z 실행 취소, Alt-X 잘라내기, Alt-C 복사, Alt-V
붙여넣기, Alt-A 모두 선택, Alt-F 찾기, Alt-G 다시 찾기, Alt-H 도움말, Alt-P 인쇄입니다.
대화 상자를 여는 항목은 세 개의 점으로 끝나고, 즉시 동작하는 항목은 그렇지 않습니다.
프로그램의 나머지 부분은 원하는 만큼 혁신적이고 전위적이어도 되지만, 사용자에게는
일반적인 메뉴 체계를 주십시오.

## menu set

`menu set head$, radio, view$`는 메뉴 전체를 라디오 모드로 만들어 한 항목만 표시된
상태로 남습니다. `menu set head$, item$, option$, view$`는 항목 하나를 바꿉니다.
`"Disable"`, `"Enable"`, `"Mark"`, `"Plain"`입니다.

```basic
menu "Tools", "Grid", "", "Main"
menu "Tools", "Rulers", "", "Main"
menu set "Tools", "Grid", "mark", "Main"
menu set "Tools", "Rulers", "disable", "Main"
```
라디오 모드에서는 첫 항목을 직접 표시해야 하며, 그 뒤에는 사용자의 선택이 표시를
바꿉니다.

```basic
menu set "Tools", true, "Main"
```
## submenu

`submenu head$, item$, subitem$, shortcut$, view$`는 `head$` 메뉴의 `item$` 아래에
`subitem$`을 추가하며, 없는 단계를 만듭니다. `"--"`는 구분선입니다. 선택된 하위 항목은
`view$:head$:item$:subitem$`을 보냅니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
submenu "File", "Alerts", "Info...", "", "Main"
submenu "File", "Alerts", "Warning...", "", "Main"
if (message$ = "Main:File:Alerts:Info...|") print "info chosen"
```
![submenu](../manual-images/14.1.png)

**submenu set**

`submenu set head$, item$, radio, view$`는 하위 메뉴를 라디오 그룹으로 만듭니다.
`submenu set head$, item$, subitem$, option$, view$`는 한 항목을 비활성화, 활성화,
표시 또는 표시 해제합니다.

```basic
submenu set "File", "Alerts", true, "Main"
submenu set "File", "Alerts", "Warning...", "disable", "Main"
```
## subsubmenu

`subsubmenu head$, item$, subitem$, subsubitem$, shortcut$, view$`는 세 번째 단계를
추가합니다. 선택된 항목은 `view$:head$:item$:subitem$:subsubitem$`을 보냅니다.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
subsubmenu "File", "Alerts", "Types", "Info...", "", "Main"
if (message$ = "Main:File:Alerts:Types:Info...|") print "info chosen"
```
![subsubmenu](../manual-images/14.2.png)

subsubmenu는 이 가족의 비교적 최근 구성원입니다. 아껴 쓰는 것이 좋습니다.

**subsubmenu set**

`subsubmenu set head$, item$, subitem$, radio, view$`는 세 번째 단계를 라디오 모드로
만듭니다. 인수가 여섯 개인 형식은 한 항목을 바꿉니다.

```basic
subsubmenu set "File", "Alerts", "Types", true, "Main"
subsubmenu set "File", "Alerts", "Types", "Info...", "mark", "Main"
```
## 단축키와 지역화

메뉴에 표시되는 단축키는 발견 가능한 종류입니다. 사용자가 보고 기억할 필요가 없습니다.
`shortcut`([10장](10-Windows.html#shortcut) 참조)은 메뉴 항목이 없는 키 조합을 위한
것입니다.

`localize`가 활성이면([8장](08-System_interactions.html#localization) 참조), 메뉴
메시지는 번역되어 도착합니다. 모든 언어에서 프로그램이 동작하도록 `translate$()`와
비교하십시오.

```basic
localize
window open 100, 100 to 300, 200, "Main", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = translate$("Main:File:Quit") + "|") print "quit"
```
발견할 수 없는 단축키는 사용자 인터페이스의 악몽이 될 수 있습니다. 꼭 사용해야 하면
좋은 설명서를 쓰는 데 더 주의하십시오.

**popupmenu**

`popupmenu x, y, items$, view$`는 위치에 메뉴를 열고 선택을 기다립니다. 항목은 `|`로
구분하며, `\--`는 구분선입니다. 함수는 선택한 항목을 반환하거나, 사용자가 다른 곳을
클릭하면 `""`를 반환합니다. 팝업 메뉴에는 하위 메뉴, 라디오 모드, 표시가 없습니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
button 10, 10 to 100, 30, "Popup", "Popup", "Main"
do
    if (instr(message$, "Popup")) chosen$ = popupmenu 10, 31, "About...|--|Quit", "Main"
    print chosen$
loop
```
팝업 메뉴가 있다는 힌트를 사용자에게 주십시오. 예를 들어 그것을 여는 버튼에 작은
화살표를 두거나, 이 예제처럼 실제 버튼을 두면 됩니다.

![popup](../manual-images/14.3.png)

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
