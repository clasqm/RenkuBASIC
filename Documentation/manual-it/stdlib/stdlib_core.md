# Sottoprogrammi di base

**Sottoprogrammi legati al sistema**

Per usare questa libreria mettete questo comando presto nel vostro codice:
`import stdlib_core`

C'è una certa sovrapposizione tra questa libreria e `stdlib_renkuos`.
Queste routine sono più legate al sistema, mentre `stdlib_renkuos`
è più legata alla GUI e specifica di RenkuOS. Comunque la situazione
è fluida e le routine possono spostarsi tra queste librerie nelle
prime fasi dello sviluppo di RenkuBASIC.

Per usare questa libreria mettete questo comando presto nel vostro codice:  
`import stdlib_core`  

----------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------
## BrightnessDown()

Riduce la luminosità dello schermo del 10%

**Uso**: `BrightnessDown()`

## BrightnessMid()

Imposta la luminosità dello schermo al 50%

**Uso**: `BrightnessMid()`

## BrightnessUp()

Aumenta la luminosità dello schermo del 10%

**Uso**: `BrightnessUp()`

## CatTextfile$()

Prende il contenuto di un file di testo e lo assegna a una variabile

Un'alternativa ad aprire un file con OPEN, leggerlo riga per riga e poi chiuderlo con CLOSE.

**Uso**: a$ = `CatTextfile$(filename$)`

## ClearKeyboard()
Svuota il buffer della tastiera per aiutare a evitare tasti premuti per caso.
Adattato da una routine QuickBASIC di Matthew R. Usner

**Uso**: `ClearKeyboard()`

Richiede CLEAR SCREEN

## DateISO$()

Restituisce l'output del comando `date` di RenkuOS in formato ISO8601,
che è diverso dal formato nativo di RenkuBASIC.

Notate che questo restituisce l'ora del vostro **orologio hardware**.
Se è impostato su GMT/UTC invece che sull'ora locale, è quello che otterrete.

**Uso:** a$ = DateISO$()

**Esempio**

```
import stdlib_core: clear screen
print date$
print DatePosix$()
print DateISO$()
inkey$
```

![](imgs/core_date.png)

## GetKey$()

Sostituto di INKEY$
INKEY$ non funziona nella versione attuale di RenkuBASIC.
C'è qualche incompatibilità tra la versione attuale di
ncurses e il codice yab. Le indagini continuano, ma fino a
quando non è risolto, potete usare questo. I tasti rilevabili sono:
ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz
1234567890 ~`!@#$%^&*()_+{}[]|\:";'<>,.?/
f1 .. f12 (su alcune tastiere serve il tasto Fn)
esc tab scrndown (cioè PgDown) scrnup (cioè PgUp) enter

**Uso**: `a$ = GetKey$(timeout)`

## GetLanguage$()

Ottiene la lingua attuale del sistema, per esempio en, de, fr ... .

**Uso**: `a$ = GetLanguage()`

## DatePosix$(), DATEPOSIX$(), dateposix$()

Restituisce l'output predefinito del comando `date` di RenkuOS, che
è in un formato diverso da quello nativo di RenkuBASIC.

**Uso:** a$ = DatePosix$()

**Esempio:** vedi `DateISO$()` qui sopra

## FindTempDir$()

Trova la directory TMP di RenkuOS (nel tempo è stata spostata)

**Uso**: `a$ = FindTempDir$()`

Altre directory standard che si possono trovare adattando questa
routine sono elencate in:  
[file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which](file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which)  
oppure  
[https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which](https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which)

## FreeFile()

Restituisce il numero di file libero più basso

**Uso**: `handle = FreeFile() : open file.txt for writing as #handle`

## InCount()

Restituisce quante volte una sottostringa si trova dentro una stringa.

Mentre `INSTR()` vi dice se (e dove) si trova una sottostringa,
`InCount` vi dice quante volte si trova.

**Uso**: `a = InCount(Searchthis$, LookForThis$)`

**Esempio**: `print InCount("abracadabra", "bra")`

Adattato da una routine QuickBASIC di Matthew R. Usner

## InTerminal()

Stabilisce se il programma gira in un Terminale o no

**Uso**: `a = InTerminal()`

Restituisce 1 se gira in un Terminale, 0 se no

Usate questo **PRIMA** di `CLEAR SCREEN` per stabilire se il programma gira in un
terminale. `CLEAR SCREEN` fa cadere il programma se gira senza terminale.

## KillProgram()

Per i nostri scopi, questo uccide un intero programma, per
esempio MediaPlayer o WebPositive, e TUTTE le sue finestre,
anche se il comando kill sottostante può scendere più in dettaglio.

**Uso**: `KillProgram(Program$)`

## LaunchMe()

Apre qualsiasi programma del sistema, o qualsiasi file nel suo programma predefinito.

(Non si può chiamare OPEN: RenkuBASIC lo usa già)

**Uso**: `LaunchMe(pathname$)`

**Esempio**: `LaunchMe("/boot/system/apps/Otter-Browser/Otter-Browser")`

## LoremIpsum()

Stampa testo di riempimento. Nota: nessun LF alla fine

**Uso**: `LoremIpsum()`

## LoremIpsum$()

Salva il testo di riempimento in una variabile di stringa

**Uso**: `a$ = LoremIpsum$()`

## MkTempDir$()
Crea una directory temporanea con l'utilità standard `mktemp` di RenkuOS, e ne restituisce il nome.

La directory temporanea avrà la forma /tmp/tmp.XXXXXXXXXX,
dove XXXXXXXXXX è una sequenza alfanumerica casuale.

**Uso**: `a$ = MkTempDir$()`

## MkTempFile$()
Crea un file temporaneo con l'utilità standard `mktemp` di RenkuOS, e ne restituisce il nome.

Il file temporaneo avrà la forma /tmp/tmp.XXXXXXXXXX,
dove XXXXXXXXXX è una sequenza alfanumerica casuale.

**Uso**: `a$ = MkTempFile$()`

## MountAllVolumes()

Monta in lettura e scrittura tutti i volumi montabili

**Uso**: `MountAllVolumes()`

## MountVolume()

Monta in lettura e scrittura un volume indicato

**Uso**: `MountVolume(vol$)`

## MountVolumeRO()

Monta in sola lettura un volume indicato

**Uso**: `MountVolumeRO(vol$)`

## NetworkIsUp()

Fa il ping al server DNS di Google per vedere se la rete funziona.

Fallirà se Google è giù, ma in quel caso la civiltà è crollata
e avete problemi più grossi! Godetevi l'apocalisse.

Se la vostra rete è davvero giù, questo può bloccare il programma per qualche secondo.

**Uso**: `if NetworkIsUp() do something ...`

Restituisce 1 se la rete funziona, 0 se no.
## ReadLink$()

Dà il percorso reale di un collegamento simbolico

**Uso**: `a$ = ReadLink$(link$)`

**Esempio**

```
import stdlib_core: clear screen
print ReadLink$("/boot/system/lib/libamd.so.2")

Output is: /boot/system/lib/libamd.so.2.4.6
```
## ScreenMode$()

Ottiene le proprietà dello schermo dello spazio di lavoro attuale di RenkuOS

**Uso**: `a$ = ScreenMode$()`

**Restituisce**: una stringa con le informazioni seguenti, separate da spazi:

dimensione x, dimensione y, profondità di colore, frequenza

Usate TOKEN o SPLIT per prendere il pezzo che vi serve, poi VAL per trasformarlo in
un valore numerico.

## SetType()
Imposta il tipo MIME di un file

**Uso**: SetType (type$, file$)

## ShutDown()

Spegne o riavvia il computer

Mostra una finestra di dialogo spegni/riavvia/annulla

**Uso:** `ShutDown()`

## StripLF$()

Se una funzione o un sottoprogramma restituisce una stringa con un LF indesiderato
alla fine (non dovrebbe, ma ...) questo lo toglie.
Controlla anche le terminazioni CR se leggete dati da file DOS/Windows.
Anche STRIP (o RSTRIP) incorporato lo fa, ma forse volete
tenere gli spazi e le tabulazioni?

**Uso**:	`a$ = StripLF$(Other_Function)`  
oppure  
`a$ = Other_Function(parameters)`  
`a$ = StripLF$(a$)`

Questa routine si usa molto nelle altre librerie.

## SwitchToWorkspace()

Passa allo spazio di lavoro indicato (da 0 a 31, NON da 1 a 32)

**Uso**: `SwitchToWorkspace(space)`

se provate a passare a uno spazio di lavoro che non esiste, non succede nulla

## SysInfo$()

Ottiene informazioni sul sistema.

Ottiene informazioni sul sistema dall'utilità `sysinfo`, in una stringa davvero
grande delimitata da LF.

**Uso**: a$ = SysInfo$()

## TermHeight()

Un'alternativa a `peek("screenheight")`

La trovo un po' più affidabile, soprattutto con Konsole

**Uso**: `a = TermHeight()`

## TermSizeWarning()

Avvisa l'utente se il Terminale è troppo piccolo.

Una finestra di Terminale o Konsole si può ridimensionare fino a dimensioni
davvero ridicole. Alcuni comandi di RenkuBASIC (in particolare i comandi "box" di
`stdlib_native`) presuppongono un Terminale di almeno 80x25. Sono solo valori
predefiniti sensati.

Questa routine, se la chiamate presto nel programma (ma dopo `clear screen`),
chiede all'utente di ridimensionare il Terminale almeno a quella dimensione.

**Uso:** `TermSizeWarning()`

**Esempio:**

```
import stdlib_core: clear screen
TermSizeWarning()
```

## TermWidth()

Un'alternativa a `peek("screenwidth")`

La trovo un po' più affidabile, soprattutto con Konsole

**Uso**: `a = TermWidth()`

## UnmountVolume()

Smonta un volume indicato

**Uso**: `UnmountVolume(vol$)`

## Vmstat$()

Ottiene informazioni sul sistema.

Ottiene informazioni sul sistema dall'utilità `vmstat`, in una grande stringa
delimitata da LF, in quest'ordine:

- memoria massima
- memoria libera
- memoria necessaria
- memoria della cache dei blocchi
- spazio di swap massimo
- spazio di swap libero
- page fault

**Uso**: a$ = Vmstat$()

## Uname$()

Ottiene informazioni sul sistema.

Ottiene informazioni sul sistema dall'utilità `uname`, in una grande stringa, in
quest'ordine:

- nome del kernel
- nome del nodo di rete
- versione del kernel
- versione del kernel
- macchina
- processore
- sistema operativo

Sulla mia macchina dà:  
`RenkuOS shredder 1 hrev57937+129 Dec 10 2024 21:49 x86_64 x86_64 RenkuOS`

Un po' ripetitivo, ma potete usare SPLIT o TOKEN per prendere i pezzi che vi
servono davvero.


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

