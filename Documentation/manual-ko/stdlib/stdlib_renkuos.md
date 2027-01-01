# RenkuOS 관련 서브루틴

**기본 RenkuOS 설치에 함께 제공되는 유틸리티를 사용합니다.**

이것은 RenkuOS 릴리스마다 다르며, 그 변화에 맞게 루틴이 `stdlib_renkuos`와
`stdlib_repo` 사이를 옮겨질 수 있습니다. 또한 이 라이브러리와 `stdlib_core` 사이에는 일부
겹치는 부분이 있습니다. 이 루틴들은 더 GUI 관련이며 RenkuOS 전용이고, `stdlib_core`는 더
시스템 관련입니다. 그래도 상황은 유동적이며 RenkuBASIC 개발 초기에는 루틴이 두
라이브러리 사이를 옮겨 다닐 수 있습니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_core`
`import stdlib_renkuos`

------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------
DOCU ## 속성

### AddAttr()

파일에 확장 속성을 추가합니다.

문자열 속성에만 동작합니다. 다른 종류의 속성을 추가하려면 이 서브루틴을 개작해야
합니다.

**사용법**: `AddAttr (attr$,value$, file$)`

### ListAttr$()

파일의 모든 속성을 하나의 LF로 구분된 문자열로 가져옵니다.

**사용법**: `ListAttr$(File$)`

### RmAttr()

파일에서 확장 속성을 제거합니다.

문자열 속성에만 동작합니다. 다른 종류의 속성을 제거하려면 이 서브루틴을 개작해야
합니다.

**사용법**: `RmAttr (attr$, file$)`

## BePDF

### OpenBePDF(), OPENBEPDF(), openbepdf()

이 함수는 폐기되었습니다.
대신 내장 명령 PDF를 사용하십시오.

### OpenBePDFWithFile(a$)

이 함수는 폐기되었습니다.
대신 내장 명령 PDF를 사용하십시오.

## Depot

그래픽 앱과 명령줄 유틸리티 모두에서 RenkuOS 패키지 시스템에 접근합니다.

### InstallPackage()

모든 의존성과 함께 특정 패키지를 설치합니다.

**사용법**: `InstallPackage(pkgname$)`

### OpenRenkuOSDepot()

RenkuOSDepot 그래픽 응용 프로그램을 엽니다.

**사용법**: `OpenRenkuOSDepot()`


### OpenSoftwareUpdater()

SoftwareUpdater 그래픽 응용 프로그램을 엽니다.

**사용법**: `OpenSoftwareUpdater()`

### UpdatePackages()

전체 시스템을 그래픽 없이 업데이트합니다.

**사용법**: UpdatePackages()

## Desklink

### DesklinkAdd()

프로그램이나 파일의 링크를 Deskbar 트레이에 임시로 추가합니다.

링크는 컴퓨터를 재부팅하거나 `DesklinkRemove()`로 제거할 때까지 Deskbar 트레이에
남습니다.

**사용법**: `DesklinkAdd(filename$)`

- `filename$`: Deskbar에 놓을 파일 또는 프로그램의 전체 경로

**예제**: `DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

### DesklinkRemove()

Deskbar 트레이 항목을 제거합니다.

**사용법**: DesklinkRemove(text$)

항목 이름이 `text$`에 해당하는 Deskbar 트레이 항목을 제거합니다. 여기에 전체 경로를 주지
마십시오.

위의 예를 사용했다면

`DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

다음으로 그 항목을 제거할 수 있습니다.

`DesklinkRemove("TODO")`

Terminal에서 `desklink --list`를 실행하면 현재 항목 목록을 볼 수 있습니다.

## Expander

## OpenExpander()

이 함수는 폐기되었습니다.
대신 내장 명령 EXPANDER를 사용하십시오.

## OpenExpanderWithFile(a$)

이 함수는 폐기되었습니다.
대신 내장 명령 EXPANDER를 사용하십시오.

## Icon-O-Matic

### OpenIconOMatic()

Icon-O-Matic 벡터 그리기 프로그램을 엽니다.

### OpenIconOMaticWithFile(a$)

파일을 불러와 Icon-O-Matic 벡터 그리기 프로그램을 엽니다.

## Nano

## OpenNano()

이 함수는 폐기되었습니다.
대신 내장 명령 NANO를 사용하십시오.

## OpenNanoNewTerm()

이 함수는 폐기되었습니다.
대신 내장 명령 NANO를 사용하십시오.

## OpenNanoWithFile(a$)

이 함수는 폐기되었습니다.
대신 내장 명령 NANO를 사용하십시오.

## OpenNanoNewTermWithFile(a$)

이 함수는 폐기되었습니다.
대신 내장 명령 NANO를 사용하십시오.

## Notify()

이 함수는 폐기되었습니다.
대신 내장 명령 NOTIFY를 사용하십시오.

## Pe

### OpenPe()

이 함수는 폐기되었습니다.
대신 내장 명령 LPE를 사용하십시오.

### OpenPeWithFile(a$)

이 함수는 폐기되었습니다.
대신 내장 명령 LPE를 사용하십시오.

## PlayAudio

### PlayAudio()

MediaPlayer가 다룰 수 있는 오디오 파일을 재생합니다.

끝날 때까지 프로그램이 멈춥니다.

**사용법**: PlayAudio (File$)

### PlayAudioAnd()

MediaPlayer가 다룰 수 있는 오디오 파일을 별도 프로세스에서 재생하므로 프로그램의 나머지
부분이 계속 실행됩니다.

프로그램의 작은 삐 소리와 자명종 소리에 가장 적합합니다.

**사용법**: PlayAudioAnd (File$)

## ScreenBlanker()

이 함수는 폐기되었습니다.
대신 내장 명령 SCREENBLANKER를 사용하십시오.

## Screenshot

스크린샷을 다루는 루틴

## ScreenshotToClipboard()

이 함수는 폐기되었습니다.
대신 내장 명령 SCREENSHOT을 사용하십시오.

## ScreenshotToDisk()

이 함수는 폐기되었습니다.
대신 내장 명령 SCREENSHOT을 사용하십시오.

## SetVolume()

시스템 소리 수준을 조정하거나 음소거합니다.

**사용법**: `SetVolume(vol$)`

vol$은 다음 중 하나입니다.

- `m`: 음소거
- `u`: 음소거 해제
- `t`: 음소거 전환
- `i`: 3dB 높임
- `d`: 3dB 낮춤

**예제:** `SetVolume ("m")`

## StyledEdit

### OpenStyledEdit()

이 함수는 폐기되었습니다.
대신 내장 명령 STYLEDEDIT을 사용하십시오.

### OpenStyledEditWithFile(f$)

이 함수는 폐기되었습니다.
대신 내장 명령 STYLEDEDIT을 사용하십시오.


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
