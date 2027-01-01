# 1\. 소개

- - -
**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

- - -
## RenkuBASIC이란

RenkuBASIC은 현대적인 그래픽 인터페이스를 갖춘 전통적인 BASIC 인터프리터입니다.
이는 고전적인 BASIC 구문 - 줄 번호, `goto`, `gosub`, `read`/`data`, `$`로 끝나는
문자열 변수 \- 을 이해하고, 여기에 적절한 서브루틴과 함수, 라이브러리, 배열, 구조화된
루프, 그리고 RenkuOS 사용자 인터페이스에 대한 직접 접근을 더합니다.

이는 [yab](https://github.com/lorglas/yab)을 기반으로 하며, yab은 다시
[yabasic](https://github.com/marcIhm/yabasic)을 기반으로 합니다. yab용으로 작성된
프로그램은 보통 변경 없이 실행됩니다. yabasic 프로그램은 "그래픽 창"을 호출하지
않는 한 실행됩니다. RenkuBASIC은 이 프로그래밍 전통의 RenkuOS 판입니다. 그래픽
명령은 RenkuOS API를 사용하고, 인터프리터는 자신을 RenkuOS 응용 프로그램으로
등록하며, 작은 런처 스텁이 각 프로그램에 고유한 Deskbar 및 "최근 응용 프로그램"
항목을 제공합니다 ([부록 D](Appendix-D.html) 참조).

RenkuBASIC은 `renkubasic` 실행 파일과 `librenkubasic.so` 라이브러리로 구성됩니다.
정말로 필요한 것은 이것뿐입니다. 콘솔 프로그램과 GUI 프로그램을 위한 인터프리터는
하나입니다. 창을 열지 않는 프로그램은 일반 터미널 BASIC처럼 동작하고, 창을 여는
프로그램은 어떤 전통을 따르든 RenkuOS 응용 프로그램이 됩니다. RenkuBASIC은 이
50년 된 CLI 코드를 실행할 수 있습니다.

![Hammurabi](../manual-images/1.2.png)

그리고 완전히 기능하는 위젯으로 가득 찬 현대적인 GUI 프로그램을 만들 수 있습니다.

![AllInOne](../manual-images/1.3.png)

그 사이의 무엇이든 가능합니다.

### 프로그램 실행

프로그램을 텍스트 편집기에서 작성하고 `.yab` 확장자로 저장하십시오. 예를 들어
`Hello.yab`입니다. 그런 다음 Terminal에서 실행하십시오.

```sh
renkubasic Hello.yab
```
`renkubasic`을 `.yab` 파일을 여는 프로그램으로 설정하거나, 프로그램용 런처 스텁을
빌드하여 Tracker에서 프로그램을 시작할 수도 있습니다 ([부록 D](Appendix-D.html)
참조).

인터프리터는 파일을 읽고 컴파일한 다음 실행합니다. 오류는 줄 번호와 문제가 있는
텍스트와 함께 보고됩니다. 전체 프로그램이 구문 분석되고 컴파일될 때까지 아무것도
실행되지 않으므로, 어디에든 구문 오류가 있으면 프로그램이 시작되지 않습니다.

통합 개발 환경(IDE)은 버튼 하나로 프로그램을 실행할 수 있는 더 정교한 텍스트
편집기입니다. RenkuBASIC에는 IDE가 포함되어 있지 않습니다. 이는 앞으로도 IDE가
없다는 뜻이 아니라, 이 언어를 위해 개발하는 IDE는 별도 패키지로 제공된다는
뜻입니다.

## 첫 번째 프로그램

이것을 `Hello.yab`(또는 `test.bas`, 정말 원하는 이름)로 저장하고 실행하십시오.

```basic
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
![첫 번째 프로그램!](../manual-images/1.0.png)

`print`는 Terminal 창에 씁니다 ([7장](07-Console_printing.html) 참조). 두 번째 줄은
변수 `name$`에 문자열을 할당합니다. `$`는 문자열 변수를 표시하며, `$`가 없는 변수는
숫자를 담습니다.

모든 RenkuBASIC 프로그램은 RenkuOS 응용 프로그램이므로 MIME 서명이 있습니다.
서명은 `application/x-vnd.renkubasic-app`이며, 프로그램이 파일 상단 근처의 주석에서
자신의 서명을 지정한 경우에는 그 서명을 사용합니다.

```basic
#mimetype "application/x-vnd.Pong.yab"
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
다른 프로그램은 서명을 사용하여 이 프로그램에 메시지를 보냅니다 ([10장](10-Windows.html#message-send)의
`message send` 참조). 두 응용 프로그램은 서명을 공유할 수 없으므로, 다른 프로그램과
나란히 실행되어야 하는 프로그램은 고유한 서명이 필요합니다. 인터프리터는 서명
리소스를 포함하지 않으므로 불일치에 대한 경고를 표시하지 않습니다.

## 직접 모드

파일 이름 없이 시작하면 RenkuBASIC은 키보드에서 프로그램을 읽고, Return 키를 두 번
누르는 즉시 실행합니다.

```sh
renkubasic
```
![직접 모드](../manual-images/1.1.png)

이것은 빠른 실험을 위한 것입니다. 프로그램을 저장할 수 없으므로, 보관하고 싶은
것에는 편집기를 사용하십시오.

## 명령줄 옵션


|옵션              |의미                                                                             |
|---|---|
|`\-help`          |짧은 도움말; `\-help-usage`와 `\-help-license`는 사용법과 라이선스를 인쇄합니다 |
|`\-version`       |버전을 인쇄하고 종료합니다                                                       |
|`\-execute COMMANDS`|하나의 문자열로 주어진 명령을 실행합니다. 예: `renkubasic -execute "print 2+2"`  |
|`\-check`         |컴파일만 하고 가능한 호환성 문제를 보고합니다                                    |
|`\-docu NAME`     |프로그램 또는 라이브러리의 내장 설명서를 인쇄합니다 (`doc` 참조)                  |
|`\--fallbacks`    |문서 명령의 기본 및 대체 프로그램을 인쇄하고 종료합니다                          |
|`\-librarypath DIR`|기본 라이브러리 디렉터리보다 먼저 DIR에서 라이브러리를 찾습니다                |
|`\-infolevel LEVEL`|표시할 진단 출력의 양: `debug`, `note`, `warning`(기본값), `error` 또는 `fatal` |
|`\-enter`         |프로그램이 끝난 후 Return 키를 기다립니다                                        |
|`\--`             |이 뒤의 모든 것은 인터프리터가 아니라 프로그램에 속합니다                        |

옵션은 짧게 줄일 수 있습니다. 짧은 형식은 인터프리터 자체 목록에서 처음 맞는 옵션을
선택하므로, `\-e`는 `\-execute`가 아니라 `\-enter`를 뜻합니다. 후자를 사용하려면
`\-ex` 또는 `\-execute`라고 쓰십시오.

## 프로그램 구조

프로그램은 줄의 연속입니다. 필수 줄 번호는 없지만 사용할 수 있으며, `goto`와
`gosub`은 줄 번호 또는 레이블을 받습니다. 한 줄에 콜론으로 구분하여 여러 문을 넣을
수 있습니다.

```basic
a = 1
b = 2
print a + b
```
그리고

```basic
a = 1 : b = 2 : print a + b
```
는 정확히 같은 코드입니다. 줄 끝의 콜론은 허용됩니다. 콜론만 있는 줄도
허용됩니다.

RenkuBASIC에는 줄 이어쓰기가 없습니다. 각 문을 한 줄에 유지하거나, 여러 문을
콜론으로 구분하십시오.

### 레이블

레이블은 한 줄에 단독으로 쓰는 이름이며, `goto`와 `gosub`이 그것으로 점프합니다.

```basic
goto skip
print "never printed"
label skip
print "jumped here"
```
**역사적 완전성을 위해서만 이것을 언급합니다. RenkuBASIC은 줄 번호와 GOTO
프로그래밍을 불필요하게 만드는 현대적인 구조적 프로그래밍을 지원합니다. `restore`
명령을 다른 방법으로 사용하는 방법을 알 수 있다면 레이블을 완전히 제거했을
것입니다.**

### 주석

주석에는 네 가지 형식이 있습니다.

- `rem`(뒤에 공백)은 줄의 나머지 부분을 주석으로 처리합니다. 어디에 나타나든
  마찬가지입니다.
- `//`도 같은 일을 합니다.
- `\#`도 같은 일을 하지만, 줄의 맨 첫 문자일 때만 그렇습니다. 다른 곳에서는 `\#`
  파일 번호입니다.
- `'`은 `\#`처럼 동작하며, 역시 줄의 맨 첫 문자일 때만 주석입니다.

`doc`(또는 `docu`, `documentation`)은 줄을 주석이 아닌 내장 설명서로 표시합니다
([8장](08-System_interactions.html)의 `doc` 참조).

```basic
rem This whole line is a comment
// This one too
' and this
# and this
print "comments do not run" // trailing comment
print "they are for your eyes only" rem trailing comment
```
![주석](../manual-images/1.5.png)

**변수**

변수 이름은 문자, 숫자, 점, 밑줄을 포함할 수 있으며 대소문자를 구분합니다.
`myvariable`, `MyVariable`, `MYVARIABLE`은 세 개의 서로 다른 변수입니다. 여기서
직접 증명해 보겠습니다.

```basic
myvariable = 1: MyVariable = 2 : MYVARIABLE = 3
print myvariable, MyVariable , MYVARIABLE
```
![대소문자 구분](../manual-images/1.4.png)

반면에 `print` 같은 키워드는 대소문자를 구분하지 않습니다. 원하면 `PRINT`나
`Print`를 사용할 수 있습니다. 향후 RenkuBASIC 버전에서 이 이상한 점을 다룰 수
있습니다.

RenkuBASIC에는 두 종류의 변수가 있습니다.

- 숫자 변수: 예를 들어 `count` 또는 `total.price`는 배정밀도 부동 소수점 숫자를
  담으며, 다른 값이 할당될 때까지 0으로 시작합니다. 별도의 정수 변수는 없습니다.
  정수는 소수점 뒤에 아무것도 없는 숫자일 뿐이며, 큰 정수는 다른 double처럼
  정밀도를 잃습니다.
- 문자열 변수: 이름이 `$`로 끝나며, 예를 들어 `name$` 또는 `line$`는 텍스트를
  담고 빈 문자열로 시작합니다.
- 이 설명서의 대부분에서는 `a`와 `a$` 같은 한 글자 변수 이름을 사용합니다. 하지만
  아래에서 보듯이 훨씬 긴 이름을 사용할 수 있습니다. 다만 너무 길어지면 쓰면서
  철자 오류를 내기 쉬우니 주의하십시오!

```basic
count = 3
count = count + 1
name$ = "Renku"
print name$, " ", count
```
일반 변수에는 선언이 없습니다. 할당하면 변수가 만들어집니다. 배열은 예외이며 `dim`으로
크기를 지정해야 합니다 ([5장](05-Arrays.html) 참조). 문자열과 숫자는 암시적으로
섞이지 않습니다. 변환에는 `str$()`와 `val()`을 사용하십시오 ([3장](03-Strings.html)
참조).

그런데 변수를 처음 사용할 때 명시적으로 선언하는 것은 좋은 프로그래밍 습관입니다.

## 식과 조건

식과 조건에는 차이가 없습니다. 비교는 참이면 1, 거짓이면 0을 만들 뿐입니다. 따라서
조건을 변수에 저장하고 `if`에 아무 숫자나 사용할 수 있습니다.

```basic
a = 5
ok = a > 3 and a < 10
if (ok) print "in range"
```
`and`와 `or`은 결과가 알려지는 즉시 평가를 멈추므로, `a`가 0일 때도
`if (a <> 0 and 10/a > 2)`는 안전합니다. `not`은 조건을 뒤집습니다. 전체 제어 구조
집합은 [4장](04-Loops_and-conditions.html)을 참조하십시오.

## 숫자 및 문자열 리터럴

숫자는 10진수(`42`, `\-1.5`), `0x`가 붙은 16진수(`0xFF`), 또는 `0b`가 붙은 2진수
(`0b1010`)로 씁니다. 문자열은 큰따옴표로 묶습니다. 백슬래시는 문자열 안에서
이스케이프 시퀀스를 시작합니다.

```basic
print "a tab:\there"
print "a quote: \" and a backslash: \\"
print 0xFF, 0b1010
```
전체 이스케이프 시퀀스 목록은 [16장](16-Miscellaneous.html#escape-sequences)에
있습니다.

## 오류

런타임 오류는 메시지를 인쇄하고 프로그램을 중지합니다. `error`로 직접 오류를 발생시킬
수 있습니다 ([8장](08-System_interactions.html) 참조). `exit`는 프로그램을 정상적으로
끝내며, 선택적으로 종료 코드를 지정할 수 있습니다.

```basic
print "before"
error "something went wrong"
print "never reached"
```
## 프로그램 종료

`exit n`은 n으로 종료합니다. 정상 종료에는 `exit 0`을 사용하십시오.

처리되지 않은 오류(구문 오류, 없는 파일, 0으로 나누기 같은 런타임 오류)는 메시지를
인쇄하고 0이 아닌 값으로 종료합니다. 인터프리터 자체의 오류는 일반적인 실패가 아니라
문제가 있는 문이나 없는 항목의 이름을 알려 줍니다.

**다음에 읽을 곳**

[2장](02-Numbers.html)은 숫자와 산술을, [3장](03-Strings.html)은 문자열을,
[4장](04-Loops_and-conditions.html)은 제어 구조와 서브루틴을 다룹니다. 그래픽 장은
[9장](09-Alerts_and_filepanels.html)부터 시작합니다.

--------------------

[색인으로 돌아가기](./index.html)
