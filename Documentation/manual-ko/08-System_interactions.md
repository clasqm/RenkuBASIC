# 8\. 시스템 상호작용

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


## 다른 프로그램 실행

### system()

`system(command$)`는 명령을 셸에 넘기고 종료 코드를 반환합니다. 명령의 출력은
표시되지 않습니다. 출력을 원하면 `system$()`을 사용하십시오. `sys()`는 `system()`의
동의어입니다.

```basic
if (system("mkdir " + dir$) <> 0) error "could not create the directory"
```
### system$()

`system$()`은 명령을 실행하고 끝의 줄바꿈을 포함한 전체 출력을 하나의 문자열로
반환합니다. `shell()`, `sys$()`, `shell$()`은 `system$()`의 동의어입니다.
`chomp$()`는 줄바꿈을 제거합니다 ([3장](03-Strings.html#chomp) 참조).

```basic
print "Today is ", chomp$(system$("date"))
```
일부 Posix 명령에는 줄바꿈을 억제하는 자체 스위치가 있습니다.

**launch**

`launch file$`은 RenkuOS가 해당 유형에 연결한 응용 프로그램으로 파일을 엽니다. URL이나
이메일 주소도 동작합니다.

```basic
launch "https://wayofrenkuos.miraheze.org"
```
## 날짜와 시간

### date$

`date$`(괄호 없이)는 하이픈으로 구분된 여섯 필드의 고정폭 문자열을 반환합니다. 요일
번호(0 = 일요일), 월 번호, 월의 날짜, 네 자리 연도, 축약 요일 이름, 축약 월 이름입니다.

```basic
dim f$(6)
n = split(date$, f$(), "-")
print f$(4), "-", f$(2), "-", f$(3)
```
### time$

`time$`(또는 `time$()`)는 하이픈으로 구분된 네 필드를 반환합니다. 시, 분, 초, 그리고
프로그램이 시작된 뒤 지난 초 수입니다. 처음 세 필드는 두 자리로 0이 채워집니다.

```basic
print "The time is ", left$(time$, 8)
```
### sleep, pause, wait

`sleep n`, `pause n`, `wait n`은 같은 명령의 세 가지 이름입니다. `n`초 동안
기다리며, `n`은 분수일 수 있습니다. sleep은 중단할 수 없지만, `inkey$(n)`은 최대 `n`초
동안 키를 기다립니다 ([7장](07-Console_printing.html#inkey) 참조).

```basic
print "Please wait ..."
sleep 1.5
print "done"
```
## 끝내기와 실패

### exit

`exit`는 프로그램을 즉시 멈춥니다. `exit n`은 셸에 종료 코드 `n`도 반환합니다.

```basic
print "leaving now"
exit 1
```
### error

`error message$`는 현재 줄 번호와 함께 RenkuBASIC 오류를 인쇄하고 프로그램을
멈춥니다. 입력을 거부하거나 불가능한 상태를 알릴 때 사용하십시오.

```basic
a = 12
if (a > 10) error "value out of range: " + str$(a)
```
### iscomputeron

`iscomputeron`은 컴퓨터가 켜져 있는 동안 1입니다. 이상해 보여야 하는 무한 루프를 위해
존재합니다. 실제로는 대신 `while (1)`을 사용하십시오.

```basic
while (iscomputeron)
    sleep 1
wend
```
## peek, peek$, poke

### peek

`peek`은 인터프리터와 시스템에서 숫자를 읽습니다. 인수가 무엇을 읽을지 고릅니다.


|인수                           |반환값                                             |
|---|---|
|`peek(n)`                      |열린 파일 `n`의 다음 바이트                        |
|`"screenwidth"`, `"screenheight"`|`clear screen` 뒤의 터미널 크기(문자 단위)         |
|`"desktopwidth"`, `"desktopheight"`|데스크톱 크기(픽셀 단위)                           |
|`"menuheight"`                 |메뉴 막대 높이(픽셀 단위)                          |
|`"scrollbarwidth"`             |세로 스크롤바 너비(픽셀 단위)                      |
|`"tabheight"`                  |탭 뷰에서 탭의 높이(픽셀 단위)                     |
|`"argument"`                   |프로그램에 남은 인수 수                            |
|`"isbound"`                    |바인드된 프로그램이 없는 RenkuBASIC에서는 항상 0   |
|`"version"`                    |주 버전 번호                                       |
|`"loudness"`                   |현재 시스템 볼륨                                   |
|`"error"`                      |마지막 `open`/`seek` 오류 번호 (아래 참조)         |

```basic
print "Desktop: ", peek("desktopwidth"), "x", peek("desktopheight")
```
### peek$()

`peek$`는 문자열을 읽습니다.


|인수                 |반환값                                   |
|---|---|
|`peek$("os")`        |운영 체제 이름, `RenkuOS`                 |
|`peek$("version")`   |전체 버전 문자열                          |
|`peek$("infolevel")` |`debug`, `note`, `warning`, `error`, `fatal`|
|`peek$("error")`     |마지막 `open`/`seek` 오류 설명            |
|`peek$("library")`   |이 문이 속한 라이브러리                   |
|`peek$("env", name$)`|환경 변수의 값                            |
|`peek$("argument")`  |프로그램에 주어진 다음 인수               |
|`peek$("refsreceived")`|데이터 파일을 열 때 사용한 파일           |
|`peek$("loudness")`  |문자열로서의 볼륨                         |

```basic
while (peek("argument"))
    print peek("argument"), ": ", peek$("argument")
wend
```
인수는 프로그램 파일 뒤에 주어진 것입니다. `renkubasic app.yab one two`에서
`peek$("argument")`는 `one`을 반환하고 다음에 `two`를 반환하며,
`peek("argument")`는 2부터 하나씩 줄어듭니다. 명령줄 옵션에 사용하십시오.

```basic
print "Hello, ", peek$("argument")
```
### poke

`poke`는 `peek`이 읽을 수 있는 것을 바꿉니다.

- `poke "infolevel", "debug"`는 인터프리터가 보고하는 양을 바꿉니다.
- `poke #n, byte`는 열린 파일 `n`에 바이트 하나를 씁니다.

```basic
poke "infolevel", "note"
print "notes are now shown"
poke "infolevel", "warning"
```
### 파일과 peek, poke

`peek(n)`은 파일 `n`의 다음 바이트를 반환하고 위치를 옮기며, `eof(n)`은 읽을 내용이
없을 때를 알려 줍니다. `poke #n, value`는 바이트 하나를 씁니다. 이것이 파일을 바이트
단위로 복사하는 방법이고, `b` 모드로 연 이진 파일을 다루는 방법입니다
([6장](06-File_handling.html) 참조).

```basic
open "a.txt" for reading as 1
open "b.txt" for writing as 2
while (not eof(1))
    poke #2, peek(1)
wend
close -2
```
### open 및 seek 오류

`open` 또는 `seek`을 조건으로 사용하면 실패해도 프로그램이 멈추지 않으며,
`peek("error")`(숫자) 또는 `peek$("error")`(메시지)가 설명합니다.


|코드|의미                              |
|---|---|
|2   |그 파일 번호가 이미 사용 중입니다  |
|3   |유효한 파일 모드가 아닙니다        |
|4   |파일을 열 수 없습니다              |
|5   |열린 파일이 너무 많습니다          |
|9   |잘못된 스트림 번호입니다           |
|10  |seek이 파일 위치를 정할 수 없습니다|
|11  |열리지 않은 파일에서 seek합니다    |
|12  |seek 모드가 `begin`, `end`, `here`가 아닙니다|

```basic
if (open(1, "missing.txt") = 0) print peek$("error")
```
## 클립보드

### clipboard copy와 clipboard paste$

`clipboard copy text$`는 문자열을 시스템 클립보드에 놓고 기존 내용을 바꿉니다.
`clipboard paste$`는 클립보드의 내용을 문자열로 반환합니다.

```basic
clipboard copy "written by RenkuBASIC"
print clipboard paste$
```
## 파일과 디렉터리

이 함수들은 번호가 붙은 스트림이 아니라 이름으로 파일을 다루며,
[6장](06-File_handling.html)의 명령을 보완합니다. 모두 문자열을 반환합니다.

### 디렉터리 상수와 currentdir$

RenkuBASIC은 시작할 때 이 읽기 전용 문자열 상수를 설정합니다. 프로그램은 이를 바꿀 수
없습니다. 모든 경로는 끝의 슬래시와 끝의 줄바꿈이 없습니다.

|상수|값|
|---|---|
|`programdir$`|현재 프로그램이 있는 디렉터리, 예: `/boot/home/Desktop`; 직접 모드에서는 빈 값|
|`startdir$`|프로그램을 시작한 디렉터리; 직접 모드에서는 빈 값|
|`bindir$`|`renkubasic` 실행 파일이 있는 디렉터리|
|`syslibdir$`|`librenkubasic.so` 라이브러리가 있는 디렉터리|
|`userlibdir$`|표준 라이브러리 같은 RenkuBASIC 라이브러리가 있는 디렉터리|
|`desktopdir$`|데스크톱 디렉터리 (`B_DESKTOP_DIRECTORY`)|
|`trashdir$`|시스템 휴지통 디렉터리 (`B_TRASH_DIRECTORY`)|
|`tempdir$`|시스템 임시 디렉터리 (`B_SYSTEM_TEMP_DIRECTORY`)|

직접 모드는 프로그램 파일 없이 RenkuBASIC을 실행하는 것입니다. `currentdir$`는
상수가 아니라 문자열 변수입니다. `chomp$(system$("pwd"))`처럼 현재 디렉터리를
담으며, 사용할 때마다 다시 읽습니다. 프로그램이 여기에 할당해도 다음 사용에서는 여전히
현재 디렉터리를 반환합니다. 이 이름들은 모두 대소문자를 구분하지 않습니다.

```basic
print "program: ", programdir$
print "started in: ", startdir$
print "now in: ", currentdir$
print "temp: ", tempdir$
```


|함수                              |반환값                                                       |
|---|---|
|`BFILE_SIZE$(file$)`              |파일 크기, 예: `12.5 KB`                                     |
|`BDIR_SIZE$(path$)`               |디렉터리의 전체 크기                                         |
|`BFILE_COPY$(source$, destination$)`|성공하면 `3:File copied`, 아니면 오류 코드와 메시지          |
|`BFILE_LINK$(target$, link$)`     |`3:Symlink created: ...`, 아니면 오류 코드와 메시지          |
|`BFILE_DIR_EXISTS$(path$)`        |파일 또는 디렉터리가 있으면 `1`, 없으면 `0`                  |
|`BFILE_DELETE$(path$)`            |파일 또는 빈 디렉터리가 삭제되면 `1`, 아니면 `0`             |

### BFILE\_SIZE$()

```basic
print "size: ", BFILE_SIZE$("/boot/system/bin/renkubasic")
```
### BDIR\_SIZE$()

```basic
print "home directory: ", BDIR_SIZE$("/boot/home")
```
### BFILE\_COPY$()

```basic
print BFILE_COPY$("a.txt", "b.txt")
```
### BFILE\_LINK$()

```basic
print BFILE_LINK$("/boot/home/a.txt", "/boot/home/b.txt")
```
### BFILE\_DIR\_EXISTS$()

```basic
if (BFILE_DIR_EXISTS$("/boot/home") = "1") print "home exists"
```
### BFILE\_DELETE$()

```basic
print BFILE_DELETE$("/boot/home/old.txt")
```
## 파일 속성

RenkuOS는 파일 내용 옆에 속성을 저장합니다. `attribute` 명령으로 이를 읽고 쓰며, 속성
이름에는 `Media:Width` 같은 네임스페이스가 포함될 수 있습니다.

### attribute set

`attribute set type$, name$, value$, file$`은 속성을 설정하고, 이미 있으면 바꿉니다.
type은 `String`, `Int`, `i8`, `u8`, `i16`, `u16`, `i32`, `u32`, `i64`, `u64`,
`Double`, `Float`, `Mime`, `Bool`, `Time` 중 하나입니다.

```basic
attribute set "String", "MyApp:Comment", "written by RenkuBASIC", "notes.txt"
```
### attribute get$

`value$ = attribute get$ name$, file$`는 속성을 문자열로 반환합니다. 빈 이름은 모든
속성과 그 유형의 목록을 반환하고, 빈 이름과 빈 파일 이름은 프로그램의 디렉터리를
반환합니다.

```basic
print attribute get$ "", "notes.txt"
```
### attribute get

`value = attribute get name$, file$`는 속성의 숫자 값을 반환하며, `Bool` 속성에서는
1 또는 0입니다.

```basic
if (attribute get "BEOS:PREF_APP", "notes.txt") print "has a preferred app"
```
### attribute clear

`attribute clear name$, file$`는 속성을 삭제합니다.

```basic
attribute clear "MyApp:Comment", "notes.txt"
```
## 스레드

### thread get

`id = thread get option$, program$`은 실행 중인 프로그램을 찾습니다. `"teamid"`에서는
program$이 전체 명령줄이고, `"threadid"`에서는 프로그램 이름입니다. 일치하는 것이 없으면
-1을 반환합니다.

```basic
print thread get "teamid", "/boot/system/bin/renkubasic"
```
### thread remove

`thread remove option$, id`는 팀 또는 스레드를 종료하고 성공하면 1을 반환합니다. 시스템을
충돌시킬 수 있으므로 무엇을 하는지 알 때만 사용하십시오.

```basic
id = thread get "teamid", "/boot/home/kamikaze.yab"
print thread remove "teamid", id
```
## 지역화

이 명령들은 카탈로그 파일을 사용하여 프로그램의 문자열을 사용자의 언어로
번역합니다.

### localize

`localize`는 창, 위젯, 메뉴의 문자열에 자동 번역을 켜며, `localize catalog$`는 사용할
카탈로그를 지정합니다. 예: `x-vnd.myprogram`.

```basic
localize "x-vnd.myprogram"
window open 100,100 to 300,200, "Win", "Win"
window close "Win"
```
카탈로그는 `/boot/system/data/locale/catalogs`(설치됨) 또는
`/boot/home/config/non-packaged/data/locale/catalogs`(개발 중)에 있으며, 카탈로그
이름의 디렉터리 안에 `en.catalog`, `de.catalog` 같은 언어별 파일이 하나씩 있습니다.
카탈로그의 각 줄에는 원래 문자열과 번역이 있으며, 둘 다 따옴표로 묶습니다.

```
# English        German
"File"           "Datei"
"Quit"           "Beenden"
```
### localize stop

`localize stop`은 자동 번역을 다시 끕니다. 지역화를 다시 켤 때까지 위젯이 올바르게
동작하지 않을 수 있으므로, 분명한 이유가 있을 때만 사용하십시오.

```basic
localize stop
print "untranslated from here on"
```
### translate$()

`translate$(text$)`는 활성 카탈로그를 사용하여 문자열 하나를 번역합니다. 메뉴 메시지처럼
이미 번역된 상태로 돌아오는 메시지에 사용하십시오.

```basic
print translate$("File")
```
### language$

`language$`는 현재 시스템 언어를 두 글자 코드로 반환합니다. 예: `en`, `de`, `fr`.
번역된 메시지나 파일을 고를 때 사용하십시오.

```basic
a$ = language$
if (a$ = "de") print "Hallo"
```
### LANGUAGE_AVAILABLE$()

`LANGUAGE_AVAILABLE$(option$)`은 설치된 언어를 나열합니다. `"code"`는 `en-EN` 같은
코드를, `"realname"`은 `English (Europe)` 같은 이름을 반환하고, `"CD_with_index"` 또는
`"RN_with_index"`는 각 항목 앞에 번호를 붙입니다.

```basic
print LANGUAGE_AVAILABLE$("code")
```
### TIMEZONES_AVAILABLE$와 DEFAULTTIMEZONE

`TIMEZONES_AVAILABLE$`는 시스템이 아는 시간대를 나열합니다. `DEFAULTTIMEZONE`은 현재
시간대를 숫자로 반환합니다.

```basic
print DEFAULTTIMEZONE
```
## 내장 설명서

### doc

`doc`은 무시되지 않고 모아지는 주석을 시작합니다. 텍스트는 `docu$()` 배열에 들어가며,
`renkubasic -doc program.yab`이 그것을 인쇄합니다. `docu`와 `documentation`도
허용됩니다.

```basic
doc  This program adds two numbers.
doc  It is an example of embedded documentation.
input "First: ", a
input "Second: ", b
print a + b
```
### docu$()

`docu$()`는 모인 설명서를 한 줄에 한 항목씩, 인덱스 1부터 담습니다.
`arraysize(docu$(), 1)`은 줄 수를 알려 줍니다.

```basic
for i = 1 to arraysize(docu$(), 1)
    print docu$(i)
next i

docu  A line of documentation.
```

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
