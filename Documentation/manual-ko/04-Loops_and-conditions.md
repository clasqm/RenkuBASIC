# 4\. 루프, 조건 및 서브루틴

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


## 조건

조건은 참이면 1, 거짓이면 0을 만드는 식입니다 (자세한 내용은 [2장](02-Numbers.html)
참조). RenkuBASIC에는 불리언 타입이 없으므로 0은 거짓, 0이 아닌 값은 참입니다.

## if

```basic
if (condition) print "yes"
if (condition) print "yes" else print "no"
```

여러 문이 필요하면 `then`을 사용하고 `end if`로 끝냅니다.

```basic
if (a > 10) then
    print "big"
elsif (a > 5) then
    print "medium"
else
    print "small"
end if
```
`then`은 선택 사항이지만, 여러 줄 형식에서는 가독성을 위해 유지하는 것이 좋습니다.

## switch

`switch`는 하나의 값을 여러 경우와 비교합니다.

```basic
switch choice
    case 1
        print "one"
    case 2
        print "two"
    default
        print "something else"
end switch
```
각 `case`는 값 또는 값의 목록을 받을 수 있습니다. 일치하는 `case`가 실행되고
`switch`가 끝납니다. 일치하는 항목이 없으면 `default`가 실행됩니다. `break`는
필요하지 않으며, RenkuBASIC에는 `switch`를 위한 `break`가 없습니다.

## 루프

### for와 next

```basic
for i = 1 to 10
    print i
next i
```
`step`은 증가량을 정합니다. 음수일 수 있습니다.

```basic
for i = 10 to 1 step -2
    print i
next i
```
### while과 wend

```basic
a = 1
while (a < 10)
    print a
    a = a + 1
wend
```
### repeat와 until

`repeat`는 몸체를 먼저 실행하고 `until`의 조건이 참이 될 때까지 반복합니다.

```basic
a = 1
repeat
    print a
    a = a + 1
until (a > 10)
```
### exit과 continue

`exit`는 가장 안쪽 루프를 즉시 빠져나갑니다. `continue`는 나머지 몸체를 건너뛰고 다음
반복으로 갑니다.

```basic
for i = 1 to 10
    if (i = 3) continue
    if (i = 6) exit
    print i
next i
```
## 점프

### goto

`goto`는 레이블이나 줄 번호로 점프합니다.

```basic
goto skip
print "never printed"
label skip
print "arrived"
```
### gosub와 return

`gosub`은 서브루틴으로 점프하고, `return`은 호출한 곳으로 돌아갑니다. `gosub`은
`return`이 있을 때만 사용하십시오. 뒤에서 설명하는 `sub`이 더 나은 선택입니다.

## 서브루틴

`sub`은 이름 있는 코드 블록을 정의합니다. `sub name`으로 시작하고 `end sub`로
끝냅니다. 인수는 값으로 전달되며, 배열 참조는 예외입니다.

```basic
sub greet(name$)
    print "Hello, " + name$
end sub

greet("Renku")
```
`local`은 서브루틴 안에서만 존재하는 변수를 만듭니다. `static`은 호출 사이에 값을
유지하는 변수를 만듭니다.

```basic
sub count()
    local n
    n = n + 1
    print n
end sub
```
`sub`에서는 `return`도 사용할 수 있습니다. `return`은 서브루틴을 끝냅니다.

연습 삼아 피보나치 수를 재귀적으로 계산해 보겠습니다.

```basic
print fib(10)
end

sub fib(n)
    if (n < 2) return n
    return fib(n - 1) + fib(n - 2)
end sub
```
## 라이브러리와 import

`import "file.yab"`은 다른 파일의 서브루틴과 함수를 현재 프로그램으로 불러옵니다.
파일은 `librarypath`에서도 찾습니다.

```basic
import "mylib.yab"
print double(21)
```
## 프로그램 끝내기

`exit`는 프로그램을 끝냅니다. `exit n`은 종료 코드 n으로 끝냅니다.

```basic
print "bye"
exit 0
```
`end`도 같은 일을 합니다.

## 인터럽트

`on interrupt`는 Ctrl+C 같은 인터럽트를 처리하는 서브루틴을 지정합니다.

```basic
on interrupt handler
for i = 1 to 1000000
    print i
next i
end

sub handler()
    print "interrupted"
    exit 1
end sub
```

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
