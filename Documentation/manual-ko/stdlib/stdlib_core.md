# 핵심 서브루틴

**시스템 관련 서브루틴**

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_core`

이 라이브러리와 `stdlib_renkuos` 사이에는 일부 겹치는 부분이 있습니다. 이 루틴들은 더
시스템 관련이 있고, `stdlib_renkuos`는 더 GUI 관련이며 RenkuOS 전용입니다. 그래도 상황은
유동적이며 RenkuBASIC 개발 초기에는 루틴이 두 라이브러리 사이를 옮겨 다닐 수 있습니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_core`

----------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------
## BrightnessDown()

화면 밝기를 10% 줄입니다.

**사용법**: `BrightnessDown()`

## BrightnessMid()

화면 밝기를 50%로 설정합니다.

**사용법**: `BrightnessMid()`

## BrightnessUp()

화면 밝기를 10% 높입니다.

**사용법**: `BrightnessUp()`

## CatTextfile$()

텍스트 파일의 내용을 가져와 변수에 할당합니다.

파일을 OPEN하고 한 줄씩 읽은 다음 CLOSE하는 것의 대안입니다.

**사용법**: a$ = `CatTextfile$(filename$)`

## ClearKeyboard()
실수로 키를 누르는 것을 막기 위해 키보드 버퍼를 비웁니다.
Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

**사용법**: `ClearKeyboard()`

CLEAR SCREEN이 필요합니다.

## DateISO$()

RenkuOS `date` 명령의 출력을 ISO8601 형식으로 반환합니다. 이는 RenkuBASIC의 기본
형식과 다릅니다.

이것은 **하드웨어 시계**의 시간을 반환한다는 점을 기억하십시오. 시계가 현지 시간이 아니라
GMT/UTC로 설정되어 있으면 그 시간을 얻게 됩니다.

**사용법:** a$ = DateISO$()

**예제**

```
import stdlib_core: clear screen
print date$
print DatePosix$()
print DateISO$()
inkey$
```

![](imgs/core_date.png)

## GetKey$()

INKEY$ 대안
INKEY$는 현재 RenkuBASIC 버전에서 동작하지 않습니다. 현재 ncurses와 yab 코드 사이에 일부
비호환이 있습니다. 조사가 계속되고 있지만 해결될 때까지 대신 이것을 사용할 수 있습니다.
감지 가능한 키는 다음과 같습니다.
ABCDEFGHIJKLMNOPQRSTUVWXYZDOCU abcdefghijklmnopqrstuvwxyz
1234567890 ~`!@#$%^&*()_+{}[]|\:\";'<>,.?/
f1 .. f12 (일부 키보드에서는 Fn 키가 필요할 수 있음)
esc tab scrndown (PgDown) scrnup (PgUp) enter

**사용법**: `a$ = GetKey$(timeout)`

## GetLanguage$()

이 함수는 폐기되었습니다.
대신 내장 함수 LANGUAGE$를 사용하십시오.

## DatePosix$(), DATEPOSIX$(), dateposix$()

RenkuBASIC의 기본 형식과 다른 형식인 RenkuOS `date` 명령의 기본 출력을 반환합니다.

**사용법:** a$ = DatePosix$()

**예제:** 위의 `DateISO$()`를 참조하십시오.

## FindTempDir$()

이 함수는 폐기되었습니다.
대신 내장 상수 TEMPDIR$를 사용하십시오.

## FreeFile()

이 함수는 폐기되었습니다.
대신 내장 함수 FREEFILE을 사용하십시오.

## InCount()

문자열 안에서 부분 문자열이 발견된 횟수를 반환합니다.

`INSTR()`은 부분 문자열을 찾을 수 있는지(그리고 어디에 있는지) 알려 주고,
`InCount`는 그것이 얼마나 자주 발견되는지 알려 줍니다.

**사용법**: `a = InCount(Searchthis$, LookForThis$)`

**예제**: `print InCount("abracadabra", "bra")`

Matthew R. Usner의 QuickBASIC 루틴에서 개작/차용했습니다.

## InTerminal()

프로그램이 Terminal에서 실행 중인지 판단합니다.

**사용법**: `a = InTerminal()`

Terminal에서 실행 중이면 1, 아니면 0을 반환합니다.

프로그램이 터미널에서 실행 중인지 확인하려면 `CLEAR SCREEN` **전에** 사용하십시오.
헤드리스로 실행 중이면 `CLEAR SCREEN`이 프로그램을 충돌시킵니다.

## KillProgram()

우리 목적으로는 MediaPlayer나 WebPositive 같은 프로그램 전체와 모든 창을 종료합니다.
기본 kill 명령은 더 정밀하게 다룰 수 있지만 그렇습니다.

**사용법**: `KillProgram(Program$)`

## LaunchMe()

시스템의 프로그램이나 기본 프로그램에서 파일을 엽니다.

(OPEN이라고 부를 수 없습니다. RenkuBASIC이 이미 그 이름을 사용합니다.)

**사용법**: `LaunchMe(pathname$)`

**예제**: `LaunchMe("/boot/system/apps/Otter-Browser/Otter-Browser")`

## LoremIpsum()

자리 표시자 텍스트를 인쇄합니다. 참고: 끝에 LF가 없습니다.

**사용법**: `LoremIpsum()`

## LoremIpsum$()

자리 표시자 텍스트를 문자열 변수에 저장합니다.

**사용법**: `a$ = LoremIpsum$()`

## MkTempDir$()
표준 RenkuOS `mktemp` 유틸리티로 임시 디렉터리를 만들고 이름을 반환합니다.

임시 디렉터리는 /tmp/tmp.XXXXXXXXXX 패턴을 가지며, XXXXXXXXXX는 임의의 영숫자
순서입니다.

**사용법**: `a$ = MkTempDir$()`

## MkTempFile$()
표준 RenkuOS `mktemp` 유틸리티로 임시 파일을 만들고 이름을 반환합니다.

임시 파일은 /tmp/tmp.XXXXXXXXXX 패턴을 가지며, XXXXXXXXXX는 임의의 영숫자
순서입니다.

**사용법**: `a$ = MkTempFile$()`

## MountAllVolumes()

마운트 가능한 모든 볼륨을 읽기/쓰기로 마운트합니다.

**사용법**: `MountAllVolumes()`

## MountVolume()

지정한 볼륨을 읽기/쓰기로 마운트합니다.

**사용법**: `MountVolume(vol$)`

## MountVolumeRO()

지정한 볼륨을 읽기 전용으로 마운트합니다.

**사용법**: `MountVolumeRO(vol$)`

## NetworkIsUp()

Google의 DNS 서버에 핑을 보내 네트워크가 동작하는지 확인합니다.

Google이 다운되면 실패하지만, 그 경우 문명이 붕괴한 것이고 더 큰 문제가 있습니다!
종말을 즐기십시오.

네트워크가 실제로 다운되어 있으면 프로그램이 몇 초 동안 멈출 수 있습니다.

**사용법**: `if NetworkIsUp() do something ...`

네트워크가 동작하면 1, 아니면 0을 반환합니다.
## ReadLink$()

심볼릭 링크의 실제 경로를 알려 줍니다.

**사용법**: `a$ = ReadLink$(link$)`

**예제**

```
import stdlib_core: clear screen
print ReadLink$("/boot/system/lib/libamd.so.2")

Output is: /boot/system/lib/libamd.so.2.4.6
```
## ScreenMode$()

현재 RenkuOS 작업 공간의 화면 속성을 가져옵니다.

**사용법**: `a$ = ScreenMode$()`

**반환값**: 다음 정보가 공백으로 구분된 문자열:

x-dimension y-dimension colourdepth frequency

필요한 부분을 얻으려면 TOKEN 또는 SPLIT을 사용하고, 숫자 값으로 바꾸려면 VAL을
사용하십시오.

## SetType()
파일의 MIME 유형을 설정합니다.

**사용법**: SetType (type$, file$)

## ShutDown()

컴퓨터를 종료하거나 재부팅합니다.

종료/재시작/취소 대화 상자를 보여 줍니다.

**사용법:** `ShutDown()`

## StripLF$()

이 함수는 폐기되었습니다.
대신 내장 함수 CHOMP$()를 사용하십시오.

## SwitchToWorkspace()

지정한 작업 공간으로 전환합니다 (0부터 31까지, 1부터 32가 아님).

**사용법**: `SwitchToWorkspace(space)`

존재하지 않는 작업 공간으로 전환하려 하면 아무 효과가 없습니다.

## SysInfo$()

시스템 정보를 가져옵니다.

`sysinfo` 유틸리티에서 시스템 정보를 하나의 아주 긴 LF로 구분된 문자열로 가져옵니다.

**사용법**: a$ = SysInfo$()

## TermHeight()

`peek("screenheight")`의 대안

특히 Konsole에서 조금 더 안정적입니다.

**사용법**: `a = TermHeight()`

## TermSizeWarning()

Terminal 크기가 너무 작으면 사용자에게 경고합니다.

Terminal 또는 Konsole 창은 아주 우스꽝스러울 만큼 작게 크기를 바꿀 수 있습니다.
RenkuBASIC의 일부 명령(특히 `stdlib_native`의 "box" 명령)은 최소 80×25 Terminal을
전제합니다. 합리적인 기본값이 중요합니다.

이 루틴을 프로그램 앞부분(하지만 `clear screen` 뒤)에서 호출하면 사용자에게 Terminal을
최소 그 크기로 바꾸라고 요청합니다.

**사용법:** `TermSizeWarning()`

**예제:**

```
import stdlib_core: clear screen
TermSizeWarning()
```

## TermWidth()

`peek("screenwidth")`의 대안

특히 Konsole에서 조금 더 안정적입니다.

**사용법**: `a = TermWidth()`

## UnmountVolume()

지정한 볼륨을 마운트 해제합니다.

**사용법**: `UnmountVolume(vol$)`

## Vmstat$()

시스템 정보를 가져옵니다.

`vmstat` 유틸리티에서 시스템 정보를 하나의 긴 LF로 구분된 문자열로 가져오며, 순서는
다음과 같습니다.

- 최대 메모리
- 여유 메모리
- 필요한 메모리
- 블록 캐시 메모리
- 최대 스왑 공간
- 여유 스왑 공간
- 페이지 폴트

**사용법**: a$ = Vmstat$()

## Uname$()

시스템 정보를 가져옵니다.

`uname` 유틸리티에서 시스템 정보를 하나의 긴 문자열로 가져오며, 순서는 다음과
같습니다.

- 커널 이름
- 네트워크 노드 이름
- 커널 릴리스
- 커널 버전
- 기계
- 프로세서
- 운영 체제

제 컴퓨터에서는 이렇게 나옵니다.
`RenkuOS shredder 1 hrev57937+129 Dec 10 2024 21:49 x86_64 x86_64 RenkuOS`

약간 반복적이지만 SPLIT이나 TOKEN으로 실제로 필요한 부분을 꺼낼 수 있습니다.

## WhereAmI$()

이 함수는 폐기되었습니다.
대신 내장 변수 CURRENTDIR$를 사용하십시오.


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
