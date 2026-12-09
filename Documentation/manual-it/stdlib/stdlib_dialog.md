# Sottoprogrammi per dialog

**Mostrano vari widget di testo e prendono informazioni dall'utente.**

Queste routine richiedono l'utilità *dialog*. Non fa parte
dell'installazione predefinita di RenkuOS e va installata con il comando
`pkgman install dialog`
oppure impostata come dipendenza nel `.PackageInfo.` della vostra app.
Le routine NON controllano se `dialog` è disponibile.

Purtroppo la versione RenkuOS di dialog ha un difetto che crea una linea nera
subito dopo che il widget è disegnato, e a volte anche una linea bianca in più.
L'unico modo per evitarlo è rendere l'intero
widget a schermo intero, cosa che non funziona per tutti. Se potete convivere con
questo, `dialog` è il gruppo di widget più veloce da usare (tranne quelli di
`bsnji_native`, gomito gomito, occhiolino occhiolino).

Se volete cambiare i colori dei widget di `dialog`, dovrete
scrivere il vostro file `dialogrc`.

I widget di dialog conoscono il mouse!

I sottoprogrammi in `RenkuBASIC` distinguono le maiuscole, ma questa libreria
accetta NOMEDELPROGRAMMA, nomedelsottoprogramma o NomeDelSottoprogramma. Quest'ultima
forma, nota come CamelCase, è l'originale e sarà la più veloce,
le altre due di solito rimandano a essa. Questa situazione durerà solo per questo
periodo introduttivo - quando arriveremo a `RenkuBASIC` 1.0, l'ottimizzazione delle
librerie sarà una priorità e sopravviverà solo la forma CamelCase.

Per usare questa libreria mettete questi comandi presto nel vostro codice:  
`import stdlib_core`  
`import stdlib_dialog`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------
## DialogClear()
Pulisce lo schermo con i colori predefiniti di `dialog`.

È già compreso in molte di queste routine, ma farlo due volte non fa male.

## DialogEditBox$()
Apre un'interfaccia di lettura e modifica del testo a tutto Terminale

Restituisce una stringa con il testo modificato (l'utente ha premuto OK) o
una stringa vuota (l'utente ha annullato).

*Uso*: `a$ = DialogEditBox$(FileToEdit$, Title$, editable)`

- `FileToEdit$` deve esistere già, altrimenti dà un errore.
- `Title$` può essere una stringa vuota
- editable : 1 per sì, 0 per no

**Esempio**

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
a$ =  DialogEditBox$("testdialog.bas", "testing 1 2 3", 0)
```

![](imgs/dialog_editbox.png)

## DialogInfoBox()

Mostra un messaggio ed esce subito.

**Uso**: `DialogInfoBox(text$)`

**Restituisce**: niente

## DialogInputBox$()

Mostra una casella con un messaggio e un'area di 1 riga in cui scrivere una risposta.

**Uso**: `a$ = DialogInputBox$(text$, ok$, cancel$)`

- `text$`: testo da scrivere nel widget
- `ok$`: testo del pulsante OK (predefinito OK)
- `cancel$`: testo del pulsante Cancel (predefinito Cancel

**Esempio**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogInputBox$("Write a line of text here.")
```

![](imgs/dialog_inputbox.png)

## DialogMsgBox()

Mostra una casella di messaggio

**Uso**: `DialogMsgBox(text$, ok$)`

- `text$`: La domanda
- `ok$`: Etichetta del pulsante OK (predefinito "Yes")
 
**Esempio**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogMsgBox("Help, I am being kept prisoner in a dialog factory!", "So what?")
```

![](imgs/dialog_msgbox.png)

## DialogPasswordBox$()

Mostra una casella con un messaggio e un'area di 1 riga in cui scrivere una risposta nascosta.

**Uso**: `a$ = DialogPasswordBox$(text$, ok$, cancel$)`

- `text$`: testo da scrivere nel widget
- `ok$`: testo del pulsante OK (predefinito OK)
- `cancel$`: testo del pulsante Cancel (predefinito Cancel

**Esempio**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogPasswordBox$("Type your password (will not be displayed):")
```

![](imgs/dialog_passwordbox.png)

## DialogTailBox()

Mostra le ultime dieci righe di un file e riflette i cambiamenti di quel file

Questa routine mostra le ultime dieci righe di un file di testo in una casella e,
se delle righe vengono aggiunte alla FINE di quel file, mostra i
cambiamenti. In pratica l'equivalente `dialog` del comando `tail -s`.

Può essere utile se il programma tiene un file di log o genera altri
tipi di informazioni interne sull'avanzamento.

RenkuBASIC non ha una routine equivalente per `dialog --tailboxbg`, ma
costruirne una da questo codice non dovrebbe essere troppo difficile.

**Uso**: `DialogTailBox(filename$)`

**Esempio**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTailBox("/boot/home/Desktop/readme.md")
```

![](imgs/dialog_tailbox.png)

## DialogTextBox()

Mostra una casella con il contenuto di un file di testo

**Uso**: `DialogTextBox(filename$)`

**Esempio**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

![](imgs/dialog_textbox.png)

## DialogYesNo()

Mostra una finestra di dialogo con un testo (di solito una domanda) e le opzioni
per rispondere sì o no.

**Uso**: `a = DialogYesNo(text$, yes$, no$)`

- `text$`: La domanda
- `yes$`: Etichetta del pulsante Yes (predefinito "Yes")
- `no$`: Etichetta del pulsante No (predefinito "No")

La prima lettera MAIUSCOLA delle variabili yes$ e no$ diventa il tasto di
scelta rapida di quei pulsanti, quindi assicuratevi che siano diverse.

**Restituisce**: 1 per Sì, 0 per No

**Esempio**:

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
print DialogYesNo("Will you help me escape from captivity in the dialog factory?", "Don't think so", "Yeah, OK")

```

![](imgs/dialog_yesno.png)


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

