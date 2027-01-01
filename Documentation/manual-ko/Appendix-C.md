# 부록 C. RenkuBASIC에서 제거된 명령

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------

이 yab 명령과 옵션은 RenkuBASIC에 더 이상 없습니다. 그것들을 사용하는 프로그램은 바꿔야
합니다. `bind`는 구문 오류로 멈추고 `-bind`는 알 수 없는 옵션입니다.
`peek("isbound")`는 유일한 예외입니다. 이전 프로그램이 변경 없이 실행되도록 여전히
허용되며, 항상 0을 반환합니다.

## bind

`bind interpreter$`는 yab 프로그램을 인터프리터 사본을 담은 독립 실행 파일로
만들었습니다. RenkuBASIC은 그렇게 하지 않습니다. 프로그램에 아이콘과 Deskbar 항목을
주려면 대신 런처 스텁을 빌드하십시오. [부록 D](Appendix-D.html)를 참조하십시오.

```basic
rem this is a syntax error in RenkuBASIC
rem bind "/boot/system/bin/renkubasic"
```

## peek("isbound")

`peek("isbound")`는 프로그램이 바인드된 실행 파일에서 실행 중인지 보고했습니다. 이전
프로그램이 변경 없이 실행되도록 호출은 여전히 허용되지만, 항상 0을 반환합니다.

```basic
print peek("isbound")
```

## -bind 명령줄 옵션

인터프리터에는 더 이상 `-bind` 옵션이 없고, 시작된 실행 파일 안에서 내장 프로그램을
찾지도 않습니다. 이를 대신하는 것은 없습니다. `.yab` 파일을 직접 실행하거나 런처 스텁을
통해 실행하십시오.

## 키워드 없이 제거된 관련 항목

- 인터프리터에는 자체 서명 리소스가 없으므로 `#mimetype` 줄이 없는 프로그램은 yab의
  `application/x-vnd.yab-app` 대신 `application/x-vnd.renkubasic-app`으로 등록됩니다.
  자체 서명을 지정한 프로그램은 영향을 받지 않습니다. 인터프리터 위에 떨어뜨린
  프로그램은 그냥 실행됩니다.
- `YabSendString` 스크립팅 속성과 공유 라이브러리의 `Yab*` 클래스 이름은 유지되므로,
  실행 중인 RenkuBASIC 프로그램을 제어하는 기존 RenkuOS 스크립트는 계속 동작합니다.

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
