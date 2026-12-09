# Sottoprogrammi per kdialog

**Mostrano vari widget grafici e prendono informazioni dall'utente.**

Queste routine richiedono l'utilità *kdialog*. Non fa parte
dell'installazione predefinita di RenkuOS e va installata con il comando
`pkgman install kdialog` o `pkgman install kdialog_kf6`, secondo come sono
impostate le vostre app KDE,
oppure impostata come dipendenza nel `.PackageInfo.` della vostra app.
Queste routine NON controllano se *kdialog* è disponibile.

Le finestre KDE compaiono in TUTTI gli spazi di lavoro. Se questo comportamento
non vi piace, esplorate qualche altra libreria.


Per usare questa libreria mettete questo comando presto nel vostro codice:  
`import stdlib_kdialog`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------

## KdlgErrorBox()

La casella di messaggio di base di kdialog, con l'icona STOP

**Uso**: `KdlgErrorBox(Title$, Text$)`
- Title$ Viene stampato nella scheda del widget. Può essere una stringa vuota.
Text$ Viene stampato nel corpo del widget

Non restituisce niente

**Esempio**: `KdlgErrorBox("Test1", "This is a test of the kdialog\nerror function in RenkuBASIC.")`

![](imgs/kdialog_errorbox.png)

## KdlgImgBox()

Mostra un file immagine in un widget

**Uso**: `KdlgImgBox (Title$, Picture$)`

- Title$  Viene stampato nella scheda del widget. Può essere una stringa vuota.
- Picture$  Viene stampato nel corpo del widget. Dovete dare il
percorso completo. Servono anche le estensioni. Provato su PNG e
JPG. Tenete presente che questa è la traduzione immagini di KDE,
non quella nativa di RenkuOS. Non esagerate con formati di immagine strani.

Ridimensionate le immagini prima di mostrarle! Questa è una routine sempliciotta che
mostra l'immagine pixel per pixel.

Non restituisce niente

**Esempio**: KdlgImgBox ("This is a test", "/boot/home/Desktop/Documents/Images/CAM_1528.png")

![](imgs/kdialog_imgbox.png)

## KdlgMsgBox()

La casella di messaggio di base di kdialog, con l'icona INFO

Uso: `KdlgMsgBox(Title$, Text$)`
- Title$ Viene stampato nella scheda del widget. Può essere una stringa vuota.
Text$ Viene stampato nel corpo del widget

Non restituisce niente

**Esempio**: `KdlgMsgBox("Test1", "This is a test of the kdialog\nmsgbox function in RenkuBASIC.")`

## KdlgNotify()

Crea una casella di messaggio temporanea in ALTO A SINISTRA dello schermo,
per un periodo limitato o finché non si clicca su di essa.

**Uso**: `KdlgNotify (Text$, duration)`

- `Text$` -  Viene stampato nel corpo del widget
- `duration` - secondi per cui il widget resta, 0 per restare sullo schermo finché non si clicca.

**Esempio 1**: `KdlgNotify("This is a test", 5)`  
**Esempio 2**: `KdlgNotify("This is a test", 0)`

## KdlgSorrryBox()

La casella di messaggio di base di kdialog, con l'icona WARNING

Uso: `KdlgSorrryBox(Title$, Text$)`
- Title$ Viene stampato nella scheda del widget. Può essere una stringa vuota.
Text$ Viene stampato nel corpo del widget

Non restituisce niente

**Esempio**: `KdlgSorrryBox("Test1", "This is a test of the kdialog\nsorrry function in RenkuBASIC.")`

## KdlgTextBox()

Mostra un file di testo in un widget

**Uso**: `KdlgTextBox (Title$, Textfile$)`

- **Title$** - Viene stampato nella scheda del widget. Può essere una stringa vuota.
- **Textfile$** - file che viene stampato nel widget

**Esempio**: `KdlgTextBox ("Programming Inception", "bsnj_kdialog.yab"))`

![](imgs/kdialog_textbox.png)

## KdlgWarningYesNo()

Mostra un widget con una domanda e i pulsanti Sì e No. Come KdlgYesNo(), ma con un'icona diversa

**Uso:** `KdlgWarningYesNo(text$, title$, yes$, no$)`

- `text$`: La domanda stampata sul widget. Obbligatoria
- `title$`: Il testo stampato nella scheda del titolo (predefinito: Kdialog)
- `yes$`: Il testo sul pulsante Sì (predefinito: Yes)
- `no$`: Il testo sul pulsante No (predefinito: No)

**Restituisce:** 1 per sì, 0 per no

## KdlgYesNo()

Mostra un widget con una domanda e i pulsanti Sì e No

**Uso:** `KdlgYesNo(text$, title$, yes$, no$)`

- `text$`: La domanda stampata sul widget. Obbligatoria
- `title$`: Il testo stampato nella scheda del titolo (predefinito: Kdialog)
- `yes$`: Il testo sul pulsante Sì (predefinito: Yes)
- `no$`: Il testo sul pulsante No (predefinito: No)

**Restituisce:** 1 per sì, 0 per no

**Esempio**

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "", "", "") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno.png)

Ma come risponderebbe uno che non parla inglese? Rendiamolo un po' più facile da
usare (e divertente!):

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "Language check", "Of Course!!", "?????") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno1.png)


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

