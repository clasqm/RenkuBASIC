# 7\. 콘솔 인쇄와 입력

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


이 장의 모든 것은 프로그램이 시작된 Terminal 창에서 일어납니다. 장 끝의 화면 명령은
ncurses 지원으로 빌드해야 하며, RenkuBASIC 패키지에는 포함되어 있습니다.

## print

`print`는 인수를 화면에 쓰고 새 줄을 시작합니다. 쉼표로 구분된 항목은 사이에 탭을 두고
쓰이며, 항목은 숫자나 문자열일 수 있습니다.

```basic
name$ = "Renku"
print "Hello, ", name$, " version ", 1.8
```
끝의 세미콜론은 줄바꿈을 억제하므로 다음 `print`가 같은 줄에서 계속됩니다.

```basic
print "Hello ";
print "world!"
```
끝의 쉼표는 대신 출력을 탭 위치에 둡니다.

```basic
print 1, 2,
print 3
```
인수 없는 `print`는 빈 줄을 씁니다. 같은 문은 `\#` 파일 번호가 뒤따르면 파일에
쓰며, `print #`를 다루는 [6장](06-File_handling.html)에서 설명합니다.

## print using

`print value using format$`은 [3장](03-Strings.html#str)에서 설명하는 형식으로 숫자를
인쇄합니다. `using`은 숫자를 `str$()`로 서식 지정하는 것과 정확히 같습니다.

```basic
for i = 1 to 3
    print sqrt(i) using "##.###"
next i
```
두 번째 인수는 `3,141.59`를 `3.141,59`로 쓰는 언어를 위해 소수점과 천 단위 구분자를
바꿉니다.

```basic
print 3141.59 using("##,###.##", ".,")
```
## input

`input`은 사용자에게 값을 묻습니다. 첫 인수는 프롬프트 문자열일 수 있으며, 값은 뒤에
오는 변수에 저장됩니다. 프롬프트가 없으면 `?`를 인쇄합니다.

```basic
input "Your name: ", name$
print "Hello, ", name$
```
`input`은 입력된 내용을 공백에서 나누므로, 변수 두 개를 읽으면 한 줄에서 단어 두 개를
가져옵니다.

```basic
input "Two numbers: ", a, b
print a + b
```
파일에서 읽는 것도 `\#` 뒤에 파일 번호를 붙이면 같은 방식으로 동작합니다. `input #`를
다루는 [6장](06-File_handling.html)을 참조하십시오.

## line input

`line input`은 공백을 포함한 한 줄 전체를 읽고 끝의 줄바꿈을 제거합니다. 이름, 문장,
파일 줄에 알맞은 명령입니다.

```basic
line input "Say something: ", text$
print len(text$), " characters"
```
## 화면: clear screen

고급 화면 명령은 먼저 화면을 지워야 합니다. `clear screen`은 터미널을 지우고
RenkuBASIC을 전체 화면 모드로 전환하여 커서를 어디든 배치할 수 있게 합니다. `cls`는
`clear screen`의 동의어입니다. bash 스크립트의 `tput init`과 같다고 생각하십시오.
둘 다 `ncurses`를 활성화합니다.

```basic
clear screen
print "The screen is now ours."
```
화면을 지운 프로그램이 끝나면 인터프리터는 `\---Program done, press RETURN---`을
인쇄하고 기다리므로 출력을 읽을 수 있습니다 ([4장](04-Loops_and-conditions.html#ending-the-program)의
`end` 참조).

## print at

`print at(x, y)`는 지운 화면의 위치에 인쇄하며, 왼쪽 위 모서리가 0, 0부터 셉니다. `at`
대신 `@`를 쓸 수 있습니다. 화면을 벗어난 위치는 가장자리로 잘립니다.
`peek("screenwidth")`와 `peek("screenheight")`는 터미널의 크기를 알려 줍니다.

```basic
clear screen
w = peek("screenwidth") - 1
h = peek("screenheight") - 1
print at(w/2, h/2) "middle"
```
위치는 색과 결합할 수 있으며, 순서는 `color`가 먼저, 그다음 `at`입니다.

## print color

`print color(fore$)` 또는 `print color(fore$, back$)`는 해당 인쇄의 텍스트 색을
바꿉니다. 이름은 `black`, `white`, `red`, `blue`, `green`, `yellow`, `cyan`,
`magenta`이며 세 글자로 줄일 수 있습니다. `colour` 철자도 허용됩니다. 색은
`clear screen`이 필요합니다.

```basic
clear screen
print color("red") "red text"
print color("black", "yellow") "black on yellow"
```
## print reverse

`print reverse`는 해당 인쇄에서 전경색과 배경색을 바꾸어 텍스트를 눈에 띄게 합니다.
`clear screen`이 필요합니다.

```basic
clear screen
print "normal, "
print reverse "reversed"
```
## inkey$

`inkey$`는 키 입력을 기다리고 키를 문자열로 반환합니다. 인수를 주면 최대 그 초만큼
기다리고 아무 키도 눌리지 않으면 `""`를 반환합니다. `inkey$`는 `clear screen`이
필요합니다.

일반 키는 자기 자신을 반환하고, 기능 키는 `f1`부터 `f24`까지, 특수 키는 `enter`,
`backspace`, `del`, `esc`, `tab`, `up`, `down`, `left`, `right`, `home`, `end`, `ins`,
`scrnup`, `scrndown`을 반환합니다. 그래픽 창의 마우스 입력은
[10장](10-Windows.html#mouse)에서 설명합니다.

```basic
clear screen
print "Press a key, or wait three seconds."
k$ = inkey$(3)
print "You pressed: ", k$
```
## getscreen$()와 putscreen

`getscreen$(x1, y1, x2, y2)`는 화면의 사각형을 문자열로 복사하고,
`putscreen s$, x, y`는 그런 문자열을 위치에 다시 그립니다. 둘 다 `clear screen`이
필요합니다.

```basic
clear screen
print "Hello"
s$ = getscreen$(0, 0, 5, 1)
putscreen s$, 10, 5
```
## peek와 터미널

`peek("screenwidth")`와 `peek("screenheight")`는 터미널의 크기를 문자 단위로
반환합니다. 대응하는 `peek$()`와 다른 `peek` 대상은
[8장](08-System_interactions.html#peek)에서 설명합니다.

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
