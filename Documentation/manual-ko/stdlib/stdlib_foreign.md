# 외부 서브루틴

**RenkuBASIC 코드 안에서 외부 프로그램을 사용합니다.**

이 서브루틴은 기본 RenkuOS 설치에 함께 제공되지 않고 RenkuOSPorts 저장소에서 설치할 수
없으며, 외부 웹 사이트에서 다운로드하고 어쩌면 컴파일해야 하는 유틸리티, **또는**
RenkuBASIC에 함께 제공되는 유틸리티를 사용합니다. 모든 루틴의 안내가 뒤따릅니다.

사용자에게 필요한 유틸리티가 있는지 직접 확인해야 합니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.

`import stdlib_foreign`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------
## Banner()

큰 텍스트를 표시합니다.

`figlet`과 `toilet`의 더 간단한 대안이며, 함께 제공되는 유틸리티 `stdlib_banner`를
사용합니다. 원본 소스 코드는 [여기](https://github.com/UffeJakobsen/sysvbanner)에
있습니다. 원래 라이선스가 적용됩니다.

프로그램을 배포하면 이 실행 파일도 함께 배포해야 합니다.

**사용법**: Banner (text$)

## ButtonBox()

버튼 열이 있는 창을 만듭니다.

GTK3 창에 버튼을 동적으로 만들고 표시하며, 각 버튼은 누르면 명령을 실행합니다.

**사용법**: `ButtonBox(label$, buttons$)`

+ `label$`: 노란 탭의 텍스트입니다. 공백을 허용합니다.
+ `buttons$`: 버튼 제목과 명령이 번갈아 나오며 공백으로 구분된 문자열입니다.

**예제**

```
import stdlib_foreign
ButtonBox("This is a test", "Editor StyledEdit Browser WebPositive Updater SoftwareUpdater")
```

![](imgs/foreign_buttonbox.png)

`ButtonBox()`는 `sgt` 유틸리티를 사용합니다.
[여기](https://sourceforge.net/projects/misc-RenkuOS-utilities-and-ports/files/sgt/)에서
다운로드할 수 있고 소스 코드는 [여기](https://github.com/ngpaladi/simple-gtk-tools)에
있습니다. 원래 라이선스가 적용됩니다.

`ButtonBox()`는 Terminal에 오류 메시지를 *출력합니다*. 이는 프로그램의 잘못이 아니라
RenkuOS의 GTK 구현의 잘못입니다. 이 유틸리티를 호출한 뒤 화면을 다시 그리십시오!

## Rain()

터미널 화면 보호기입니다.

**사용법**: `Rain()`

q를 눌러 화면 보호기를 종료하십시오.

Rain은 함께 제공되는 유틸리티 `stdlib_rain`을 사용합니다. 원본 소스 코드는
[여기](https://github.com/nkleemann/ascii-rain)에 있습니다. 프로그램을 배포하면 이
실행 파일도 함께 배포해야 합니다.

## Suck()

Suck은 모든 것을 화면 가운데로 "빨아들여" Terminal 화면을 재미있게 지웁니다. CLS 명령의
대안입니다.

Suck은 함께 제공되는 유틸리티 `stdlib_suck`을 사용합니다. 원본 소스 코드는
[여기](http://mama.indstate.edu/users/ice/progs.html)에 있습니다. 프로그램을 배포하면 이
실행 파일도 함께 배포해야 합니다.

**사용법**: `Suck()`


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
