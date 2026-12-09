# Sottoprogrammi nativi di RenkuBASIC

**Usano varie routine BASIC**

Questi sottoprogrammi sono scritti in BASIC e non richiedono
utilità esterne, tranne in pochi casi `tput`, parte di `ncurses`,
che è installato di default su RenkuOS, e qualche altra utilità GNU comune.

Per usare questa libreria mettete questi comandi presto nel vostro codice:  
`import stdlib_core`  
`import stdlib_native`

--------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------
## ArraySort()
Ordina un array numerico a UNA dimensione

**Uso**: `ArraySort(a())`

Non provate a() = ArraySort(a()), non funziona.  
Il vostro array dovrebbe essere globale - ho avuto risultati incoerenti con gli array locali.

## ArraySort$()
Ordina un array di stringhe a UNA dimensione (senza distinguere le maiuscole)

**Uso**: `ArraySort$(a$())`

Non provate a$() = ArraySort$(a$()), non funziona.  
Il vostro array dovrebbe essere globale - ho avuto risultati incoerenti con gli array locali.

## BoxHat (Kolumn, Row, Label$)

Disegna un "cappello" (di solito) sopra un `box` che somiglia alla scheda del titolo di
RenkuOS - sarà sempre nero su giallo, per armonizzarsi con le schede di RenkuOS.

Questa routine è già compresa nei comandi "box" nativi di questa libreria,
ma è disponibile per le vostre costruzioni.

**Uso**: `BoxHat (Kolumn, Row, Label$)`  
- *Row*: Da dove cominciare il cappello dall'alto, contando da 1  
- *Kolumn*: Da dove cominciare il cappello da sinistra, contando da 1  
- *Label$*: Testo da stampare  

## Capitalize$()

Mette in maiuscolo la prima lettera di ogni parola di una stringa, dopo aver
convertito tutto in minuscolo

Adattato da una routine QBASIC di Matthew R. Usner

**Uso:** Capitalize$(Orig$)

**Esempio**

```
import stdlib_native
print Capitalize$("this is a CLEAR case of capitalization")
```

Accetta anche `Capitalise$()` ma solo in CamelCase.

## ColorSelector()

Mostra una casella nativa di scelta del colore.

A differenza dei selettori di colore di Kdialog, Shanty ecc. questo selettore
nativo gestisce solo i colori che `RenkuBASIC` sa gestire. Combinazioni senza
senso come testo nero su sfondo nero NON vengono accettate.

La routine restituisce un codice che potete poi passare a `PrintInColor()`
o a `PrintAtInColor()`.

**Uso:** `a = ColorSelector()`

**Restituisce:** una variabile numerica che altre routine possono interpretare

**Esempio**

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

Se conoscete già il codice, o il vostro utente l'ha scelto,
potete passarlo alla routine e saltare il selettore:

`a = ColorSelector(32)`

In quel caso, passare 0 fa ripartire il selettore

Potete anche usare `ColourSelector()`, ma solo in CamelCase.

## CountIn()

Restituisce quante volte una sottostringa `LookFor$` si trova nella stringa `String$`.

**Uso:** CountIn(Search$, LookFor$, ignorecase)

`ignorecase`: 1 per la ricerca senza distinguere le maiuscole, 0 (o omesso) per distinguerle.

**Esempio**

```
import stdlib_native
print CountIn("AbracadabraABRACADABRA", "ra") // case-sensitive
print CountIn("AbracadabraABRACADABRA", "ra",1) // case-insensitive
```

Adattato da una routine QuickBASIC di Matthew R. Usner

## Dissolve()

Un altro modo di pulire lo schermo

**Uso:** Dissolve(waitfor)

* `waitfor`: un fattore di rallentamento, in diecimillesimi di secondo. Valore minimo 1, predefinito 5.

**Esempio:**

```
import stdlib_core: import stdlib_native: clear screen
for f = 1 to 5: LoremIpsum(): next f: wait 2
Dissolve(4): inkey$: exit
```
Ispirato a una routine QuickBASIC di Matthew R. Usner, anche se qui non resta molto del suo codice.

## HollowBox ()

Disegna sullo schermo una casella vuota in stile RenkuOS.

**Uso**: `HollowBox (Kolumn, Row, Width, Height, BoxColor$, Bordercolor$, Label$)`
- *Row*: 			Da dove cominciare la casella dall'alto, contando da 1 - lasciate spazio per la scheda gialla!
- *Kolumn*:		Da dove cominciare la casella da sinistra, contando da 1
- *Width*:		Larghezza della casella - usate TerminalWidth per essere sicuri di non
					scrivere oltre il bordo destro del terminale
- *Height*:		Altezza della casella - usate TerminalHeigh per essere sicuri di non
					scrivere oltre il bordo inferiore del terminale
- *BoxColor$*:		Il colore della casella
- *BorderColor$*:	Il colore del bordo - Sono disponibili questi colori: "black", "blue", "green", "cyan", "red", "magenta", "white" e "reverse".
- *Label$*:  		L'etichetta della scheda gialla. Mettete una stringa vuota se non volete una scheda.

Esempio:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
HollowBox (25, 12, 40,10,"blue", "red", "Another example") : inkey$
```
![](imgs/native_hollowbox.png)

## InfoBox()

Mostra una casella con un testo informativo

Il testo va sempre a capo a 45 colonne ed è centrato nel Terminale.
Il widget si ridimensiona in verticale secondo il contenuto, ma il Terminale del
vostro utente potrebbe essere solo 80x25. Avete circa 900 caratteri a
disposizione - non ci mettete Guerra e pace!

**Uso**: `InfoBox(text$, label$)`

- `text$`: Il testo da formattare
- `label$`: L'etichetta nella scheda del titolo del widget. Mettete una stringa vuota se non volete una scheda.

**Esempio:**

```
import stdlib_native: clear screen
a$ = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."
InfoBox(a$, "Lorem Ipsummmmm...")
inkey$ : exit
```

![](imgs/native_infobox.png)

## InvertString$()

"12345" restituisce "54321"

Adattato da una routine QuickBASIC di Matthew R. Usner

**Uso**: `a$ = InvertString$(StringToInvert$)`

**Esempio**: `clear screen: print InvertString$ ("abcdefghijklmnopqrstuvwxyz")`

## PrintAtInColor()

Stampa una stringa con i colori indicati in una posizione specifica

Questa routine usa il codice di colore ottenuto da `ColorSelector()`
oppure potete dare il codice a mano in questo punto

**Uso:** PrintAtInColor(x,y, code, text$)

**Esempio:** vedi `ColorSelector()`

Potete anche usare `PrintAtInColour()`, ma solo in CamelCase.

## PrintCentered()

Stampa una stringa centrata orizzontalmente sullo schermo, alla posizione verticale attuale del cursore.

Questo presuppone che il cursore sia sul margine sinistro.

Notate che l'intera riga viene sovrascritta.

**Uso:** `PrintCentered(astring$, revprint)`

* `revprint`: 0 (o omesso) per la stampa normale, 1 per la stampa inversa

Qualsiasi altro codice per `revprint` viene interpretato come un codice di colore ottenuto da `ColorSelector()`.

Accetta anche `PrintCentred()` ma solo in CamelCase.

**Esempio**

```
clear screen: import stdlib_native
PrintCentered("Abracadabra ABRACADABRA",0)
PrintCentered("Abracadabra ABRACADABRA",1)
PrintCentred("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printcentered.png)

## PrintInColor()

Stampa una stringa con i colori indicati nella posizione attuale del cursore

Questa routine usa il codice di colore ottenuto da `ColorSelector()`
oppure potete dare il codice a mano in questo punto

**Uso:** PrintInColor(code, text$)

**Esempio:** vedi `ColorSelector()`

Potete anche usare `PrintInColour()`, ma solo in CamelCase.

## PrintRight()

Stampa una stringa allineata a destra sullo schermo, alla posizione verticale attuale del cursore.

Questo presuppone che il cursore sia sul margine sinistro.

Notate che l'intera riga viene sovrascritta.

**Uso:** `PrintRight(thestring$, revprint)`

* `revprint`: 0 (o omesso) per la stampa normale, 1 per la stampa inversa

Qualsiasi altro codice per `revprint` viene interpretato come un codice di colore ottenuto da `ColorSelector()`.

**Esempio**

```
clear screen: import stdlib_native
PrintRight("Abracadabra ABRACADABRA",0)
PrintRight("Abracadabra ABRACADABRA",1)
PrintRight("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printright.png)

## Reverse$()

Inverte una stringa

ABCDE restituisce EDCBA

**Uso:** a$ = Reverse$(Text$)

**Esempio**

```
import stdlib_native
print Reverse$("this is a CLEAR case of reversion")
```

Adattato da una routine QuickBASIC di Matthew R. Usner

## RotateLeft$()

"1234567890" restituisce "2345678901"

Adattato da una routine QuickBASIC di Matthew R. Usner

**Uso**: a$ = RotateLeft$(text$)

## RotateRight()

"1234567890" restituisce "0123456789"

Adattato da una routine QuickBASIC di Matthew R. Usner

**Uso**: a$ = RotateRight$(text$)

## SolidBox()

Disegna sullo schermo una casella piena in stile RenkuOS

**Uso**: `SolidBox (Kolumn, Row, Width, Height, BoxColor$, Label$)`

- *Row*: 			Da dove cominciare la casella dall'alto, contando da 1 - lasciate spazio per la scheda gialla!
- *Kolumn*:	Da dove cominciare la casella da sinistra, contando da 1
- *Width*:	Larghezza della casella - usate TerminalWidth per essere sicuri di non
				scrivere oltre il bordo destro del terminale
- *Height*:	Altezza della casella - usate TerminalHeight per essere sicuri
- *BorderColor$*:	Il colore del bordo - Sono disponibili questi colori: "black", "blue", "green", "cyan", "red", "magenta", "white" e "reverse".
- *Label$*:  		L'etichetta della scheda gialla. Mettete una stringa vuota se non volete una scheda.

FALLISCE se il terminale è più piccolo di 80x25. Scusate, ma qui devo supporre dimensioni sensate.
Potreste voler mostrare un avviso che dica all'utente di ridimensionare il terminale.

Esempio:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
```
![](imgs/native_solidbox.png)

## ShadowBox()

Una casella senza cappello in colore INVERSO, usata per creare un'"ombra".

A me piace metterla una cella più in basso e due a destra rispetto alla casella
normale che verrà disegnata sopra, ma sperimentate e vedete cosa funziona per voi.

Sta meglio sugli sfondi chiari

**Uso**: `ShadowBox(Kolumn, Row, Width, Height)`

**Esempio**

```
#!  renkubasic
import stdlib_native: clear screen
ShadowBox (7,6,50,8)
SolidBox (5,5,50,8,"cyan", "An example"): inkey$
```

![](imgs/native_shadowbox.png)

## SlideL2RBottom()

Fa scorrere il testo da sinistra a destra partendo in basso a sinistra

**Uso:** `SlideL2RBottom(text$, inverse, delay)`

`text$`: testo da far scorrere
`inverse`: 0 per testo normale, 1 per colori invertiti
`delay`: attesa tra le lettere. Predefinita: 0,1 secondi

**NOTA**: Questa routine non scorre fino all'ultima cella in basso a destra,
per evitare che la riga di testo scorra verso l'alto

## SlideL2RTop()
Fa scorrere il testo da sinistra a destra partendo in alto a sinistra
## TeleType()

Scrive il testo lentamente

Stampa il testo un carattere alla volta cominciando dalla posizione attuale del
cursore. L'attesa tra un carattere e l'altro si misura in
millisecondi (millesimi di secondo (un'attesa di 1000 = 1 secondo). Se è
indicato un valore di zero o meno, l'attesa predefinita è di 50/1000 di secondo. Se
si preme un tasto durante il SUB, il resto della stringa viene stampato senza attesa.

**Uso:** TeleType(Text$, Delay)

+ `Text$`: testo da scrivere
+ `Delay`: attesa in millisecondi (predefinita 50)


**Esempio**

```
import stdlib_core: import stdlib_native: clear screen
a$ = LoremIpsum$()
TeleType(a$, 200)
TeleTypePlus(a$, 200)
inkey$
```
Adattato da una routine QuickBASIC di Matthew R. Usner

## TeleTypePlus()

Scrive il testo lentamente

Come TeleType, qui sopra, ma aumenta l'illusione che una persona stia scrivendo
dall'altra parte aggiungendo attese extra per spazi e punteggiatura. È una cosa
sottile.

## TextBox()

Mostra un file di testo

Questo comando mostra un file di testo usando
`less`, con `more` come ripiego.

Richiede che la libreria `stdlib_files` sia caricata

**Uso:** `TextBox(filename$)`

**Esempio**

```
import stdlib_core: import stdlib_native: import stdlib_files: clear screen
TextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

## TextInputBottom$()

Crea un widget in fondo al terminale in cui l'utente può scrivere una risposta

**Uso:** a$ = TextInputBottom$(text$, label$)

- `text$`: Il testo o la domanda da stampare nel widget
- `label$`: L'etichetta della scheda gialla. Mettete una stringa vuota se non volete una scheda.

**Esempio**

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

Crea un widget in cima al terminale in cui l'utente può scrivere una risposta.

**Uso:** a$ = TextInputTop$(text$)

- `text$`: Il testo o la domanda da stampare nel widget

Questo widget non ha mai un'etichetta gialla. L'ho provata, ma sembrava sciocco.

**Esempio**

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

Presenta la data attuale in un formato più amichevole per gli esseri umani.

Scusate, funziona solo in inglese, ma se volete mandarmi
delle traduzioni, fatelo.

**Uso**: `TodaysDate$(form)`

Se `form` vale zero (o è omesso), il risultato è
in un formato alfanumerico misto. Probabilmente
ha un nome.

```
print TodaysDate$(0)

Sunday, the 3rd of August, 2025
```

Se `form` ha un altro valore, la data è completamente
tradotta in parole. Questo può essere un po' più lento.

```
Print TodaysDate$(1)

Sunday, the third of August, 2025
```

## TriggerStrip()

Mette una striscia di una riga in fondo al Terminale, con fino a quattro 'pulsanti'

Può avere anche una seconda striscia facoltativa sopra, con le istruzioni.

**Uso:** `TriggerStrip(instructions$, trigger1$, trigger2$, trigger3$, trigger4$)`

- `instructions$`: Se c'è, viene usata per creare una seconda striscia sopra i pulsanti con istruzioni brevi.
- da `trigger1$` a `trigger4$`: Il testo dei `pulsanti`; se non vi servono tutti e quattro, per esempio se avete un solo pulsante OK, potete lasciare gli altri come stringhe vuote, partendo dal fondo!

**Esempi**

`TriggerStrip()` si può usare da sola

```
import stdlib_native: clear screen
TriggerStrip("How likely are you to use this widget?", "Certain", "Probably", "Possibly", "")
inkey$
```

![](imgs/native_triggerstrip.png)

oppure si può usare insieme a `InfoBox`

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

[Ritorno all'indice](../indice.html)

