# 15\. 미디어 처리

---------------------------------------------------------------

**목차**

{{TOC}}

[색인으로 돌아가기](./index.html)

---------------------------------------------------------------


## 비트맵

비트맵은 메모리 안의 그림입니다. `draw` 명령으로 그 위에 그릴 수 있고,
`draw bitmap`으로 뷰에 표시할 수 있습니다.

### bitmap

`bitmap width, height, id$`는 그 크기의 비트맵을 만들며, 투명한 흰색으로
채웁니다.

```basic
bitmap 100, 100, "Tile"
draw set true, "HighSolidFill", "Tile"
draw circle 50, 50, 40, "Tile"
```
### bitmap color

`bitmap color x, y, id$, part$`는 픽셀의 빨강, 초록, 파랑 값을 반환합니다.

```basic
print bitmap color 50, 50, "Tile", "red"
```
### bitmap get

`bitmap get x1, y1 to x2, y2, target$, source$`는 비트맵이나 canvas에서 사각형을
복사하여 새 비트맵에 넣습니다.

`bitmap get size, bitmap$, file$`은 지정한 정사각형 크기(예: 40×40픽셀이면 40)로
파일의 Tracker 아이콘을 복사합니다.

`bitmap get bitmap$, option$, path$`는 아이콘을 복사합니다. `"Path"`는 파일의 큰
아이콘(32×32), `"Mime"` 또는 `"Mime16"`은 MIME 유형의 16×16 아이콘,
`"Mime32"`는 32×32 아이콘입니다.

`bitmap get bitmap$, "Width"`와 `"Height"`는 크기를 반환합니다.

```basic
bitmap get "Icon", "mime32", "application/x-vnd.Be-MAIL"
print bitmap get "Icon", "width"
```
### bitmap image

`bitmap image file$, bitmap$`는 이미지 파일을 새 비트맵에 불러오고 0을 반환하거나,
불러오지 못하면 0이 아닌 값을 반환합니다.

```basic
err = bitmap image "/boot/home/picture.png", "Photo"
```
### bitmap save

`bitmap save bitmap$, file$, format$`은 비트맵을 디스크에 쓰고 기존 파일을
바꿉니다. 형식은 `"png"`, `"tiff"`, `"ppm"`, `"bmp"`, `"jpeg"`, `"tga"`입니다.
성공하면 0을 반환합니다.

```basic
bitmap 20, 20, "Sq"
draw rect 0, 0 to 19, 19, "Sq"
print bitmap save "Sq", "/boot/home/square.png", "png"
```
### bitmap remove

`bitmap remove bitmap$`는 비트맵을 해제합니다.

```basic
bitmap remove "Sq"
```
### screenshot

`screenshot x1, y1 to x2, y2, bitmap$`는 데스크톱의 일부를 새 비트맵에 복사합니다.

```basic
screenshot 0, 0 to 200, 100, "Shot"
bitmap save "Shot", "/boot/home/shot.png", "png"
```
## 소리

### sound play, sound stop, sound wait

`sound play file$, loop`는 소리 파일을 시작하고 id를 반환합니다. `loop`이 1이면
반복합니다. `sound stop id`는 멈추고, `sound wait id`는 끝날 때까지 블록합니다.
시스템이 지원하는 형식(WAV, MP3 등)은 모두 동작합니다.

```basic
id = sound play "/boot/home/ding.wav", 0
sound wait id
```
### mediasound play와 mediasound stop

`mediasound play file$`는 스트림을 재생하고 id를 반환하며, `mediasound stop id`는
멈춥니다. 스트림을 멈추기 전에 시스템에 잠시 시간을 주십시오.

```basic
id = mediasound play "/boot/home/tune.mp3"
sleep 3
mediasound stop id
```
### beep와 bell

`beep`와 `bell`은 시스템 벨을 한 번 울립니다. 동의어입니다.

```basic
beep
print "that was the bell"
```
참고: 요즘 대부분의 컴퓨터는 이 명령(참고로 ASCII chr$(7)입니다)에 더 이상 반응하지
않습니다. 기껏해야 컴퓨터가 부팅될 때 나는 소리로 알아볼 수 있겠지만, 그것도
사라지는 듯합니다. 하위 호환성을 위해 RenkuBASIC에 남아 있습니다.

### loudness set

`loudness set n`은 시스템 볼륨을 설정합니다. `peek("loudness")`로 다시 읽습니다.

```basic
loudness set -20
print peek("loudness")
```
### 소리 설계

소리는 인터페이스를 지원해야 하며 장식이 아니어야 합니다. 모든 사람이 들을 수 있는
것은 아니므로(음소거 상태이거나 사용자가 농인일 수 있음), 필수 정보를 소리에만
담지 마시고, 모든 클릭마다 벨을 울리지 마십시오.

## 인쇄

### printer

`printer job$, setup$, view$`는 `job$`이라는 이름으로 뷰를 인쇄 큐에 보냅니다. 빈
`setup$`은 먼저 프린터 설정을 묻고, 아니면 `printer setup`이 저장한 파일을
사용합니다. 슬래시가 없는 짧은 작업 이름을 사용하십시오.

성공하면 0, 페이지 설정 실패는 1, 설정 불러오기 실패는 2, 뷰를 찾지 못하면 3, 작업에
페이지가 없으면 4, 인쇄가 취소되거나 실패하면 5를 반환합니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 160, "Page", "Main"
draw set "bgcolor", 255, 255, 255, "Page"
draw text 20, 40, "Printed page", "Page"
print printer "My job", "", "Page"
```
흰색 뷰가 가장 잘 인쇄되며, 투명 그리기(`draw set alpha`)는 올바르게 인쇄되지
않습니다. `button image`와 `checkbox image`의 이미지도 인쇄되지 않을 수 있으므로 대신
`draw image`를 사용하십시오.

### printer setup

`printer setup file$`은 프린터 구성을 열고 `file$`에 저장합니다. 사용자가 취소하면
아무것도 쓰지 않습니다. 창이 하나 이상 열려 있어야 합니다.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
printer setup "/boot/home/printer.conf"
```
---------------------------------------------------------------

[색인으로 돌아가기](./index.html)
