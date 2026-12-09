# Sottoprogrammi per shanty

**Mostrano vari widget grafici e prendono informazioni dall'utente.**

Queste routine richiedono l'utilità *shanty*. Non fa parte del
l'installazione predefinita di RenkuOS e va installata con il comando
``pkgman install shanty``
oppure impostata come dipendenza nel ``.PackageInfo.`` della vostra app.
Queste routine NON controllano se *shanty* è disponibile.

Per usare questa libreria mettete questi comandi presto nel vostro codice:

`import stdlib_core`  
`import stdlib_shanty`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------

## ShantyCalendar$()
Sceglie una data da un widget calendario

**Uso**: `a$ = ShantyCalendar$(Title$,Text$, year$, month$, day$)`

- `Title$`: Testo da mostrare nella barra del titolo
- `Text$`: Testo da mostrare nel widget
- `year$`: Anno predefinito, per esempio "1960"
- `month$`: mese predefinito, per esempio "2" o "02"
- `day$`: giorno predefinito, per esempio "11"

Tutti questi possono essere dati come stringhe vuote, e in quel caso si usano i
valori predefiniti incorporati. La data di partenza è oggi

Restituisce la data scelta in formato americano MM/DD/YY  
`--date-format` sembra non funzionare

**Esempio**

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyCalendar$ ("Date selector", "Pick a date", "1960", "2", "11")
```

![](imgs/shanty_date.png)

## ShantyColor$()

Mostra un selettore di colore

**Uso**: `a$ = ShantyColor$(Title$)`

- `Title$`: Testo da mostrare nella barra del titolo (può essere una stringa vuota)

Restituisce una stringa esadecimale con il codice del colore scelto

**Esempio**: `Print ShantyColor$("Pick a colour")`

## ShantyError()

Crea una finestra di dialogo con l'icona "Error" e un solo pulsante

**Uso**: `ShantyError (Text$)`

- Text$:	Testo da mostrare nella finestra

**Esempio**: `ShantyError ("This is an example of a Shanty error box\nNote how we can break it up with a LF")`

![](imgs/shanty_error.png)

## ShantyInfo()

Crea una finestra di dialogo con l'icona "info" e un solo pulsante

**Uso**: `ShantyInfo (Text$)`

- Text$:	Testo da mostrare nella finestra

**Esempio**: `ShantyInfo ("This is an example of a Shanty info box\nNote how we can break it up with a LF")`

![](imgs/shanty_info.png)

## ShantyNotify()

Mostra una notifica nell'angolo in basso a sinistra

**NON USATELA FINCHÉ SHANTY NON È STATO CORRETTO**

Per la cronaca, in Boxer funziona senza problemi

**Uso**: `ShantyNotify(Title$, Text$)`

DOCU - `Title$`: Testo da mostrare nella barra del titolo
DOCU - `Text$`: Testo da mostrare nel widget

## ShantyOpenFile$()

Apre il pannello dei file di Shanty in modalità apertura file. Si può scegliere un solo elemento.

**Uso**: `a$ = ShantyOpenFile$(Title$)`

- `Title$` - Il testo da stampare nella scheda del titolo.

**Restituisce**: Il nome del file scelto come stringa

**Esempio**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Pick a file"
print ShantyOpenFile$(FTitle$)
```

![](imgs/shanty_openfile.png)

## ShantyOpenFolder$()

Apre il pannello dei file di Shanty in modalità apertura directory. Si può scegliere un solo elemento.

**Uso**: `a$ = ShantyOpenFolder$(Title$)`

- `Title$` - Il testo da stampare nella scheda del titolo.

**Restituisce**: Il nome della directory scelta come stringa

**Esempio**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Pick a folder"
print ShantyOpenFolder$(DTitle$)
```

![](imgs/shanty_openfolder.png)

## ShantyQuestion()

Mostra una finestra di dialogo con due pulsanti

**Uso**: `a= ShantyQuestion(text$, yes$, no$)`

- `text$`: Il testo da mostrare
- `yes$`: Il testo sul pulsante Sì/OK (predefinito: Yes)
- `no$`: Il testo sul pulsante No/Cancel (predefinito: No)

**Restituisce**: 1 per Sì, 0 per No

**Esempio:**

```
import stdlib_shanty: clear screen
print ShantyQuestion("Is this a question?", "Yes", "No")
```
![](imgs/shanty_question.png)

## ShantySaveFile$()

Apre il pannello dei file di Shanty in modalità salvataggio file. Si può scegliere un solo elemento.

**Uso**: `a$ = ShantySaveFile$(Title$, DefName$)`

- `Title$` - Il testo da stampare nella scheda del titolo.
- `DefName$` - Nome di file predefinito da riempire.

**Restituisce**: Il nome del file scelto come stringa

**Esempio**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Save a file"
print ShantySaveFile$(FTitle$, "test.txt")
```

![](imgs/shanty_savefile.png)

## ShantySaveFolder$()

Apre il pannello dei file di Shanty in modalità salvataggio directory. Si può scegliere un solo elemento.

**Uso**: `a$ = ShantySaveFolder$(Title$, DefName$)`

- `Title$` - Il testo da stampare nella scheda del titolo.
- `DefName$` - Nome di file predefinito da riempire.

**Restituisce**: Il nome della directory scelta come stringa

**Esempio**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Create a folder"
print ShantySaveFolder$(DTitle$, "testing")
```

![](imgs/shanty_savefolder.png)

## ShantyScale10()

Mostra un widget con una scala scorrevole da 0 a 10

**Uso**: a= ShantyScale10(text$)

- `text$`: Il testo da stampare nel widget (predefinito: Adjust the scale value)

**Restituisce**: Il valore scelto come variabile numerica

Nota: premere Cancel restituisce 0

## ShantyScale100()

Mostra un widget con una scala scorrevole da 0 a 100

**Uso**: a= ShantyScale100(text$)

**Restituisce**: Il valore scelto come variabile numerica

- `text$`: Il testo da stampare nel widget (predefinito: Adjust the scale value)

Nota: premere Cancel restituisce 0

## ShantyTextInfo()

Mostra un file di testo. Non modificabile, pensato per mostrare file di aiuto e simili

**Uso**: `ShantyTextInfo(FileName$, Title$)`

- `FileName$`: Il file da mostrare
- `Title$`: Il testo nella barra del titolo

**Esempio**

```
#!  renkubasic
import stdlib_shanty
ShantyTextInfo ("stdlib_shanty.yab", "An Example")
```

![](imgs/shanty_textinfo.png)

## ShantyTextInfo$()

Mostra un file di testo. Come ShantyTextInfo(), ma modificabile.

**Restituisce**: il testo modificato come stringa.

**Uso**: `a$ = ShantyTextInfo(FileName$, Title$)`

- `FileName$`: Il file da modificare
- `Title$`: Il testo nella barra del titolo

## ShantyTextInput$()

Mostra un widget che permette all'utente di dare una riga di testo

**Uso**: `a$ = ShantyTextInput$(Title$, Text$, DefaultText$, hide)`

- `Title$`: Testo da mostrare nella barra del titolo
- `Text$`: Testo da mostrare nel widget
- `DefaultText$`: Testo da mostrare all'inizio nel campo di input
- `Hide`: 1 per nascondere il testo inserito, altrimenti 0

Tutti questi possono essere dati come stringhe vuote, e in quel caso si usano i
valori predefiniti incorporati.

**Esempio 1**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "This is a test of the shanty text input box", "some text")
```

![](imgs/shanty_textinput1.png)

**Esempio 2**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "Enter a password", "", 1)
```

![](imgs/shanty_textinput2.png)

## ShantyWarning()

Crea una finestra di dialogo con l'icona "Warning" e un solo pulsante

**Uso**: `ShantyWarning (Text$)`

- Text$:	Testo da mostrare nella finestra

**Esempio**: `ShantyWarning ("This is an example of a Shanty warning box\nNote how we can break it up with a LF")`

![](imgs/shanty_warning.png)


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

