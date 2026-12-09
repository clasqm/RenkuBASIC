# Sottoprogrammi per RenkuOS

**Usano utilità incluse in un'installazione predefinita di RenkuOS.**

Notate che questo cambia tra le versioni di RenkuOS e le routine possono spostarsi tra
`stdlib_renkuos` e `stdlib_repo` per seguire questo movimento. Inoltre
c'è una certa sovrapposizione tra questa libreria e `stdlib_core`.
Queste routine sono più legate alla GUI e specifiche di RenkuOS, mentre `stdlib_core`
è più legata al sistema. Comunque la situazione è fluida e le routine possono
spostarsi tra queste librerie nelle prime fasi dello sviluppo di RenkuBASIC.

Per usare questa libreria mettete questi comandi presto nel vostro codice:  
`import stdlib_core`  
`import stdlib_renkuos`

------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------
DOCU ## Attributi

### AddAttr()

Aggiunge un attributo esteso a un file.

Funziona solo per gli attributi di stringa: se volete aggiungere un altro tipo di
attributo dovrete adattare la vostra subroutine da questa.

**Uso**: `AddAttr (attr$,value$, file$)`

### ListAttr$()

Ottiene tutti gli attributi di un file in una sola stringa delimitata da LF

**Uso**: `ListAttr$(File$)`

### RmAttr()

Toglie un attributo esteso da un file

Funziona solo per gli attributi di stringa: se volete togliere un altro tipo di
attributo dovrete adattare la vostra subroutine da questa.

**Uso**: `RmAttr (attr$, file$)`

## BePDF

### OpenBePDF(), OPENBEPDF(), openbepdf()

Apre il visualizzatore di documenti BePDF.

### OpenBePDFWithFile(a$)

Apre il visualizzatore di documenti BePDF con un file caricato.

## Depot

Accedono al sistema dei pacchetti di RenkuOS, sia l'app grafica sia l'utilità da riga di comando

### InstallPackage()

Installa un pacchetto specifico con tutte le sue dipendenze

**Uso**: `InstallPackage(pkgname$)`

### OpenRenkuOSDepot()

Apre l'applicazione grafica RenkuOSDepot

**Uso**: `OpenRenkuOSDepot()`


### OpenSoftwareUpdater()

Apre l'applicazione grafica SoftwareUpdater

**Uso**: `OpenSoftwareUpdater()`

### UpdatePackages()

Aggiorna tutto il sistema senza grafica.

**Uso**: UpdatePackages()

## Desklink

### DesklinkAdd()

Aggiunge temporaneamente un collegamento a un programma o a un file nella barra della Deskbar.

Il collegamento resta nella barra della Deskbar finché non riavviate il computer
o non lo togliete con `DesklinkRemove()`.

**Uso**: `DesklinkAdd(filename$")`

- `filename$`: Il percorso completo del file o del programma che volete mettere nella Deskbar

**Esempio**: `DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

### DesklinkRemove()

Toglie una voce dalla barra della Deskbar.

**Uso**: DesklinkRemove(text$)

Questo toglie la voce della barra della Deskbar il cui nome corrisponde a `text$`.
Qui non date il percorso completo.

Se usate l'esempio dato sopra,  
`DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`  
allora potete togliere quella voce con  
`DesklinkRemove("TODO")`

Eseguite `desklink --list` nel Terminale per vedere l'elenco attuale delle voci.

## Expander

### OpenExpander()

Apre l'utilità di decompressione Expander.

### OpenExpanderWithFile(a$)

Apre l'utilità di decompressione Expander con un file caricato.

## Icon-O-Matic

### OpenIconOMatic()

Apre il programma di disegno vettoriale Icon-O-matic.

### OpenIconOMaticWithFile(a$)

Apre il programma di disegno vettoriale Icon-O-matic con un file caricato.

## Nano

### OpenNano()

Apre l'editor di testo nano in questo terminale.

### OpenNanoNewTerm()
Apre l'editor di testo nano in un nuovo terminale.
### OpenNanoWithFile(a$)

Apre l'editor di testo nano in questo Terminale con un file caricato.

### OpenNanoNewTermWithFile(a$)

Apre l'editor di testo nano in un nuovo Terminale con un file caricato.

## Notify()

Invia una notifica attraverso il server delle notifiche di RenkuOS.

**Uso:** `Notify(text$)`

- `text$`: Il contenuto della notifica.

Le notifiche spariscono dopo dieci secondi o quando ci si clicca sopra.

## Pe

### OpenPe()

Apre l'editor di testo Pe.

### OpenPeWithFile(a$)

Apre l'editor di testo Pe con un file caricato.

## PlayAudio

### PlayAudio()

Riproduce qualsiasi file audio che MediaPlayer sappia gestire

Blocca il programma finché non ha finito.

**Uso**: PlayAudio (File$)

### PlayAudioAnd()

Riproduce qualsiasi file audio che MediaPlayer sappia gestire,
ma in un processo separato, così il resto del programma continua.

Adatto soprattutto ai piccoli bip e boati di un programma.

**Uso**: PlayAudioAnd (File$)

## ScreenBlanker()

Attiva subito lo screensaver di RenkuOS attualmente scelto.
Riguarda tutto lo schermo, non solo il Terminale.
Può volerci un secondo per riprendere il controllo

## Screenshot

Routine per lavorare con le schermate

### ScreenshotToClipboard()

Fa una schermata della finestra attuale (compresi i bordi, ma non il puntatore del mouse) e la salva negli appunti in formato PNG.

Attenzione: se volete incollare il risultato in un programma grafico,
sappiate che le soluzioni native come ArtPaint lo gestiscono meglio di
quelle esterne come GIMP.

**Uso**: `ScreenshotToClipboard()`

**Esempio**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToClipboard()
```

### ScreenshotToDisk()

Fa una schermata della finestra attuale (compresi i bordi, ma non il puntatore del mouse) e la salva su disco in formato PPM.

**Uso**: ScreenshotToDisk(path_to_ppm_file$)

Se non date un percorso, il file viene salvato come `/boot/home/Desktop/RenkuBASIC_screenshot.ppm`

**Perché PPM?**

PPM è un formato un po' oscuro di questi tempi, ma ha il
vantaggio di essere una rappresentazione puramente ASCII della grafica.
(potrebbe servirvi ritoccare le impostazioni nelle Preferenze DataTranslations).
Mi piace nascondere la grafica PPM nelle istruzioni DATA, cosa che non si può fare
con nessun altro formato.

**Esempio**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToDisk("")
```

## SetVolume()

Regola o silenzia il livello sonoro del sistema

**Uso**: `SetVolume(vol$)`

vol$ può essere uno tra

- `m`: silenzia
- `u`: toglie il silenzio
- `t`: alterna il silenzio
- `i`: aumenta di 3 dB
- `d`: diminuisce di 3 dB

**Esempio:** `SetVolume ("m")`

## StyledEdit

### OpenStyledEdit()

Apre l'editor di testo StyledEdit.

### OpenStyledEditWithFile(f$)

Apre l'editor di testo StyledEdit con un file caricato.


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

