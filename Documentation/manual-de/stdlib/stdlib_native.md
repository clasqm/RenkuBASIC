# RenkuBASIC-eigene Unterprogramme

**Verwenden verschiedene BASIC-Routinen**

Diese Unterprogramme sind in BASIC geschrieben und brauchen keine externen
Dienstprogramme außer in einigen Fällen `tput`, Teil von `ncurses`, das auf
RenkuOS standardmäßig installiert ist, und einigen anderen üblichen
GNU-Dienstprogrammen.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:  
`import stdlib_core`  
`import stdlib_native`

--------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------
## ArraySort()
Sortiert ein EINDIMENSIONALES numerisches Feld

**Verwendung**: `ArraySort(a())`

Versuchen Sie nicht a() = ArraySort(a()), das funktioniert nicht.  
Ihr Feld sollte global sein - mit lokalen Feldern hatte ich uneinheitliche
Ergebnisse.

## ArraySort$()
Sortiert ein eindimensionales Zeichenkettenfeld (ohne Rücksicht auf Groß- und
Kleinschreibung)

**Verwendung**: `ArraySort$(a$())`

Versuchen Sie nicht a$() = ArraySort$(a$()), das funktioniert nicht.  
Ihr Feld sollte global sein - mit lokalen Feldern hatte ich uneinheitliche
Ergebnisse.

## BoxHat (Kolumn, Row, Label$)

Zeichnet einen „Hut“ (normalerweise) über einer `box`, der einem Titeltab von
RenkuOS ähnelt - immer schwarz auf gelb, um mit den eigenen Tabs von RenkuOS
zusammenzupassen.

Diese Routine ist schon in den nativen „box“-Befehlen dieser Bibliothek
enthalten, steht aber für eigene Konstruktionen zur Verfügung.

**Verwendung**: `BoxHat (Kolumn, Row, Label$)`  
- *Row*: Wo der Boxhat von oben beginnt, ab 1  
- *Kolumn*: Wo der Boxhat von links beginnt, ab 1  
- *Label$*: Anzuzeigender Text  

## Capitalize$()

Schreibt den ersten Buchstaben jedes Wortes in einer Zeichenkette groß, nachdem
zuerst alles in Kleinbuchstaben umgewandelt wurde

Angepasst von einer QBASIC-Routine von Matthew R. Usner

**Verwendung:** Capitalize$(Orig$)

**Beispiel**

```
import stdlib_native
print Capitalize$("this is a CLEAR case of capitalization")
```

Akzeptiert auch `Capitalise$()`, aber nur in CamelCase.

## ColorSelector()

Zeigt eine native Farbauswahlbox.

Anders als die Farbwähler in Kdialog, Shanty usw. behandelt dieser native
Farbwähler nur Farben, die `RenkuBASIC` verarbeiten kann. Unsinnige
Kombinationen wie schwarzer Text auf schwarzem Hintergrund werden NICHT
akzeptiert.

Die Routine gibt einen Code aus, den Sie dann `PrintInColor()` oder
`PrintAtInColor()` geben können.

**Verwendung:** `a = ColorSelector()`

**Ergebnis:** eine Zahlenvariable, die andere Routinen auswerten können

**Beispiel**

```
import stdlib_core: import stdlib_native
clear screen
a = ColorSelector()
b$ = LoremIpsum$()
clear screen
PrintInColor(a, b$) 
PrintAtInColor(0,10, 32, b$) 
inkey$
```

![](imgs/native_color_selector.png)

Wenn Sie den Code schon kennen, oder Ihr Benutzer ihn gewählt hat, können Sie ihn
an die Routine geben und den Wähler überspringen:

`a = ColorSelector(32)`

In diesem Fall löst 0 den Wähler wieder aus

Sie können auch `ColourSelector()` verwenden, aber nur in CamelCase.

## CountIn()

Gibt zurück, wie oft eine Teilzeichenkette `LookFor$` in der Zeichenkette
`String$` gefunden wird.

**Verwendung:** CountIn(Search$, LookFor$, ignorecase)

`ignorecase`: 1 für eine Suche ohne Rücksicht auf Groß- und Kleinschreibung, 0
(oder weggelassen) für eine, die sie beachtet.

**Beispiel**

```
import stdlib_native
print CountIn("AbracadabraABRACADABRA", "ra") // case-sensitive
print CountIn("AbracadabraABRACADABRA", "ra",1) // case-insensitive
```

Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

## Dissolve()

Eine andere Art, den Bildschirm zu leeren

**Verwendung:** Dissolve(waitfor)

* `waitfor`: ein Verlangsamungsfaktor in Zehntausendstelsekunden. Mindestwert 1, Standard 5.

**Beispiel:**

```
import stdlib_core: import stdlib_native: clear screen
for f = 1 to 5: LoremIpsum(): next f: wait 2
Dissolve(4): inkey$: exit
```
Inspiriert von einer QuickBASIC-Routine von Matthew R. Usner, wobei von seinem
Code hier nicht mehr viel übrig ist.

## HollowBox ()

Zeichnet eine leere Box im RenkuOS-Stil auf den Bildschirm.

**Verwendung**: `HollowBox (Kolumn, Row, Width, Height, BoxColor$, Bordercolor$, Label$)`
- *Row*: 			Wo die Box von oben beginnt, ab 1 - lassen Sie Platz für den gelben Tab!
- *Kolumn*:		Wo die Box von links beginnt, ab 1
- *Width*:		Breite der Box - verwenden Sie TerminalWidth, damit Sie nicht
					über den rechten Rand des Terminals schreiben
- *Height*:		Höhe der Box - verwenden Sie TerminalHeigh, damit Sie nicht
					über den unteren Rand des Terminals schreiben
- *BoxColor$*:		Die Farbe der Box
- *BorderColor$*:	Die Farbe des Rahmens - Diese Farben sind verfügbar: "black", "blue", "green", "cyan", "red", "magenta", "white" und "reverse".
- *Label$*:  		Die Beschriftung des gelben Tabs. Geben Sie eine leere Zeichenkette an, wenn Sie keinen Tab wollen.

Beispiel:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
HollowBox (25, 12, 40,10,"blue", "red", "Another example") : inkey$
```
![](imgs/native_hollowbox.png)

## InfoBox()

Zeigt eine Box mit informativem Text

Der Text wird immer auf 45 Spalten umbrochen und auf dem Terminal zentriert.
Das Widget ändert seine Höhe je nach Inhalt, aber das Terminal Ihres Benutzers ist
vielleicht nur 80x25. Sie haben etwa 900 Zeichen zur Verfügung - packen Sie nicht
Krieg und Frieden hinein!

**Verwendung**: `InfoBox(text$, label$)`

- `texts$`: Der zu formatierende Text
- `label$`: Die Beschriftung im Titeltab des Widgets. Geben Sie eine leere Zeichenkette an, wenn Sie keinen Tab wollen.

**Beispiel:**

```
import stdlib_native: clear screen
a$ = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."
InfoBox(a$, "Lorem Ipsummmmm...")
inkey$ : exit
```

![](imgs/native_infobox.png)

## InvertString$()

"12345" ergibt "54321"

Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

**Verwendung**: `a$ = InvertString$(StringToInvert$)`

**Beispiel**: `clear screen: print InvertString$ ("abcdefghijklmnopqrstuvwxyz")`

## PrintAtInColor()

Zeigt eine Zeichenkette in angegebenen Farben an einer bestimmten Stelle

Diese Routine verwendet den Farbcode von `ColorSelector()`, oder Sie können den
Code hier von Hand angeben

**Verwendung:** PrintAtInColor(x,y, code, text$)

**Beispiel:** siehe `ColorSelector()`

Sie können auch `PrintAtInColour()` verwenden, aber nur in CamelCase.

## PrintCentered()

Zeigt eine Zeichenkette waagerecht zentriert auf dem Bildschirm an der aktuellen
senkrechten Position des Cursors.

Das setzt voraus, dass Ihr Cursor auf dem linken Rand steht.

Beachten Sie, dass die ganze Zeile überschrieben wird.

**Verwendung:** `PrintCentered(astring$, revprint)`

* `revprint`: 0 (oder weggelassen) für normale Ausgabe, 1 für inverse Ausgabe

Jeder andere Code für `revprint` wird als Farbcode von `ColorSelector()`
verstanden.

Akzeptiert auch `PrintCentred()`, aber nur in CamelCase.

**Beispiel**

```
clear screen: import stdlib_native
PrintCentered("Abracadabra ABRACADABRA",0)
PrintCentered("Abracadabra ABRACADABRA",1)
PrintCentred("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printcentered.png)

## PrintInColor()

Zeigt eine Zeichenkette in angegebenen Farben an der aktuellen Cursorposition

Diese Routine verwendet den Farbcode von `ColorSelector()`, oder Sie können den
Code hier von Hand angeben

**Verwendung:** PrintInColor(code, text$)

**Beispiel:** siehe `ColorSelector()`

Sie können auch `PrintInColour()` verwenden, aber nur in CamelCase.

## PrintRight()

Zeigt eine Zeichenkette rechtsbündig auf dem Bildschirm an der aktuellen
senkrechten Position des Cursors.

Das setzt voraus, dass Ihr Cursor auf dem linken Rand steht.

Beachten Sie, dass die ganze Zeile überschrieben wird.

**Verwendung:** `PrintRight(thestring$, revprint)`

* `revprint`: 0 (oder weggelassen) für normale Ausgabe, 1 für inverse Ausgabe

Jeder andere Code für `revprint` wird als Farbcode von `ColorSelector()`
verstanden.

**Beispiel**

```
clear screen: import stdlib_native
PrintRight("Abracadabra ABRACADABRA",0)
PrintRight("Abracadabra ABRACADABRA",1)
PrintRight("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printright.png)

## Reverse$()

Kehrt eine Zeichenkette um

ABCDE ergibt EDCBA

**Verwendung:** a$ = Reverse$(Text$)

**Beispiel**

```
import stdlib_native
print Reverse$("this is a CLEAR case of reversion")
```

Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

## RotateLeft$()

"1234567890" ergibt "2345678901"

Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

**Verwendung**: a$ = RotateLeft$(text$)

## RotateRight()

"1234567890" ergibt "0123456789"

Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

**Verwendung**: a$ = RotateRight$(text$)

## SolidBox()

Zeichnet eine gefüllte Box im RenkuOS-Stil auf den Bildschirm

**Verwendung**: `SolidBox (Kolumn, Row, Width, Height, BoxColor$, Label$)`

- *Row*: 			Wo die Box von oben beginnt, ab 1 - lassen Sie Platz für den gelben Tab!
- *Kolumn*:	Wo die Box von links beginnt, ab 1
- *Width*:	Breite der Box - verwenden Sie TerminalWidth, damit Sie nicht
				über den rechten Rand des Terminals schreiben
- *Height*:	Höhe der Box - verwenden Sie TerminalHeight, damit Sie
- *BorderColor$*:	Die Farbe des Rahmens - Diese Farben sind verfügbar: "black", "blue", "green", "cyan", "red", "magenta", "white" und "reverse".
- *Label$*:  		Die Beschriftung des gelben Tabs. Geben Sie eine leere Zeichenkette an, wenn Sie keinen Tab wollen.

SCHLÄGT FEHL, wenn das Terminal kleiner als 80x25 ist. Entschuldigung, aber ich
muss hier vernünftige Abmessungen annehmen. Sie wollen vielleicht einen Hinweis
zeigen, der den Benutzer bittet, sein Terminal zu vergrößern.

Beispiel:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
```
![](imgs/native_solidbox.png)

## ShadowBox()

Eine Box ohne Hut in INVERSER Farbe, verwendet, um einen „Schatten“ zu erzeugen.

Ich mag meine eine Zelle tiefer und zwei rechts von der normalen Box, die
darüber gezeichnet wird, aber experimentieren Sie und sehen Sie, was für Sie
funktioniert.

Sieht auf hellem Hintergrund am besten aus

**Verwendung**: `ShadowBox(Kolumn, Row, Width, Height)`

**Beispiel**

```
#!  renkubasic
import stdlib_native: clear screen
ShadowBox (7,6,50,8)
SolidBox (5,5,50,8,"cyan", "An example"): inkey$
```

![](imgs/native_shadowbox.png)

## SlideL2RBottom()

Lässt Text von links nach rechts gleiten, beginnend unten links

**Verwendung:** `SlideL2RBottom(text$, inverse, delay)`

`text$`: Text, der gleiten soll
`inverse`: 0 für normalen Text, 1 für inverse Farben
`delay`: Verzögerung zwischen den Buchstaben. Standard: 0,1 Sekunden

**HINWEIS**: Diese Routine gleitet nicht bis zur allerletzten Zelle unten rechts,
damit die Textzeile nicht nach oben scrollt

## SlideL2RTop()
Lässt Text von links nach rechts gleiten, beginnend oben links
## TeleType()

Schreibt Text langsam

Gibt Text Zeichen für Zeichen ab der aktuellen Cursorposition aus. Die
Verzögerung zwischen den Zeichen wird in Millisekunden gemessen (Tausendstel
Sekunden, eine Verzögerung von 1000 = 1 Sekunde). Wird ein Wert von null oder
weniger angegeben, ist die Verzögerung standardmäßig 50/1000 Sekunden. Wird
während des SUB eine Taste gedrückt, wird der Rest der Zeichenkette ohne
Verzögerung ausgegeben.

**Verwendung:** TeleType(Text$, Delay)

+ `Text$`: Text, der geschrieben wird
+ `Delay`: Verzögerung in Millisekunden (Standard 50)


**Beispiel**

```
import stdlib_core: import stdlib_native: clear screen
a$ = LoremIpsum$()
TeleType(a$, 200)
TeleTypePlus(a$, 200)
inkey$
```
Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

## TeleTypePlus()

Schreibt Text langsam

Wie TeleType oben, verstärkt aber die Illusion, dass am anderen Ende ein Mensch
schreibt, indem es zusätzliche Wartezeiten für Leerzeichen und Satzzeichen
einfügt. Es ist eine subtile Sache.

## TextBox()

Zeigt eine Textdatei

Dieser Befehl zeigt eine Textdatei mit `less`, mit `more` als Rückfalllösung.

Braucht die geladene Bibliothek `stdlib_files`

**Verwendung:** `TextBox(filename$)`

**Beispiel**

```
import stdlib_core: import stdlib_native: import stdlib_files: clear screen
TextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

## TextInputBottom$()

Erzeugt ein Widget am unteren Rand des Terminals, in das der Benutzer eine
Antwort tippen kann

**Verwendung:** a$ = TextInputBottom$(text$, label$)

- `text$`: Der Text oder die Frage, die im Widget steht
- `label$`: Die Beschriftung des gelben Tabs. Geben Sie eine leere Zeichenkette an, wenn Sie keinen Tab wollen.

**Beispiel**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputBottom$(b$, "The question is ...")
print at (0,0) a$
inkey$:exit
```

![](imgs/native_textinputbottom.png)

## TextInputTop$()

Erzeugt ein Widget am oberen Rand des Terminals, in das der Benutzer eine Antwort
tippen kann.

**Verwendung:** a$ = TextInputTop$(text$)

- `text$`: Der Text oder die Frage, die im Widget steht

Dieses Widget bekommt nie eine gelbe Beschriftung. Ich habe es versucht, aber es
sah albern aus.

**Beispiel**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputTop$(b$)
print at (0,20) a$;
inkey$:exit

```

![](imgs/native_textinputtop.png)

## TodaysDate$()

Stellt das aktuelle Datum in einem für Menschen freundlicheren Format dar.

Entschuldigung, das funktioniert nur auf Englisch, aber wenn Sie mir
Übersetzungen schicken wollen, bitte gern.

**Verwendung**: `TodaysDate$(form)`

Ist `form` null (oder weggelassen), wird das Ergebnis in einem gemischten
alphanumerischen Format gegeben. Dafür gibt es wahrscheinlich einen Namen.

```
print TodaysDate$(0)

Sunday, the 3rd of August, 2025
```

Ist ein anderer Wert für `form` angegeben, wird das Datum ganz in Wörter
übersetzt. Das ist vielleicht etwas langsamer.

```
Print TodaysDate$(1)

Sunday, the third of August, 2025
```

## TriggerStrip()

Legt eine einzeilige Leiste an den unteren Rand des Terminals, mit bis zu vier
„Schaltflächen“

Sie kann auch eine wahlweise zweite Leiste darüber mit Anweisungen haben.

**Verwendung:** `TriggerStrip(instructions$, trigger1$, trigger2$, trigger3$, trigger4$)`

- `instructions$`: Wenn vorhanden, wird sie verwendet, um eine zweite Leiste über den Schaltflächen mit kurzen Anweisungen zu erzeugen.
- `trigger1$` bis `trigger4$`: Der Text der `Schaltflächen`; wenn Sie nicht alle vier brauchen, etwa nur eine OK-Schaltfläche, können Sie die anderen als leere Zeichenketten lassen, von hinten beginnend!

**Beispiele**

`TriggerStrip()` kann allein verwendet werden

```
import stdlib_native: clear screen
TriggerStrip("How likely are you to use this widget?", "Certain", "Probably", "Possibly", "")
inkey$
```

![](imgs/native_triggerstrip.png)

oder sie kann zusammen mit `InfoBox` verwendet werden

```
import stdlib_native: clear screen
abouttstrip$ = "The TriggerStrip routine puts a one-line strip at the bottom of the Terminal, "
abouttstrip$ = abouttstrip$ + "with up to four 'buttons'. It can also have "
abouttstrip$ = abouttstrip$ + "an optional second strip above it with instructions. "
abouttstrip$ = abouttstrip$ + "How likely are you to use this widget?"
InfoBox(abouttstrip$, "About TriggerStrip$")
TriggerStrip("", "Certain", "Probably", "Possibly", "Unlikely")
inkey$
```

![](imgs/native_triggerstripinfobox.png)



---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

