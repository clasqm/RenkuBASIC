# 메뉴 관련 서브루틴

**프로그램용 화면 메뉴를 만드는 루틴입니다.**

이 서브루틴은 다양한 외부 유틸리티가 필요합니다. 설치 안내는 각 섹션에 있습니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_menu`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------

## LotusMenu$()

Lotus 1-2-3 스타일 메뉴를 만듭니다.

우리 중 젊은이들을 위해 설명하면, Lotus 1-2-3은 화면 아래에 한 줄 가로 메뉴를 사용한
DOS 시대 스프레드시트였습니다. 이 서브루틴은 그 기능을 흉내 내지만, 화면 위에 놓을 수도
있습니다. 아니면 정말 어디에든 놓을 수 있습니다.

이 서브루틴은 메뉴를 만드는 프로그램인 함께 제공되는 유틸리티 `stdlib_smenu`가
필요합니다. 소스 코드와 라이선스 조건은 [여기](https://github.com/p-gen/smenu)에
있습니다.

**사용법**: `a$ = LotusMenu$(Itemlist$)`

- `Itemlist$`: 공백으로 구분된 한 단어 메뉴 옵션 목록

왼쪽과 오른쪽 화살표 키로 메뉴를 이동하고, ENTER를 눌러 선택하십시오. 마우스 인식은
비활성화되어 있습니다(한 번 클릭은 동작했지만 두 번 클릭은 동작하지 않았습니다).

또는 /를 누른 다음 올바른 항목만 강조될 때까지 항목 이름을 입력하고 Enter를 누르십시오.

옵션이 사용 가능한 가로 공간을 넘으면 메뉴가 스크롤됩니다.

LotusMenu는 항상 반전 비디오로 동작하므로 색을 걱정할 필요가 없습니다.

![](imgs/menu_lotusmenu2.png)

**예제**:

```
#!  renkubasic
import stdlib_menu: import stdlib_cursor: clear screen
while(instr(a$,"Exit") = 0)
	CursorHome()
	a$ = LotusMenu$("This is just a demo. Select Exit")
wend
a$ = ""
while(instr(a$,"Exit") = 0)
	CursorBottom()
	a$ = LotusMenu$("This is the second demo. Select Exit")
wend: exit
```

![](imgs/menu_lotusmenu.png)

## Pmenu()

간단한 드롭다운 메뉴를 만듭니다.

이 서브루틴은 간단한 드롭다운 메뉴를 만드는 파이썬 프로그램인 함께 제공되는 유틸리티
`stdlib_pmenu`가 필요합니다. 소스 코드와 라이선스 조건은
[여기](https://github.com/sgtpep/pmenu)에서 얻을 수 있습니다. 이 유틸리티를 사용하면 앱의
의존성에 `python3`가 추가됩니다.

`Pmenu`는 메뉴를 표시하면서 화면을 지우므로 화면을 다시 만들 준비를 하십시오.

메뉴가 만들어지면 사용자는 화살표 키로 이동하거나 하나만 남을 때까지 옵션을 입력할 수
있습니다. ENTER는 선택하고, ESC는 종료하며 빈 문자열을 만듭니다.

**사용법**: `a$ = Pmenu$ (Title$, Item$)`

- `Title$:` 메뉴 위에 인쇄될 내용입니다. 여러 단어일 수 있습니다.
- `Item$:` 공백으로 구분된 한 단어 메뉴 항목 목록입니다.

**예제**:

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
for f = 1 to 2: LoremIpsum(): next f
while (m$ <> "esc"): m$ = inkey$ : wend
a$ = Pmenu$( "The Menu!", "File Edit Search View Window Help")
a$ = chomp$(a$) //get rid of unwanted LF
clear screen: print: print: 
for f = 1 to 2: LoremIpsum(): next f   //recreate screen
Print reverse at (0,0) "   You selected " + a$ + "   "
inkey$: exit
```

![](imgs/menu_pmenu.png)

## PmenuDir()

디렉터리를 고르는 간단한 드롭다운 메뉴를 만듭니다.

이 서브루틴은 간단한 드롭다운 메뉴를 만드는 파이썬 프로그램인 함께 제공되는 유틸리티
`stdlib_pmenu`가 필요합니다. 소스 코드와 라이선스 조건은
[여기](https://github.com/sgtpep/pmenu)에서 얻을 수 있습니다. 이 유틸리티를 사용하면 앱의
의존성에 `python3`가 추가됩니다.

`Pmenu`는 메뉴를 표시하면서 화면을 지우므로 화면을 다시 만들 준비를 하십시오.

메뉴가 만들어지면 사용자는 화살표 키로 이동하거나 하나만 남을 때까지 옵션을 입력할 수
있습니다. ENTER는 선택하고, ESC는 종료하며 빈 문자열을 만듭니다.

**사용법**: `a$ = PmenuDir$ (Title$, InitialDir$)`

- `Title$:` 메뉴 위에 인쇄될 내용입니다. 여러 단어일 수 있습니다.
- `InitialDir$:` 시작할 선택적 디렉터리입니다.

**반환값**: 선택한 디렉터리를 문자열로 반환합니다.

유감스럽게도 CHDIR 명령이 없으므로 경로 이름을 만드는 데만 사용할 수 있습니다.

**예제**

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
while (m$ <> "esc"): m$ = inkey$ : wend
d$ = chomp$(system$("pwd"))
a$ = PmenuDir$( "Directories in " + d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ : 
print reverse "Press ESC to access the menu again": inkey$
d$ = "/boot/home/Desktop"
a$ = PmenuDir$( "Directories in " + d$, d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ 
inkey$: exit
```


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
