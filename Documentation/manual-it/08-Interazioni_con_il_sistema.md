# 8\. Interazioni con il sistema

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------


## Eseguire altri programmi

### system()

`system(command$)` passa un comando alla shell e restituisce il suo codice di
uscita. L'output del comando non viene mostrato; usate `system$()` se lo volete.
`sys()` è un sinonimo di `system()`.

```basic
if (system("mkdir " + dir$) <> 0) error "could not create the directory"
```
### system$()

`system$()` esegue un comando e restituisce tutto il suo output come una sola
stringa, compresa la nuova riga finale. `shell()`, `sys$()` e `shell$()` sono
sinonimi di `system$()`. `chomp$()` toglie quella nuova riga (vedi
il [capitolo 3](03-Stringhe.html#chomp)).

```basic
print "Today is ", chomp$(system$("date"))
```
Alcuni comandi Posix hanno opzioni proprie che sopprimono la nuova riga.

**launch**

`launch file$` apre un file con l'applicazione che RenkuOS associa al suo tipo.
Funziona anche con un URL o un indirizzo di posta elettronica.

```basic
launch "https://wayofrenkuos.miraheze.org"
```
## Data e ora

### date$

`date$` (senza parentesi) restituisce una stringa a larghezza fissa di sei campi
separati da trattini: numero del giorno della settimana (0 = domenica), numero del
mese, giorno del mese, anno a quattro cifre, nome abbreviato del giorno della
settimana e nome abbreviato del mese.

```basic
dim f$(6)
n = split(date$, f$(), "-")
print f$(4), "-", f$(2), "-", f$(3)
```
### time$

`time$` (o `time$()`) restituisce quattro campi separati da trattini: ore, minuti,
secondi e il numero di secondi dall'avvio del programma. I primi tre hanno due
cifre, completate con lo zero.

```basic
print "The time is ", left$(time$, 8)
```
### sleep, pause e wait

`sleep n`, `pause n` e `wait n` sono tre nomi dello stesso comando: aspetta `n`
secondi, dove `n` può essere frazionario. Un `sleep` non si può interrompere, ma
`inkey$(n)` aspetta un tasto per al massimo `n` secondi (vedi il
[capitolo 7](07-Stampa_sulla_console.html#inkey)).

```basic
print "Please wait ..."
sleep 1.5
print "done"
```
## Terminare e fallire

### exit

`exit` ferma subito il programma. `exit n` restituisce anche il codice di uscita
`n` alla shell.

```basic
print "leaving now"
exit 1
```
### error

`error message$` stampa un errore di RenkuBASIC con il numero di riga attuale e
ferma il programma. Usatelo per rifiutare input o stati impossibili.

```basic
a = 12
if (a > 10) error "value out of range: " + str$(a)
```
### iscomputeron

`iscomputeron` vale 1 finché il computer è acceso. Esiste per i cicli senza fine
che dovrebbero sembrare strani; in pratica, usate `while (1)` invece.

```basic
while (iscomputeron)
    sleep 1
wend
```
## peek, peek$ e poke

### peek

`peek` legge numeri dall'interprete e dal sistema. Il suo argomento sceglie che
cosa leggere:


|Argomento                       |Restituisce                                            |
|---|---|
|`peek(n)`                      |il prossimo byte del file aperto `n`                     |
|`"screenwidth"`, `"screenheight"`|dimensione del terminale in caratteri, dopo `clear screen`  |
|`"desktopwidth"`, `"desktopheight"`|dimensione del desktop in pixel                             |
|`"menuheight"`                 |altezza della barra dei menu in pixel                          |
|`"scrollbarwidth"`             |larghezza di una barra di scorrimento verticale in pixel                         |
|`"tabheight"`                  |altezza di una scheda in una vista a schede in pixel                         |
|`"argument"`                   |numero di argomenti rimasti per il programma           |
|`"isbound"`                    |sempre 0 in RenkuBASIC, che non ha programmi collegati|
|`"version"`                    |il numero di versione principale                           |
|`"loudness"`                   |il volume attuale del sistema                          |
|`"error"`                      |il numero dell'ultimo errore di `open`/`seek` (vedi sotto)|

```basic
print "Desktop: ", peek("desktopwidth"), "x", peek("desktopheight")
```
### peek$()

`peek$` legge stringhe:


|Argomento             |Restituisce                                  |
|---|---|
|`peek$("os")`        |il nome del sistema operativo, `RenkuOS`|
|`peek$("version")`   |la stringa completa della versione                  |
|`peek$("infolevel")` |`debug`, `note`, `warning`, `error` o `fatal`|
|`peek$("error")`     |una descrizione dell'ultimo errore di `open`/`seek`|
|`peek$("library")`   |la libreria in cui si trova questa istruzione         |
|`peek$("env", name$)`|il valore di una variabile d'ambiente     |
|`peek$("argument")`  |il prossimo argomento dato al programma   |
|`peek$("refsreceived")`|il file con cui è stato aperto un file di dati     |
|`peek$("loudness")`  |il volume come stringa                   |

```basic
while (peek("argument"))
    print peek("argument"), ": ", peek$("argument")
wend
```
Gli argomenti sono quelli dati dopo il file del programma: in
`renkubasic app.yab one two`, `peek$("argument")` restituisce `one` e poi `two`, e
`peek("argument")` conta alla rovescia da 2. Usatelo per le opzioni della riga di
comando:

```basic
print "Hello, ", peek$("argument")
```
### poke

`poke` cambia cose che `peek` può leggere:

- `poke "infolevel", "debug"` cambia quanto riferisce l'interprete;
- `poke #n, byte` scrive un byte nel file aperto `n`.

```basic
poke "infolevel", "note"
print "notes are now shown"
poke "infolevel", "warning"
```
### peek e poke con i file

`peek(n)` restituisce il prossimo byte del file `n` e sposta la posizione in
avanti; `eof(n)` vi dice quando non resta nulla. `poke #n, value` scrive un byte.
Così si copia un file byte per byte, e così si gestiscono i file binari aperti con
una modalità `b` (vedi il [capitolo 6](06-Gestione_dei_file.html)).

```basic
open "a.txt" for reading as 1
open "b.txt" for writing as 2
while (not eof(1))
    poke #2, peek(1)
wend
close -2
```
### Errori di open e seek

Quando `open` o `seek` si usano come condizione, un guasto non ferma il programma,
e `peek("error")` (un numero) o `peek$("error")` (un messaggio) lo spiegano.


|Codice|Significato                            |
|---|---|
|2   |quel numero di file è già in uso |
|3   |modalità di file non valida              |
|4   |non si è potuto aprire il file            |
|5   |troppi file aperti                |
|9   |numero di stream non valido              |
|10  |`seek` non ha potuto posizionare il file   |
|11  |`seek` su un file che non è aperto    |
|12  |modalità di `seek` diversa da `begin`, `end` o `here`|

```basic
if (open(1, "missing.txt") = 0) print peek$("error")
```
## Gli appunti

### clipboard copy e clipboard paste$

`clipboard copy text$` mette una stringa negli appunti di sistema, sostituendo
quello che c'era. `clipboard paste$` restituisce il contenuto degli appunti come
stringa.

```basic
clipboard copy "written by RenkuBASIC"
print clipboard paste$
```
## File e directory

Queste funzioni lavorano sui file per nome invece che attraverso stream numerati,
e completano i comandi del [capitolo 6](06-Gestione_dei_file.html). Tutte
restituiscono stringhe.

### Costanti di directory e currentdir$

RenkuBASIC imposta queste costanti di stringa in sola lettura all'avvio. Il
programma non può modificarle. Ogni percorso arriva senza barra finale e senza
nuova riga finale.

|Costante|Valore|
|---|---|
|`programdir$`|la directory che contiene il programma attuale, per esempio `/boot/home/Desktop`; vuota in modalità diretta|
|`startdir$`|la directory da cui è stato avviato il programma; vuota in modalità diretta|
|`bindir$`|la directory che contiene l'eseguibile `renkubasic`|
|`syslibdir$`|la directory che contiene la libreria `librenkubasic.so`|
|`userlibdir$`|la directory che contiene le librerie RenkuBASIC, come le librerie standard|
|`desktopdir$`|la directory del desktop (`B_DESKTOP_DIRECTORY`)|
|`trashdir$`|la directory del cestino di sistema (`B_TRASH_DIRECTORY`)|
|`tempdir$`|la directory temporanea di sistema (`B_SYSTEM_TEMP_DIRECTORY`)|

La modalità diretta consiste nell'eseguire RenkuBASIC senza un file di
programma. `currentdir$` è una variabile di stringa, non una costante. Contiene
la directory attiva, come `chomp$(system$("pwd"))`, e viene riletta ogni volta
che la usate. Se un programma le assegna un valore, l'uso successivo restituisce
ancora la directory attiva. Tutti questi nomi non distinguono maiuscole e
minuscole.

```basic
print "program: ", programdir$
print "started in: ", startdir$
print "now in: ", currentdir$
print "temp: ", tempdir$
```


|Funzione                          |Restituisce                                                      |
|---|---|
|`BFILE_SIZE$(file$)`              |la dimensione di un file, per esempio `12.5 KB`                           |
|`BDIR_SIZE$(path$)`               |la dimensione totale di una directory                                |
|`BFILE_COPY$(source$, destination$)`|`3:File copied` se riesce, altrimenti un codice di errore e un messaggio|
|`BFILE_LINK$(target$, link$)`     |`3:Symlink created: ...`, altrimenti un codice di errore e un messaggio|
|`BFILE_DIR_EXISTS$(path$)`        |`1` se il file o la directory esiste, `0` se no              |
|`BFILE_DELETE$(path$)`            |`1` se il file o la directory vuota è stato cancellato, `0` se no   |

### BFILE\_SIZE$()

```basic
print "size: ", BFILE_SIZE$("/boot/system/bin/renkubasic")
```
### BDIR\_SIZE$()

```basic
print "home directory: ", BDIR_SIZE$("/boot/home")
```
### BFILE\_COPY$()

```basic
print BFILE_COPY$("a.txt", "b.txt")
```
### BFILE\_LINK$()

```basic
print BFILE_LINK$("/boot/home/a.txt", "/boot/home/b.txt")
```
### BFILE\_DIR\_EXISTS$()

```basic
if (BFILE_DIR_EXISTS$("/boot/home") = "1") print "home exists"
```
### BFILE_DELETE$()

```basic
print BFILE_DELETE$("/boot/home/old.txt")
```
## Attributi dei file

RenkuOS memorizza gli attributi accanto al contenuto di un file. I comandi
`attribute` li leggono e li scrivono; il nome dell'attributo può contenere un
namespace come `Media:Width`.

### attribute set

`attribute set type$, name$, value$, file$` imposta un attributo, sostituendolo se
esiste. Il tipo è uno tra `String`, `Int`, `i8`, `u8`, `i16`, `u16`, `i32`,
`u32`, `i64`, `u64`, `Double`, `Float`, `Mime`, `Bool` o `Time`.

```basic
attribute set "String", "MyApp:Comment", "written by RenkuBASIC", "notes.txt"
```
### attribute get$

`value$ = attribute get$ name$, file$` restituisce un attributo come stringa. Un
nome vuoto restituisce l'elenco di tutti gli attributi e dei loro tipi; nome vuoto
e nome di file vuoto restituiscono la directory del programma.

```basic
print attribute get$ "", "notes.txt"
```
### attribute get

`value = attribute get name$, file$` restituisce il valore numerico di un
attributo, che per gli attributi `Bool` è 1 o 0.

```basic
if (attribute get "BEOS:PREF_APP", "notes.txt") print "has a preferred app"
```
### attribute clear

`attribute clear name$, file$` cancella un attributo.

```basic
attribute clear "MyApp:Comment", "notes.txt"
```
## Thread

### thread get

`id = thread get option$, program$` trova un programma in esecuzione. Con
`"teamid"` il programma è una riga di comando completa; con `"threadid"` è un nome
di programma. La funzione restituisce -1 se non trova nulla.

```basic
print thread get "teamid", "/boot/system/bin/renkubasic"
```
### thread remove

`thread remove option$, id` uccide un team o un thread e restituisce 1 se riesce.
Questo può far cadere il sistema: usatelo solo quando sapete quello che fate.

```basic
id = thread get "teamid", "/boot/home/kamikaze.yab"
print thread remove "teamid", id
```
## Localizzazione

Questi comandi traducono le stringhe del programma nella lingua dell'utente
usando i file di catalogo.

### localize

`localize` attiva la traduzione automatica per le stringhe di finestre, widget e
menu; `localize catalog$` indica il catalogo da usare, per esempio
`x-vnd.myprogram`.

```basic
localize "x-vnd.myprogram"
window open 100,100 to 300,200, "Win", "Win"
window close "Win"
```
I cataloghi stanno in `/boot/system/data/locale/catalogs` (installati) o in
`/boot/home/config/non-packaged/data/locale/catalogs` (durante lo sviluppo), in
una directory con il nome del catalogo, con un file per lingua come `en.catalog` e
`de.catalog`. Ogni riga di un catalogo ha la stringa originale e la sua
traduzione, entrambe tra virgolette:

```
# English        German
"File"           "Datei"
"Quit"           "Beenden"
```
### localize stop

`localize stop` disattiva di nuovo la traduzione automatica. I widget possono non
funzionare bene finché la localizzazione non viene riattivata, quindi usatelo solo
per un buon motivo.

```basic
localize stop
print "untranslated from here on"
```
### translate$()

`translate$(text$)` traduce una stringa usando il catalogo attivo. Usatela per i
messaggi che tornano già tradotti, come i messaggi dei menu.

```basic
print translate$("File")
```
### language$

`language$` restituisce la lingua attuale del sistema come codice di due
lettere, per esempio `en`, `de` o `fr`. Usatelo per scegliere messaggi o file
tradotti.

```basic
a$ = language$
if (a$ = "de") print "Hallo"
```
### LANGUAGE_AVAILABLE$()

`LANGUAGE_AVAILABLE$(option$)` elenca le lingue installate. `"code"` dà codici
come `en-EN`, `"realname"` dà nomi come `English (Europe)`, e `"CD_with_index"` o
`"RN_with_index"` mettono un numero davanti a ogni voce.

```basic
print LANGUAGE_AVAILABLE$("code")
```
### TIMEZONES_AVAILABLE$ e DEFAULTTIMEZONE

`TIMEZONES_AVAILABLE$` elenca i fusi orari noti al sistema. `DEFAULTTIMEZONE`
restituisce il fuso orario attuale come numero.

```basic
print DEFAULTTIMEZONE
```
## Documentazione incorporata

### doc

`doc` comincia un commento che viene raccolto invece che ignorato: il testo finisce
nell'array `docu$()`, e `renkubasic -doc program.yab` lo stampa. Sono accettati
anche `docu` e `documentation`.

```basic
doc  This program adds two numbers.
doc  It is an example of embedded documentation.
input "First: ", a
input "Second: ", b
print a + b
```
### docu$()

`docu$()` contiene la documentazione raccolta, una riga per voce, a partire
dall'indice 1. `arraysize(docu$(), 1)` dà il numero di righe.

```basic
for i = 1 to arraysize(docu$(), 1)
    print docu$(i)
next i

docu  A line of documentation.
```

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

