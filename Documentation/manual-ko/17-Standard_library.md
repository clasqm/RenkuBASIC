# 17\. 표준 라이브러리

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------

## 소개

이것은 RenkuBASIC 표준 라이브러리의 설명서입니다. 이 라이브러리들은 CLI 전용
*yabasic* 방언을 위해 만들어진 이전 *Basenji* 모음에서 변환되었습니다. 그 전에는 일부가
*Basku*로 알려져 있었고 *bas* 방언을 위해 작성되었습니다. 이런 기원의 흔적이 설명서에
남아 있을 수 있습니다.

## 라이브러리:

이 라이브러리들은 모두 작업 중입니다! 예를 들어 `dialog` 유틸리티의 일부 함수만 사용할
수 있다는 것을 알 수 있습니다. 그 루틴들은 이후 버전에서 사라지지 않고, `dialog`의 다른
측면을 탐구하는 새 루틴들이 더해질 것입니다.

여기에서 보는 많은 기능은 나중에 RenkuBASIC 자체에 통합될 것입니다. 실제로 RenkuBASIC
개발의 주요 초점 중 하나는 기능을 표준 라이브러리에서 꺼내 언어 자체의 기능으로 만들고
라이브러리의 동등한 것을 폐기하는 것입니다. 전환 조치에 관한 설명서가 있을 것입니다. 이
과정은 이미 시작되었습니다.

### stdlib_colors.yab: 색상 관련 서브루틴

RenkuBASIC이 쉽게 할 수 있는 것 이상으로 Terminal의 텍스트와 배경 색을 조작하는
서브루틴입니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_colors.html)를 클릭하십시오.

### stdlib_core.yab: 핵심 서브루틴

다른 루틴에서 호출할 수 있는 서브루틴입니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_core.html)를 클릭하십시오.

### stdlib_cursor.yab: 커서 관련 서브루틴

CLI 프로그램에서 커서를 조작합니다.

이 서브루틴은 *tput* 유틸리티가 필요합니다. 이는 `ncurses` 패키지의 일부이며 기본
RenkuOS 설치에 이미 있을 것입니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_cursor.html)를 클릭하십시오.

### stdlib_dialog.yab: 대화 상자 관련 서브루틴

다양한 텍스트 기반 위젯을 표시하고 사용자로부터 정보를 얻습니다.

이 서브루틴은 `dialog` 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지
않으므로 `pkgman install dialog` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로
설정해야 합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_dialog.html)를 클릭하십시오.

### stdlib_figlet.yab: Figlet 관련 서브루틴

텍스트 메시지를 멋진 글꼴로 표시합니다.

이 서브루틴은 `figlet` 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지
않으므로 `pkgman install figlet` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로
설정해야 합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_figlet.html)를 클릭하십시오.

### stdlib_files.yab: 파일 관련 서브루틴

파일 정보를 얻거나 파일을 어떤 방식으로 조작하는 서브루틴입니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_files.html)를 클릭하십시오.

### stdlib_foreign.yab: 외부 서브루틴

yabmm 코드 안에서 외부 프로그램을 사용합니다.

이 서브루틴은 기본 RenkuOS 설치에 함께 제공되지 않고 RenkuOSDepot 저장소에서 설치할 수
없으며, 외부 웹 사이트에서 다운로드하거나 `yabmm`에 함께 제공되는 유틸리티를 사용합니다.

사용자에게 그것들이 있는지 직접 확인해야 합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_foreign.html)를 클릭하십시오.

### stdlib_renkuos.yab: RenkuOS 관련 서브루틴

이 서브루틴은 기본 RenkuOS 설치에 함께 제공되는 유틸리티를 사용합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_renkuos.html)를 클릭하십시오.

### stdlib_hdialog.yab: Hdialog 관련 서브루틴

다양한 그래픽 위젯을 표시하고 사용자로부터 정보를 얻습니다.

이 서브루틴은 `hdialog` 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지
않으므로 `pkgman install hdialog` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로
설정해야 합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_hdialog.html)를 클릭하십시오.

### stdlib_kdialog.yab: 대화 상자 관련 서브루틴

다양한 그래픽 위젯을 표시하고 사용자로부터 정보를 얻습니다.

이 서브루틴은 `kdialog` 유틸리티가 필요합니다. KDEU 앱 설정에 따라
`pkgman install dialog` 또는 `pkgman install dialog_kf6` 명령으로 설치하거나 앱의
`.PackageInfo.`에 의존성으로 설정해야 합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_kdialog.html)를 클릭하십시오.

### stdlib_menu.yab: 메뉴 관련 서브루틴

프로그램용 화면 메뉴를 만드는 루틴입니다.

이 서브루틴은 다양한 외부 유틸리티가 필요합니다. 설치 안내는 각 섹션에 있습니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_menu.html)를 클릭하십시오.

### stdlib_native.yab: RenkuBASIC 기본 서브루틴

여러 BASIC 루틴을 사용합니다.

이 서브루틴은 BASIC으로 작성되었으며, RenkuOS에 기본 설치되는 `ncurses`의 일부인
`tput` 외에는 외부 유틸리티가 필요 없습니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_native.html)를 클릭하십시오.

### stdlib_repo.yab: RenkuOS 관련 서브루틴

Haiports 저장소의 여러 유틸리티를 사용합니다.

이 서브루틴은 기본 RenkuOS 설치에 함께 제공되지 않지만 RenkuOSPorts 저장소에서 설치할
수 있는 유틸리티를 사용합니다. 사용자에게 그것들이 있는지 확인해야 합니다. 예를 들어 앱의
`.PackageInfo`에 의존성으로 설정하십시오.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_repo.html)를 클릭하십시오.

### stdlib_shanty.yab: Shanty 관련 서브루틴

다양한 그래픽 위젯을 표시하고 사용자로부터 정보를 얻습니다.

이 서브루틴은 `shanty` 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지
않으므로 `pkgman install shanty` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로
설정해야 합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_shanty.html)를 클릭하십시오.

### stdlib_toilet.yab: Toilet 관련 서브루틴 (농담은 사양합니다)

텍스트 메시지를 멋진 글꼴로 표시합니다.

이 서브루틴은 `toilet` 유틸리티가 필요합니다. 기본 RenkuOS 설치에 포함되어 있지
않으므로 `pkgman install toilet` 명령으로 설치하거나 앱의 `.PackageInfo.`에 의존성으로
설정해야 합니다.

사용 가능한 루틴의 자세한 내용은 [여기](./stdlib/stdlib_toilet.html)를 클릭하십시오.

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
