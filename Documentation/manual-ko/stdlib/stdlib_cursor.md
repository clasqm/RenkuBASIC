# 커서 관련 서브루틴

**커서를 조작합니다.**

이 서브루틴은 *tput* 유틸리티가 필요합니다. 이는 `ncurses` 패키지의 일부이며 기본
RenkuOS 설치에 이미 있을 것입니다.

물론 PRINT AT으로도 할 수 있습니다. 이쪽이 더 쉽습니다. `tput`은 왼쪽 위 모서리가
0,0부터 세기 시작한다는 점을 기억하십시오.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.

`import stdlib_cursor`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------

## CursorBottom()

커서를 왼쪽 아래로 옮깁니다.

**사용법**: `CursorBottom()`

## CursorDown()

커서를 x행 아래로 옮깁니다.

**사용법**: `CursorDown(rows)`
## CursorDownOne()

커서를 1행 아래로 옮깁니다.

**사용법**: `CursorDownOne()`

## CursorHide()

커서를 숨깁니다.

**사용법**: `CursorHide()`

## CursorHome()

커서를 왼쪽 위(0,0)로 옮깁니다.

**사용법**: `CursorHome()`

## CursorLeft()

커서를 x열 왼쪽으로 옮깁니다.

**사용법**: `CursorLeft(columns)`

## CursorLeftOne()

커서를 1열 왼쪽으로 옮깁니다.

**사용법**: `CursorLeftOne()`

## CursorRestore()

커서 위치를 복원합니다. `CursorSave()` 뒤에만 유용합니다.

이 위치는 한 곳에만 저장되므로 이를 사용하는 다른 프로그램이 있으면 결과를 예측할 수
없습니다.

**사용법**: `CursorRestore()`

## CursorRight()

커서를 x열 오른쪽으로 옮깁니다.

**사용법**: `CursorRight(columns)`

## CursorRightOne()

커서를 1열 오른쪽으로 옮깁니다.

**사용법**: `CursorRightOne()`

## CursorSave()

커서 위치를 저장합니다. 그런 다음 `CursorRestore`로 되돌리십시오.

이 위치는 한 곳에만 저장되므로 이를 사용하는 다른 프로그램이 있으면 결과를 예측할 수
없습니다.

**사용법**: `CursorSave()`

## CursorShow()

커서를 표시합니다.

**사용법**: `CursorShow()`

## CursorToColZero()

커서를 0열(맨 왼쪽)로 옮깁니다.

**사용법:** `CursorToColZero()`

## CursorToLineZero()

커서를 0행(맨 위)으로 옮깁니다.

**사용법:** `CursorToLineZero()`

## CursorToMiddle()

커서를 Terminal의 가운데로 옮깁니다.

**사용법**: `CursorToMiddle()`

## CursorTop()

`CursorHome()`의 동의어입니다.

커서를 왼쪽 위(0,0)로 옮깁니다.

**사용법**: `CursorTop()`

## CursorToXY()

커서를 위치 x, y(열, 행)로 옮깁니다.

다른 많은 BASIC과 tput 자체가 (행, 열)을 고집하더라도 이것이 올바른 순서입니다.

**사용법**: `CursorToXY(col, row)`

## CursorUp()

커서를 x행 위로 옮깁니다.

**사용법**: `CursorUp(rows)`
## CursorUpOne()

커서를 1행 위로 옮깁니다.

**사용법**: `CursorUpOne()`


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
