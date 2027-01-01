# RenkuOS 관련 서브루틴

**Haiports 저장소의 여러 유틸리티를 사용합니다.**

이 서브루틴은 기본 RenkuOS 설치에 함께 제공되지 않지만 저장소에서 설치할 수 있는
유틸리티를 사용합니다. 사용자에게 그것들이 있는지 확인해야 합니다. 예를 들어 앱의
`.PackageInfo`에 의존성으로 설정하십시오.

이것은 RenkuOS 릴리스마다 다르며, 그 변화에 맞게 루틴이 `stdlib_renkuos`와
`stdlib_repo` 사이를 옮겨질 수 있습니다.

이들은 한 가지 일만 하는 도구가 되는 경향이 있습니다. 더 넓은 용도의 유틸리티는 대개
자체 라이브러리를 갖게 될 것입니다.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.

`import stdlib_repo`

----------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------


## Weather$()

어느 위치의 날씨든 가져옵니다.

Weather는 `ansiweather` 유틸리티를 사용합니다. `pkgman install ansiweather` 명령으로
설치하거나 앱의 `.PackageInfo`에 의존성으로 설정할 수 있습니다.

원본 소스 코드는 [여기](https://github.com/fcambus/ansiweather)에 있습니다.

**사용법**: `a$ = Weather$(location$, measure)`

- **location$**: 도시와 국가 코드이며 쉼표로 구분합니다(예: "Pretoria,ZA"). 기본값은
  `Rzeszów, PL`입니다.
- **measure**: 0은 미터법(기본값), 1은 야드파운드법입니다.

**예제**:

```
#!  renkubasic
import stdlib_repo: clear screen
print Weather$("London,UK", 1)
print Weather$("Auckland,NZ", 0)
print Weather$("Osaka, JP")
```

![](imgs/repo_weather.png)


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
