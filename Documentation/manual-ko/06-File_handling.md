# 6\. 파일 처리

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


RenkuBASIC은 번호가 붙은 파일을 통해 텍스트를 읽고 씁니다. `open`은 번호를 주고,
`print #`와 `input #`이 그것을 사용하며, `close`가 번호를 반납합니다.

다른 방언들과 비교하면 RenkuBASIC의 파일 처리 기능은 배우기 쉽습니다. 믿어 주십시오,
BaCon이 훨씬 어렵습니다!

이론적으로 최대 124개의 파일을 동시에 열 수 있습니다. 그러지 마십시오.

## open

가장 간단한 형식은 읽기 위해 파일을 엽니다.

```basic
open 1, "notes.txt"
line input #1 a$
print a$
close 1
```
파일 번호는 샵 기호와 함께 쓸 수 있으며, 모드는 문자열 또는 `for ... as` 절로 줄 수
있습니다.

```basic
open "log.txt" for writing as #2
print #2 "a line"
close #2
```

|모드                  |의미                                                                     |
|--------------------|------------------------------------------------------------------------|
|`"r"` 또는 `for reading`|읽기 전용; 파일이 있어야 합니다 (기본값)                                |
|`"r+"`              |읽기와 쓰기; 없으면 만들어지지만 `print #`는 동작하지 않고 `poke`만 동작합니다|
|`"w"` 또는 `for writing`|쓰기 전용; 만들고 기존 파일은 비웁니다                                  |
|`"a"` 또는 `for appending`|추가; 없으면 만듭니다                                                   |
|`b`를 붙여서, 예: `"rb"`|텍스트 모드 대신 이진 모드                                               |

`open`은 함수로도 사용할 수 있습니다. 그러면 파일 번호를 반환하거나, 파일을 열지
못하면 0을 반환하므로 조건에서 사용할 수 있습니다. `peek$("error")`는 무엇이 잘못됐는지
알려 주며, 코드는 [8장](08-System_interactions.html#open-and-seek-errors)에 있습니다.

```basic
f = open("missing.txt", "r")
if (f = 0) print "could not open: ", peek$("error")
```
번호를 생략하면 `open()`이 하나를 골라 반환합니다.

```basic
f = open("notes.txt")
print eof(f)
close f
```
하지만 open()이 번호를 고르게 하면 1–123만 검색하므로 자동 선택은 123번 채널까지이며,
#124는 명시적으로 지정해야만 닿을 수 있습니다.

**close**

`close n`은 파일 하나를 닫고, `close -2`는 열린 모든 파일을 닫습니다. 닫으면 번호를
재사용할 수 있게 해제하고 대기 중인 출력을 내보냅니다.

```basic
open "data.txt" for writing as 1
print #1 "one"
close -2
```
필요 없는 채널을 가능한 빨리 닫는 것은 배워야 할 가장 중요한 RenkuBASIC 기술 중
하나입니다.

**쓰기: print**

`print #n`은 `print`가 화면에 쓰는 방식과 정확히 같은 방식으로 파일에 씁니다. 쉼표는
탭으로 항목을 구분하고, 끝의 세미콜론은 줄바꿈을 억제하며, `using`은 숫자의 형식을
지정합니다. [7장](07-Console_printing.html#print)을 참조하십시오.

```basic
open "table.txt" for writing as 1
for i = 1 to 3
    print #1 i, i * i
next i
close 1
```
## freefile

`freefile`은 사용 중이 아닌 가장 낮은 파일 번호를 반환합니다. 파일 번호를 직접
정할 때 사용하십시오. 결과는 숫자이므로 `handle = freefile`은 괄호 없이도
동작합니다.

```basic
handle = freefile : open "file.txt" for writing as #handle
print #handle "written through the first free channel"
close #handle
```
모든 채널을 사용 중이면 `freefile`은 0을 반환합니다.

## kill, rm, del

`kill filename$`은 파일 하나를 완전히 삭제합니다. `rm`과 `del`은 `kill`의
동의어입니다. 이름은 단일 파일이어야 합니다. 이름에 `*`나 `?`가 있으면 `kill`은 아무것도
삭제하지 않고 2를 반환합니다. `kill`의 반환값은 다음과 같습니다.

|코드|의미|
|---|---|
|0|파일이 삭제되었습니다|
|1|파일이 없습니다|
|2|이름에 `*` 또는 `?`가 있거나 단일 파일 이름이 아닙니다|
|4|다른 실패, 예: 디렉터리이거나 권한이 없음|

`kill "old.txt"`와 `x = kill "old.txt"` 모두 유효합니다.

```basic
x = kill "old.txt"
if (x = 1) print "no such file"
```

## trash

`trash filename$`은 파일 하나를 시스템 휴지통으로 옮깁니다. `kill`처럼 파일 이름 하나만
받습니다. 반환 코드는 `kill`과 같습니다. 성공하면 0, 파일이 없으면 1, 이름에 `*`나
`?`가 있으면 2, 그 밖의 실패는 4입니다. `x = trash "old.txt"`도 유효합니다.

```basic
x = trash "old.txt"
if (x <> 0) print "could not move the file to the trash: ", x
```

## 읽기: input #와 line input

`line input #n`은 공백을 포함한 한 줄 전체를 끝의 줄바꿈 없이 읽습니다. `input #n`은
한 번에 항목 하나를 읽고 공백에서 멈추므로, 변수 세 개는 한 줄에서 단어 세 개를
가져옵니다.

```basic
open "table.txt"
line input #1 a$
print a$
close 1
open "words.txt" for writing as 1
print #1 "alpha beta"
close 1
open 1, "words.txt"
input #1 first$, second$
print second$, first$
close 1
```
## eof()

`eof(n)`은 읽을 내용이 없으면 1, 아니면 0을 반환합니다. `while (not eof(n))`으로
루프를 돌며 파일 전체를 읽으십시오.

```basic
open 1, "notes.txt"
while (not eof(1))
    line input #1 a$
    print a$
wend
close 1
```
## seek와 tell

`seek #n, position`은 읽기/쓰기 위치를 옮깁니다. 선택적인 세 번째 인수는 위치가 무엇을
기준으로 세어지는지 정합니다. `"begin"`(기본값), `"end"` 또는 `"here"`입니다.

`tell(#n)`은 현재 위치를 바이트 단위로 반환합니다.

```basic
open 1, "notes.txt"
seek #1, 0, "end"
print "size: ", tell(#1)
close 1
```
어떤 위치에 쓰면 그곳의 바이트를 덮어쓰며, 삽입하지 않습니다. 파일 크기를 찾는
전통적인 방법은 위의 끝으로 이동한 뒤 tell을 쓰는 조합이고, 직접적인 방법은
`BFile_Size$()`([8장](08-System_interactions.html#bfile_size) 참조)입니다.

## 단일 바이트 읽기와 쓰기

`peek(n)`은 열린 파일의 다음 바이트를 숫자로 반환하고 위치를 앞으로 옮깁니다. 파일
끝에서는 오류를 만들므로 `eof()`로 검사하십시오. `poke #n, byte`는 바이트 하나를
씁니다. 이진 파일은 이렇게 다루며, `b` 모드로 여십시오.

```basic
open 1, "notes.txt", "rb"
while (not eof(1))
    print peek(1), " "
wend
close 1
```
## 파일과 설명서의 나머지 부분

`peek`과 `poke`는 [8장](08-System_interactions.html#peek)에서 파일 복사, 삭제, 연결,
크기 측정을 위한 `BFile_*` 함수와 RenkuOS 파일 속성용 `attribute` 명령과 함께
설명합니다. [9장](09-Alerts_and_filepanels.html#filepanel)의 `filepanel`은 사용자에게
파일 이름을 묻습니다.


---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
