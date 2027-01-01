# 파일 관련 서브루틴

**파일 정보를 얻거나 파일을 조작하는 서브루틴입니다.**

파일 이름에 공백이 하나라도 들어갈 가능성이 있으면 따옴표로 묶어야 한다는 점을
기억하십시오. 예: `a$ = chr$(34) + "/boot/home/Desktop/New text file" + chr$(34)`.

이 라이브러리를 사용하려면 코드 앞부분에 다음 명령을 넣으십시오.
`import stdlib_files`

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](../index.html)

---------------------------------------------------------------

## BaseName$()

앞의 디렉터리 구성 요소를 제거한 파일 이름을 가져옵니다.

**사용법:** `a$ = BaseName(filename$)`

**예제**

```
import stdlib_files:clear screen
print BaseName$("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## ByteCount()

파일의 바이트 수를 담은 숫자를 반환합니다.

**사용법**: `a = ByteCount(File$)`

## CharCount()

파일의 문자 수를 담은 숫자를 반환합니다.

**사용법**: `a = CharCount(File$)`

## DirectoryExists()

디렉터리의 존재를 검사합니다.

**사용법**: DirectoryExists(File$)

반환값: 예는 1, 아니오는 0

## ExecutableFileExists()

실행 파일의 존재를 검사합니다.

**사용법**: ExecutableFileExists(File$)

반환값: 예는 1, 아니오는 0

## FileExists()

파일의 존재를 검사합니다.

**사용법**: FileExists(File$)

반환값: 예는 1, 아니오는 0

## Killfile()

이 함수는 폐기되었습니다.
대신 내장 명령 KILL을 사용하십시오.

## LineCount()

파일의 줄 수를 담은 숫자를 반환합니다.

**사용법**: `a = LineCount(File$)`

## MakeFileExecutable()
파일을 실행 가능하게 만듭니다.

**사용법**: `MakeFileExecutable(File$)`

## MakeFileReadable()
파일을 읽을 수 있게 만듭니다.

**사용법**: `MakeFileReadable(File$)`

## MakeFileWritable()
파일을 쓸 수 있게 만듭니다.

**사용법**: `MakeFileWritable(File$)`

## MakeFileUnUnExecutable()
파일을 실행 불가능하게 만듭니다.

**사용법**: `MakeFileUnUnExecutable(File$)`

## MakeFileUnUnReadable()
파일을 읽을 수 없게 만듭니다.

**사용법**: `MakeFileUnUnReadable(File$)`

## MakeFileUnUnWritable()
파일을 쓸 수 없게 만듭니다.

**사용법**: `MakeFileUnUnWritable(File$)`

## RemoveExtension$()

파일의 확장자를 제거합니다.

파일의 확장자가 무엇인지 몰라도 확장자를 바꾸고 싶을 때 첫 단계로 유용합니다.

점 파일(점으로 시작하는 파일, 보통 구성과 설정에 사용)과 이름에 점이 없는 파일은
**변경하지 않습니다**. 두 경우 모두 빈 문자열이 나오기 때문입니다.

이 루틴은 실제로 파일 이름을 바꾸지 않으며, 코드가 바꿉니다. 확장자를 제거한 파일 이름을
줄 뿐입니다.

**사용법** `a$ = RemoveExtension$(filename$)`

**반환값:** 확장자를 제거한 `filename$`.

**예제**

```
import stdlib_files:clear screen
print RemoveExtension$("stdlib_files.yab")
print RemoveExtension$("stdlib_files.yab") + ".bas"
print RemoveExtension$("/boot/home/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## SymlinkExists()

심볼릭 링크의 존재를 검사합니다.

**사용법**: SymlinkExists(File$)

반환값: 예는 1, 아니오는 0

## WordCount()

파일의 단어 수를 담은 숫자를 반환합니다.

**사용법**: `a = WordCount(File$)`


---------------------------------------------------------------

[색인으로 돌아가기](../index.html)
