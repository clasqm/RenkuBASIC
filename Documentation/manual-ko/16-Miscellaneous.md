# 16\. 기타

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------

## 이스케이프 시퀀스

문자열 리터럴 안에서 백슬래시는 특수 문자를 시작합니다. 이 시퀀스는 프로그램을 읽을
때 바뀌므로 `len("\n")`은 1입니다.


|시퀀스|문자                                    |
|---|---|
|`\n`   |새 줄                                   |
|`\t`   |탭                                      |
|`\v`   |세로 탭                                 |
|`\b`   |백스페이스                              |
|`\r`   |캐리지 리턴                             |
|`\f`   |폼 피드                                 |
|`\a`   |벨                                      |
|`\\`   |백슬래시                                |
|`\'`   |작은따옴표                              |
|`\"`   |큰따옴표                                |
|`\xHEX`|16진수 코드 HEX의 문자                  |

```basic
print "two\nlines"
print "a\ttab"
print "\x41 is A"
```
`\`가 이스케이프 문자이므로 경로의 백슬래시는 두 번 써야 합니다. RenkuOS 경로는 `/`를
사용하므로 주로 경로가 아닌 텍스트에서 문제가 됩니다.

`input`이나 `line input`으로 읽은 입력은 이스케이프 시퀀스의 영향을 받지 않습니다.
리터럴 문자열만 영향을 받습니다.

![escapes](../manual-images/16.0.png)

## 구분자와 주석

`:`는 한 줄의 문을 구분합니다.

```basic
a = 1 : b = 2 : print a + b
```
주석 형식은 네 가지입니다. `rem`과 `//`는 줄 어디에나 쓸 수 있고, `\#`과 `'`은 줄의
맨 첫 문자일 때만 주석입니다. 다른 위치의 `\#`은 파일 번호이거나 구문 오류이고, 다른
위치의 `'`은 그 줄을 구문 오류로 만듭니다.

```basic
# a whole-line comment
' and a second one
rem another one
print "code" // and a trailing comment
```
`doc`(또는 `docu`, `documentation`)은 컴파일러가 따로 모으는 주석이므로 설명서가
프로그램 안에 있을 수 있습니다. [8장](08-System_interactions.html#embedded-documentation)을
참조하십시오.

## 프로그램 실행 중 코드 생성

RenkuBASIC은 파일에 없던 코드를 컴파일하고 실행할 수 있습니다. 코드가 사용자로부터
올 때 유용합니다.

### compile

`compile(code$)`는 코드 조각을 컴파일하여 실행 중인 프로그램의 일부로 만듭니다.
컴파일된 서브루틴은 프로그램이 끝날 때까지 남으며, 제거할 방법은 없습니다.

```basic
compile("sub double(n):return n*2:end sub")
print double(21)
```
### execute와 execute$

`execute(name$, args...)`는 이름이 문자열에 있는 숫자 서브루틴을 호출하고,
`execute$()`는 문자열 서브루틴에 같은 일을 합니다. 프로그램을 작성할 때 이름을 알지
못하는 서브루틴(예를 들어 방금 `compile()`로 만든 것)을 호출하는 유일한 방법입니다.

```basic
compile("sub addit(a,b):return a+b:end sub")
print execute("addit", 2, 3)
print execute$("greet$", "Renku")
sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
거의 항상 서브루틴 이름을 직접 쓰십시오. 이름이 데이터일 때 `execute`를 사용하십시오.

## nano

`nano file$`는 현재 Terminal 창의 nano 텍스트 편집기에서 `file$`을 엽니다. 인수 없이
`nano`를 호출하면 파일 없이 편집기를 시작합니다. 프로그램에 Terminal 창이 없으면(GUI
프로그램) 새 Terminal 창이 열립니다. `nano`는 성공하면 0, 실패하면 1을 반환하며,
`x = nano`도 유효합니다.

```basic
x = nano "notes.txt"
if (x <> 0) print "nano did not start"
```

## expander

`expander file$`는 RenkuOS 압축 도구인 Expander(`/boot/system/apps/Expander`)에서
`file$`을 엽니다. 인수 없이는 파일 없이 Expander를 엽니다. `expander`는 성공하면 0,
실패하면 1을 반환하며, `x = expander`도 유효합니다.

```basic
x = expander "archive.zip"
```

## screenblanker

`screenblanker`는 현재 RenkuOS 화면 보호기를 즉시 활성화합니다. Terminal뿐 아니라 전체
화면에서 동작하며, 화면 보호기가 제어를 돌려주기까지 잠시 걸릴 수 있습니다.
`screenblanker`는 성공하면 0, 실패하면 1을 반환하며, `x = screenblanker`도 유효합니다.

```basic
x = screenblanker
if (x <> 0) print "could not start the screen saver"
```

## screenshot destination$

`screenshot destination$`는 전체 화면의 스크린샷을 찍어 PNG 파일로 저장합니다.
키워드는 성공하면 0, 실패하면 1을 반환하며, `screenshot destination$`와
`x = screenshot destination$` 모두 유효합니다.

- `destination$`이 `"clipboard"`이면 스크린샷이 PNG 형식으로 시스템 클립보드에
  들어갑니다.
- `destination$`이 파일 경로이면 그 파일에 스크린샷을 저장합니다. 형식은 항상 PNG이며,
  다른 확장자는 제거되고 필요하면 `.png`가 붙습니다.
- `destination$`이 비어 있으면 파일 패널이 열립니다. 데스크톱 디렉터리에서 시작하고
  `screenshot.png`라는 이름을 제안합니다.

```basic
x = screenshot tempdir$ + "/desktop.png"
if (x <> 0) print "screenshot failed"
screenshot "clipboard"
```

[15장](15-Media_handling.html#screenshot)의 `screenshot x1, y1 to x2, y2, bitmap$`
명령은 대신 데스크톱의 일부를 비트맵 변수에 복사합니다.

## stylededit

`stylededit file$`는 StyledEdit(`/boot/system/apps/StyledEdit`)에서 `file$`을
엽니다. 인수 없이 `stylededit`를 호출하면 파일 없이 StyledEdit를 엽니다. `file$`에
대한 파일 유형 검사는 하지 않습니다. StyledEdit은 외부 프로그램으로 시작하며 제어와
포커스가 RenkuBASIC 프로그램으로 돌아옵니다. `stylededit`은 성공하면 0, 실패하면 1을
반환하며, `x = stylededit`도 유효합니다.

```basic
x = stylededit "notes.txt"
```

## lpe

`lpe file$`는 Pe 텍스트 편집기(`/boot/system/apps/Pe/Pe`)에서 `file$`을 엽니다.
인수 없이 `lpe`를 호출하면 파일 없이 Pe를 엽니다. `file$`에 대한 파일 유형 검사는 하지
않습니다. Pe는 외부 프로그램으로 시작하며 제어와 포커스가 RenkuBASIC 프로그램으로
돌아옵니다. `lpe`는 성공하면 0, 실패하면 1을 반환하며, `x = lpe`도 유효합니다.

```basic
x = lpe "notes.txt"
```

## pdf

`pdf file$`는 시스템 기본 PDF 뷰어에서 `file$`을 엽니다. 인수 없이 `pdf`를 호출하면
파일 없이 뷰어를 엽니다. `file$`에 대한 파일 유형 검사는 하지 않습니다. 뷰어는 외부
프로그램으로 시작하며 제어와 포커스가 RenkuBASIC 프로그램으로 돌아옵니다. `pdf`는
성공하면 0, 실패하면 1을 반환합니다. PDF 파일에 기본 응용 프로그램이 정의되어 있지
않을 때도 1을 반환하며, `x = pdf`도 유효합니다.

```basic
x = pdf "manual.pdf"
```

## html

`html file$`은 시스템 기본 `text/html` 뷰어에서 `file$`을 엽니다. URL을 여는 응용
프로그램이 아니라 HTML 파일을 열도록 설정된 응용 프로그램입니다. 인수 없이 `html`을
호출하면 파일 없이 뷰어를 엽니다. `file$`에 대한 파일 유형 검사는 하지 않습니다.
뷰어는 외부 프로그램으로 시작하며 제어와 포커스가 RenkuBASIC 프로그램으로 돌아옵니다.
`html`은 성공하면 0, 실패하면 1을 반환합니다. HTML 파일에 기본 응용 프로그램이 정의되어
있지 않을 때도 1을 반환하며, `x = html`도 유효합니다.

```basic
x = html "page.html"
```

아래 문서 명령은 고정된 목록에서 프로그램을 찾습니다. 선호 프로그램이 있으면 그것을
사용합니다. 없으면 fallback1, 그다음 fallback2 순으로 시도합니다.
`renkubasic --fallbacks`를 실행하면 모든 문서 명령과 선호 및 대체 프로그램 목록을 인쇄합니다.

## docx

`docx file$`는 목록에서 처음으로 존재하는 프로그램에서 `file$`을 엽니다.

1. 선호: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Ixel`

인수 없이 `docx`를 호출하면 파일 없이 프로그램을 엽니다. `file$`에 대한 파일 유형
검사는 하지 않습니다. 프로그램은 외부 프로그램으로 시작하며 제어와 포커스가
RenkuBASIC 프로그램으로 돌아옵니다. `docx`는 성공하면 0, 실패하면 1을 반환합니다.
목록에 존재하는 프로그램이 없을 때도 1을 반환하며, `x = docx`도 유효합니다.

```basic
x = docx "report.docx"
```

## xlsx

`xlsx file$`는 목록에서 처음으로 존재하는 프로그램에서 `file$`을 엽니다.

1. 선호: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

인수 없이 `xlsx`를 호출하면 파일 없이 프로그램을 엽니다. `file$`에 대한 파일 유형
검사는 하지 않습니다. 프로그램은 외부 프로그램으로 시작하며 제어와 포커스가
RenkuBASIC 프로그램으로 돌아옵니다. `xlsx`는 성공하면 0, 실패하면 1을 반환합니다.
목록에 존재하는 프로그램이 없을 때도 1을 반환하며, `x = xlsx`도 유효합니다.

```basic
x = xlsx "sheet.xlsx"
```

## pptx

`pptx file$`는 목록에서 처음으로 존재하는 프로그램에서 `file$`을 엽니다.

1. 선호: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

인수 없이 `pptx`를 호출하면 파일 없이 프로그램을 엽니다. `file$`에 대한 파일 유형
검사는 하지 않습니다. 프로그램은 외부 프로그램으로 시작하며 제어와 포커스가
RenkuBASIC 프로그램으로 돌아옵니다. `pptx`는 성공하면 0, 실패하면 1을 반환합니다.
목록에 존재하는 프로그램이 없을 때도 1을 반환하며, `x = pptx`도 유효합니다.

```basic
x = pptx "slides.pptx"
```

## odt

`odt file$`는 목록에서 처음으로 존재하는 프로그램에서 `file$`을 엽니다.

1. 선호: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Zwriter`

인수 없이 `odt`를 호출하면 파일 없이 프로그램을 엽니다. `file$`에 대한 파일 유형
검사는 하지 않습니다. 프로그램은 외부 프로그램으로 시작하며 제어와 포커스가
RenkuBASIC 프로그램으로 돌아옵니다. `odt`는 성공하면 0, 실패하면 1을 반환합니다.
목록에 존재하는 프로그램이 없을 때도 1을 반환하며, `x = odt`도 유효합니다.

```basic
x = odt "document.odt"
```

## ods

`ods file$`는 목록에서 처음으로 존재하는 프로그램에서 `file$`을 엽니다.

1. 선호: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

인수 없이 `ods`를 호출하면 파일 없이 프로그램을 엽니다. `file$`에 대한 파일 유형
검사는 하지 않습니다. 프로그램은 외부 프로그램으로 시작하며 제어와 포커스가
RenkuBASIC 프로그램으로 돌아옵니다. `ods`는 성공하면 0, 실패하면 1을 반환합니다.
목록에 존재하는 프로그램이 없을 때도 1을 반환하며, `x = ods`도 유효합니다.

```basic
x = ods "sheet.ods"
```

## odp

`odp file$`는 목록에서 처음으로 존재하는 프로그램에서 `file$`을 엽니다.

1. 선호: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

인수 없이 `odp`를 호출하면 파일 없이 프로그램을 엽니다. `file$`에 대한 파일 유형
검사는 하지 않습니다. 프로그램은 외부 프로그램으로 시작하며 제어와 포커스가
RenkuBASIC 프로그램으로 돌아옵니다. `odp`는 성공하면 0, 실패하면 1을 반환합니다.
목록에 존재하는 프로그램이 없을 때도 1을 반환하며, `x = odp`도 유효합니다.

```basic
x = odp "slides.odp"
```

## odg

`odg file$`는 목록에서 처음으로 존재하는 프로그램에서 `file$`을 엽니다.

1. 선호: `/boot/system/apps/LibreOffice/LibreOffice Draw`
2. fallback1: `/boot/system/apps/Calligra/Karbon`

인수 없이 `odg`를 호출하면 파일 없이 프로그램을 엽니다. `file$`에 대한 파일 유형
검사는 하지 않습니다. 프로그램은 외부 프로그램으로 시작하며 제어와 포커스가
RenkuBASIC 프로그램으로 돌아옵니다. `odg`는 성공하면 0, 실패하면 1을 반환합니다.
목록에 존재하는 프로그램이 없을 때도 1을 반환하며, `x = odg`도 유효합니다.

```basic
x = odg "drawing.odg"
```

## xcf

`xcf file$`는 GIMP에서 `file$`을 엽니다. 인수 없이 `xcf`를 호출하면 파일 없이 GIMP를
엽니다. `file$`에 대한 파일 유형 검사는 하지 않습니다. GIMP는 외부 프로그램으로
시작하며 제어와 포커스가 RenkuBASIC 프로그램으로 돌아옵니다. `xcf`는 성공하면 0,
실패하면 1을 반환합니다. `gimp`를 시작할 수 없을 때도 1을 반환하며, `x = xcf`도
유효합니다.

```basic
x = xcf "image.xcf"
```

## psd

`psd file$`는 GIMP에서 `file$`을 엽니다. 인수 없이 `psd`를 호출하면 파일 없이 GIMP를
엽니다. `file$`에 대한 파일 유형 검사는 하지 않습니다. GIMP는 외부 프로그램으로
시작하며 제어와 포커스가 RenkuBASIC 프로그램으로 돌아옵니다. `psd`는 성공하면 0,
실패하면 1을 반환합니다. `gimp`를 시작할 수 없을 때도 1을 반환하며, `x = psd`도
유효합니다.

```basic
x = psd "image.psd"
```

## 예약어

모든 명령과 함수 이름은 키워드이므로 변수 이름으로 쓸 수 없습니다. 전체 목록은
[부록 A](Appendix-A.html)에 있습니다. 가장 걸리기 쉬운 이름은 `to`, `at`, `color`,
`count`, `text`, `line`, `set`, `get`, `send`, `save`, `new`, `add`, `remove`, `sort`,
`select`, `expand`, `collapse`, `scale`이며, 컴파일러가 변수로 거부하기 전까지는
평범한 단어처럼 보입니다.

`$`로 끝나는 함수 이름은 숫자 함수와 다릅니다. `get`과 `get$`는 서로 다른 함수이며,
`getter$`는 키워드가 아니므로 변수 이름으로 쓸 수 있습니다.

변수처럼 보이지만 예약된 식별자도 있습니다. `argument`, `debug`, `fatal`,
`infolevel`, `library`, `main`, `note`, `os`, `screen`, `screenheight`,
`screenwidth`, `version`, `warning`, 그리고 `inkey$`와 `keyboard message$()`가
반환하는 키 이름인 `up`, `down`, `left`, `right`, `home`, `end`, `ins`, `del`, `esc`,
`enter`, `backspace`, `tab`, `scrnup`, `scrndown`, `f1`부터 `f24`까지입니다.

## 여러 가지

- `to`는 `for` 루프의 상한이자 그리기 명령에서 두 점 사이의 구분자입니다.
  `draw line 10,10 to 100,100, "Main"`.
- `print` 끝의 `;`는 줄바꿈을 억제하고, `,`는 다음 탭 위치로 이동합니다.
- 메뉴 또는 팝업 메뉴 항목의 유일한 인수로서 `\--`는 구분선입니다.
- 프로그램은 `\#!/boot/system/bin/renkubasic` 셔뱅 줄로 시작하여 Terminal에서 직접 실행될
  수 있습니다. `\#`은 첫 문자여야 합니다.

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
