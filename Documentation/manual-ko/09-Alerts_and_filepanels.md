# 9\. 경고와 파일 패널

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


두 명령은 직접 창을 관리하지 않아도 표준 RenkuOS 창을 화면에 표시합니다. `alert`와
`filepanel`입니다.

## alert

`alert text$, button$, type$`은 버튼 하나가 있는 메시지를 보여 주고 닫힐 때까지
기다립니다. type은 왼쪽 아이콘을 고릅니다. `"none"`, `"info"`, `"idea"`,
`"warning"`, `"stop"`입니다.

```basic
alert "All your base are belong to us.", "Ok", "warning"
```
두 번째 형식은 버튼을 최대 세 개까지 보여 주고, 왼쪽부터 세어 누른 버튼의 번호를
반환합니다. 나타나지 않아야 하는 버튼에는 `""`를 넘기십시오. 가장 오른쪽 버튼이 항상
포커스를 받습니다.

```basic
choice = alert "Save before quitting?", "Save", "Discard", "Cancel", "info"
print "You chose button ", choice
```
![경고](../manual-images/9.0.png)

잘못될 수 있는 일과 이미 잘못된 일에는 `warning`과 `stop`을 사용하고, 무해한 선택
(Cancel)을 포커스가 있는 가장 오른쪽 버튼에 두며, 짧고 대문자로 시작하는 버튼
레이블과 함께 완전한 문장을 쓰십시오.

## filepanel

`filepanel mode$, title$, directory$`는 표준 RenkuOS 파일 선택기를 열고 선택한 경로를
반환하거나, 사용자가 취소하면 `""`를 반환합니다. 직접 파일을 열거나 읽거나 저장하지
않습니다.

모드는 무엇을 선택할 수 있는지 정합니다.


|모드                     |허용                                                                     |
|---|---|
|`"load-file"`            |파일 선택                                                                |
|`"load-directory"`       |디렉터리 선택                                                            |
|`"load-file-and-directory"`|둘 중 하나 선택                                                         |
|`"save-file"`            |기존 파일 선택 또는 새 이름 입력 (덮어쓰기 전에 묻습니다)                 |

세 번째 인수는 패널이 시작하는 디렉터리이며, 잘못된 디렉터리는 `/boot/home`으로
돌아갑니다. `"save-file"`에서는 네 번째 인수로 제안 파일 이름을 줄 수 있고, 불러오기
모드에서는 지역화가 동작하도록 빈 네 번째 인수가 필요합니다.

```basic
file$ = filepanel "load-file", "Open File", "/boot/home", ""
if (file$ <> "") print "You chose ", file$
file$ = filepanel "save-file", "Save File", "/boot/home", "untitled.txt"
```
![파일 패널](../manual-images/9.1.png)

호출은 사용자가 끝낼 때까지 블록합니다. 창의 메시지 루프 안에 두어 버튼을 누르면 파일을
묻도록 하십시오.

```basic
window open 100,100 to 300,200, "Panel", "Panel"
button 10,10 to 190,30, "Open", "Open a file...", "Panel"
while (not quitting)
    if (instr(message$, "Open")) file$ = filepanel "load-file", "Open", "", ""
    if (instr(message$, "_QuitRequested")) quitting = true
wend
```

## notify

`notify text$`는 RenkuOS 알림 서버를 통해 알림을 보냅니다. 알림은 10초 후 또는 클릭하면
사라집니다. 텍스트가 없거나 알림을 보내지 못하면 `notify`는 1을 반환하고, 성공하면
0을 반환합니다. `notify "..."`와 `x = notify "..."` 모두 유효합니다.

```basic
x = notify "The download has finished."
```
---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
