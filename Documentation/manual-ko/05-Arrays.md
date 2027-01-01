# 5\. 배열과 데이터

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


배열은 하나의 이름 아래 많은 값을 담습니다. 숫자 배열은 `a(...)`, 문자열 배열은
`a$(...)`로 씁니다.

## dim

`dim`은 배열을 만들거나 기존 배열을 확장합니다. 인수는 각 차원의 가장 큰 인덱스이며,
인덱스는 0부터 시작하므로 `dim a(5)`는 요소 `a(0)`부터 `a(5)`까지, 모두 6개를
만듭니다. 요소는 0 또는 `""`로 시작합니다.

```basic
dim a(5)
for i = 1 to 5
    a(i) = i * i
next i
print a(1), a(5)
```
한 줄에 여러 배열을 만들 수 있으며, 배열은 최대 10차원까지 가능합니다.

```basic
dim a(10, 20), names$(5)
a(3, 4) = 12
names$(0) = "zero"
print a(3, 4), names$(0)
```
차원을 너무 많이 쓰지 않는 것이 좋습니다. 컴퓨터는 많은 차원을 문제없이 다루지만
사람은 그렇지 않습니다.

이것은 1차원 배열을 나타냅니다. `dim a(12)`

![1차원 배열](../manual-images/5.0.png)

오래된 친구인 스프레드시트는 2차원 배열을 보여 줍니다. `dim a(1000, 3000)`

![2차원 배열](../manual-images/5.1.png)

3차원도 다룰 수 있습니다. `dim a(6,10,5)`

![3차원 스프레드시트](../manual-images/5.2.png)

그런데 그 이상은 어떤 모습일까요? 머릿속에 그릴 수 없으면 프로그래밍할 수 없습니다.
그리고 디버깅도 확실히 할 수 없습니다. RenkuBASIC이 10차원 배열을 다룰 수 있더라도,
믿어 주십시오, 사람은 다룰 수 없습니다.

`dim`은 확장만 할 수 있습니다. 더 큰 크기로 다시 호출하면 기존 값을 유지하고 새
요소를 0 또는 `""`로 채웁니다. 더 작은 크기로 호출하면 아무 일도 하지 않습니다. 기존
배열의 차원 수는 바꿀 수 없습니다. `redim`은 `dim`의 완전한 동의어입니다.

```basic
dim a(5)
a(3) = 99
dim a(8)
print a(3), a(8)
```
`99 0`을 인쇄합니다.

서브루틴 안에서는 `local a(5)` 또는 `static a(5)`가 `dim` 없이 지역 배열을 만듭니다
([4장](04-Loops_and-conditions.html#subroutines) 참조).

## 배열 참조

빈 괄호가 있는 `a()`는 배열 전체를 가리킵니다. 배열 참조를 서브루틴에 전달하면
서브루틴은 복사본이 아니라 호출자의 배열을 다루므로 요소를 바꿀 수 있습니다. 이는
서브루틴이 여러 값을 반환할 수 있는 유일한 방법이기도 합니다.

```basic
dim n(5)
fill(n())
print n(1), n(5)

sub fill(arr())
    local i
    for i = 1 to 5 : arr(i) = i : next i
end sub
```
## arraydim()

`n = arraydim(a())`는 배열의 차원 수를 반환합니다. 벡터는 1, 행렬은 2 등입니다.

```basic
dim a(10, 10), b(10)
print arraydim(a()), arraydim(b())
```
`2 1`을 인쇄합니다.

## arraysize()

`n = arraysize(a(), d)`는 배열의 `d`번째 차원에서 가장 큰 인덱스를 반환합니다.
`dim a(10, 20)`에서 `arraysize(a(), 1)`은 10이고 `arraysize(a(), 2)`는 20이며,
`dim`에 준 숫자와 같습니다.

```basic
dim a(10, 20)
for i = 1 to arraysize(a(), 1)
    for j = 1 to arraysize(a(), 2)
        a(i, j) = i * j
    next j
next i
print a(10, 20)
```
## arrayerase()

`arrayerase(a())`는 배열 전체를 삭제하고 메모리를 해제합니다. 표준 출력에
`array 'a()' is Deleted`를 보고합니다.

```basic
dim a(5)
a(1) = 1
arrayerase(a())
print "array removed"
```
이렇게 지울 수 있는 것은 배열 전체뿐입니다. 개별 요소는 제거할 수 없습니다. 요소를
지우려면 0 또는 `""`로 설정하십시오.

## 저장된 데이터: data와 read

`data`는 리터럴 값을 프로그램에 저장하고, `read`는 나타나는 순서대로 한 변수씩
그것을 다시 가져옵니다. 하나의 `data` 문에 숫자와 문자열을 섞을 수 있으며, 프로그램은
원하는 만큼 많은 `data` 문을 가질 수 있습니다.

```basic
read name$, age
print name$, " is ", age

data "Ada", 36
```
`read`는 배열 요소에도 채울 수 있습니다. 이것은 표를 배열에 불러오는 고전적인
방법입니다.

```basic
dim prime(5)
for i = 1 to 5 : read prime(i) : next i
print prime(5)

data 2, 3, 5, 7, 11
```
`read`와 `data`는 타입이 일치해야 합니다. 숫자를 문자열 변수에 읽거나 그 반대는
오류입니다. 데이터가 떨어지면 `read`는 경고나 오류를 만들고 변수는 0 또는 `""`로
남습니다.

이것이 어떻게 유용할까요? [Netpbm](https://en.wikipedia.org/wiki/Netpbm) 형식을
생각해 보십시오. RenkuOS에는 완전히 ASCII로 인코딩된 그래픽 파일인 .pbm 및 .ppm
파일을 쓰는 변환기가 있습니다. 이것들을 data 문으로 저장하고 필요할 때 읽고 복원한
다음 그래픽으로 사용할 수 있습니다. 이렇게 하면 손상되거나 사라질 수 있는 여러 작은
그래픽 파일 대신 단일 파일을 배포합니다. 실제로 보고 싶으면 Examples의 Trope 텍스트
편집기를 참조하십시오.

## restore

`restore`는 데이터 포인터를 처음으로 되돌리므로, 다음 `read`는 다시 첫 `data`
문에서 시작합니다. 레이블을 주면 그 레이블 뒤의 첫 `data` 문부터 읽으며, 따라서 한
프로그램에 여러 독립적인 데이터 집합을 둘 수 있습니다.

```basic
for pass = 1 to 2
    restore
    read a, b
    print a, b
next pass

data 1, 2
```
레이블을 사용하면 다음과 같습니다.

```basic
restore german
read one, one$
print one, one$
end

label german
data 1, "eins"
```
배열의 0번 요소는 일반 요소입니다. 문자열 함수 `token()`과 `split()`([3장](03-Strings.html#token)
참조)은 주어진 배열의 크기를 조정하고 0번 요소를 사용하지 않으므로, 그 결과를 순회하는
루프는 1부터 시작합니다.

불가능한 것(우리가 너무 여러 번 시도해 본 것)은 `label1`, `label2`, `label3` 등을
만들어 놓고 어느 것을 사용할지 계산하는 것입니다. `restore "label" + chr$(choice)`
같은 것은 동작하지 않습니다.

최선의 방법은 이런 정도입니다.

```basic
if choice = 1 then
    restore label1
elsif choice=2 then
    restore label2
else
    restore label3
end if
```
네, 투박합니다. 하지만 그것은 우리가 고른 언어의 제한일 뿐입니다.

---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
