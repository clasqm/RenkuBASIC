# 16\. Miscellanea

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------

## Sequenze di escape

Dentro un valore letterale di stringa, una barra rovesciata introduce un carattere
speciale. Queste sequenze vengono sostituite quando il programma viene letto,
quindi `len("\n")` è 1.


|Sequenza|Carattere                              |
|---|---|
|`\n`   |nuova riga                                |
|`\t`   |tabulazione                                    |
|`\v`   |tabulazione verticale                           |
|`\b`   |backspace                              |
|`\r`   |ritorno a capo                        |
|`\f`   |avanzamento di pagina                                   |
|`\a`   |campanello                                   |
|`\\`  |barra rovesciata                              |
|`\'`   |apice singolo                           |
|`\"`   |virgolette                           |
|`\xHEX`|il carattere con codice esadecimale HEX|

```basic
print "two\nlines"
print "a\ttab"
print "\x41 is A"
```
Poiché `\` è un carattere di escape, una barra rovesciata in un percorso va
raddoppiata. I percorsi di RenkuOS usano `/`, quindi questo conta soprattutto per
il testo che non è un percorso.

L'input letto con `input` o `line input` non è toccato dalle sequenze di escape:
solo le stringhe letterali lo sono.

![escape](../manual-images/16.0.png)

## Separatori e commenti

`:` separa le istruzioni su una riga:

```basic
a = 1 : b = 2 : print a + b
```
Esistono quattro stili di commento: `rem` e `//` in qualsiasi punto di una riga, e
`\#` e `'` solo come primissimo carattere di una riga. Un `\#` altrove è un numero
di file o un errore di sintassi, e un `'` altrove rende la riga un errore di
sintassi.

```basic
# a whole-line comment
' and a second one
rem another one
print "code" // and a trailing comment
```
`doc` (scritto anche `docu` o `documentation`) è un commento che il compilatore
raccoglie a parte, così la documentazione può stare dentro il programma; vedi il
[capitolo 8](08-Interazioni_con_il_sistema.html#documentazione-incorporata).

## Generare codice mentre il programma gira

RenkuBASIC può compilare ed eseguire codice che non era nel file, il che è utile
quando il codice viene dall'utente.

### compile

`compile(code$)` compila un pezzo di codice e lo rende parte del programma in
esecuzione. I sottoprogrammi compilati restano per tutta la vita del programma;
non c'è modo di toglierli.

```basic
compile("sub double(n):return n*2:end sub")
print double(21)
```
### execute e execute$

`execute(name$, args...)` chiama un sottoprogramma numerico il cui nome è in una
stringa; `execute$()` fa lo stesso per un sottoprogramma di stringa. È l'unico modo
per chiamare un sottoprogramma il cui nome non era noto quando il programma è stato
scritto, per esempio uno appena creato con `compile()`.

```basic
compile("sub addit(a,b):return a+b:end sub")
print execute("addit", 2, 3)
print execute$("greet$", "Renku")
sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Quasi sempre dovreste scrivere direttamente il nome del sottoprogramma; usate
`execute` quando il nome è un dato.

## nano

`nano file$` apre `file$` nell'editor di testo nano nella finestra Terminal
attuale. Senza argomento, `nano` avvia l'editor senza file caricato. Se il
programma non ha una finestra Terminal (un programma grafico), si apre una nuova
finestra Terminal. `nano` restituisce 0 in caso di successo e 1 in caso di
errore; `x = nano` è valido.

```basic
x = nano "notes.txt"
if (x <> 0) print "nano did not start"
```

## expander

`expander file$` apre `file$` in Expander, lo strumento per archivi di RenkuOS
(`/boot/system/apps/Expander`). Senza argomento apre Expander senza file
caricato. `expander` restituisce 0 in caso di successo e 1 in caso di errore;
`x = expander` è valido.

```basic
x = expander "archive.zip"
```

## screenblanker

`screenblanker` attiva subito lo screensaver attuale di RenkuOS. Funziona su
tutto lo schermo, non solo su un Terminale, e lo screensaver può metterci un
momento a restituire il controllo. `screenblanker` restituisce 0 in caso di
successo e 1 in caso di errore; `x = screenblanker` è valido.

```basic
x = screenblanker
if (x <> 0) print "could not start the screen saver"
```

## screenshot destination$

`screenshot destination$` fa una schermata di tutto lo schermo e la salva come
file PNG. La parola chiave restituisce 0 in caso di successo e 1 in caso di
errore; sia `screenshot destination$` sia `x = screenshot destination$` sono
validi.

- Se `destination$` è `"clipboard"`, la schermata va negli appunti di sistema in
  formato PNG.
- Se `destination$` è un percorso di file, la schermata viene salvata in quel
  file. Il formato è sempre PNG: un'altra estensione viene tolta e `.png` viene
  aggiunto quando serve.
- Se `destination$` è vuoto, si apre un pannello dei file. Parte dalla directory
  del desktop e propone il nome `screenshot.png`.

```basic
x = screenshot tempdir$ + "/desktop.png"
if (x <> 0) print "screenshot failed"
screenshot "clipboard"
```

Il comando `screenshot x1, y1 to x2, y2, bitmap$` del
[capitolo 15](15-Gestione_multimediale.html#screenshot) copia invece parte del
desktop in una variabile bitmap.

## stylededit

`stylededit file$` apre `file$` in StyledEdit
(`/boot/system/apps/StyledEdit`). Senza argomento, `stylededit` apre StyledEdit
senza file caricato. Non viene fatto alcun controllo del tipo di file su
`file$`. StyledEdit parte come programma esterno, e controllo e fuoco tornano
al programma RenkuBASIC. `stylededit` restituisce 0 in caso di successo e 1 in
caso di errore; `x = stylededit` è valido.

```basic
x = stylededit "notes.txt"
```

## lpe

`lpe file$` apre `file$` nell'editor di testo Pe
(`/boot/system/apps/Pe/Pe`). Senza argomento, `lpe` apre Pe senza file
caricato. Non viene fatto alcun controllo del tipo di file su `file$`. Pe parte
come programma esterno, e controllo e fuoco tornano al programma RenkuBASIC.
`lpe` restituisce 0 in caso di successo e 1 in caso di errore; `x = lpe` è
valido.

```basic
x = lpe "notes.txt"
```

## pdf

`pdf file$` apre `file$` nel visualizzatore PDF predefinito del sistema. Senza
argomento, `pdf` apre il visualizzatore senza file caricato. Non viene fatto alcun
controllo del tipo di file su `file$`. Il visualizzatore parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `pdf` restituisce 0
in caso di successo e 1 in caso di errore. Restituisce anche 1 se non è definita
un'applicazione predefinita per i file PDF; `x = pdf` è valido.

```basic
x = pdf "manual.pdf"
```

## html

`html file$` apre `file$` nel visualizzatore `text/html` predefinito del sistema.
È l'applicazione impostata per aprire i file HTML, non l'applicazione impostata
per aprire gli URL. Senza argomento, `html` apre il visualizzatore senza file
caricato. Non viene fatto alcun controllo del tipo di file su `file$`. Il
visualizzatore parte come programma esterno, e controllo e fuoco tornano al
programma RenkuBASIC. `html` restituisce 0 in caso di successo e 1 in caso di
errore. Restituisce anche 1 se non è definita un'applicazione predefinita per i
file HTML; `x = html` è valido.

```basic
x = html "page.html"
```

I comandi per i documenti qui sotto cercano un programma in un elenco fisso.
Usano il programma preferito se esiste. Se non esiste, provano ripiego1, poi
ripiego2 e così via. Eseguite `renkubasic --fallbacks` per stampare l'elenco di
tutti i comandi per i documenti e dei loro programmi preferiti e di ripiego.

## docx

`docx file$` apre `file$` nel primo programma del suo elenco che esiste:

1. preferito: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. ripiego1: `/boot/system/apps/Calligra/Words`
3. ripiego2: `/boot/system/apps/PureWriter/PureWriter`
4. ripiego3: `/boot/system/apps/Ixel`

Senza argomento, `docx` apre il programma senza file caricato. Non viene fatto
alcun controllo del tipo di file su `file$`. Il programma parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `docx` restituisce
0 in caso di successo e 1 in caso di errore. Restituisce anche 1 se nessun
programma dell'elenco esiste; `x = docx` è valido.

```basic
x = docx "report.docx"
```

## xlsx

`xlsx file$` apre `file$` nel primo programma del suo elenco che esiste:

1. preferito: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. ripiego1: `/boot/system/apps/Calligra/Sheets`
3. ripiego2: `/boot/system/apps/Atomo123/Atomo123`

Senza argomento, `xlsx` apre il programma senza file caricato. Non viene fatto
alcun controllo del tipo di file su `file$`. Il programma parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `xlsx` restituisce
0 in caso di successo e 1 in caso di errore. Restituisce anche 1 se nessun
programma dell'elenco esiste; `x = xlsx` è valido.

```basic
x = xlsx "sheet.xlsx"
```

## pptx

`pptx file$` apre `file$` nel primo programma del suo elenco che esiste:

1. preferito: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. ripiego1: `/boot/system/apps/Calligra/Stage`

Senza argomento, `pptx` apre il programma senza file caricato. Non viene fatto
alcun controllo del tipo di file su `file$`. Il programma parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `pptx` restituisce
0 in caso di successo e 1 in caso di errore. Restituisce anche 1 se nessun
programma dell'elenco esiste; `x = pptx` è valido.

```basic
x = pptx "slides.pptx"
```

## odt

`odt file$` apre `file$` nel primo programma del suo elenco che esiste:

1. preferito: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. ripiego1: `/boot/system/apps/Calligra/Words`
3. ripiego2: `/boot/system/apps/PureWriter/PureWriter`
4. ripiego3: `/boot/system/apps/Zwriter`

Senza argomento, `odt` apre il programma senza file caricato. Non viene fatto
alcun controllo del tipo di file su `file$`. Il programma parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `odt` restituisce
0 in caso di successo e 1 in caso di errore. Restituisce anche 1 se nessun
programma dell'elenco esiste; `x = odt` è valido.

```basic
x = odt "document.odt"
```

## ods

`ods file$` apre `file$` nel primo programma del suo elenco che esiste:

1. preferito: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. ripiego1: `/boot/system/apps/Calligra/Sheets`
3. ripiego2: `/boot/system/apps/Atomo123/Atomo123`

Senza argomento, `ods` apre il programma senza file caricato. Non viene fatto
alcun controllo del tipo di file su `file$`. Il programma parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `ods` restituisce
0 in caso di successo e 1 in caso di errore. Restituisce anche 1 se nessun
programma dell'elenco esiste; `x = ods` è valido.

```basic
x = ods "sheet.ods"
```

## odp

`odp file$` apre `file$` nel primo programma del suo elenco che esiste:

1. preferito: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. ripiego1: `/boot/system/apps/Calligra/Stage`

Senza argomento, `odp` apre il programma senza file caricato. Non viene fatto
alcun controllo del tipo di file su `file$`. Il programma parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `odp` restituisce
0 in caso di successo e 1 in caso di errore. Restituisce anche 1 se nessun
programma dell'elenco esiste; `x = odp` è valido.

```basic
x = odp "slides.odp"
```

## odg

`odg file$` apre `file$` nel primo programma del suo elenco che esiste:

1. preferito: `/boot/system/apps/LibreOffice/LibreOffice Draw`
2. ripiego1: `/boot/system/apps/Calligra/Karbon`

Senza argomento, `odg` apre il programma senza file caricato. Non viene fatto
alcun controllo del tipo di file su `file$`. Il programma parte come programma
esterno, e controllo e fuoco tornano al programma RenkuBASIC. `odg` restituisce
0 in caso di successo e 1 in caso di errore. Restituisce anche 1 se nessun
programma dell'elenco esiste; `x = odg` è valido.

```basic
x = odg "drawing.odg"
```

## xcf

`xcf file$` apre `file$` in GIMP. Senza argomento, `xcf` apre GIMP senza file
caricato. Non viene fatto alcun controllo del tipo di file su `file$`. GIMP parte
come programma esterno, e controllo e fuoco tornano al programma RenkuBASIC.
`xcf` restituisce 0 in caso di successo e 1 in caso di errore. Restituisce anche
1 se `gimp` non può partire; `x = xcf` è valido.

```basic
x = xcf "image.xcf"
```

## psd

`psd file$` apre `file$` in GIMP. Senza argomento, `psd` apre GIMP senza file
caricato. Non viene fatto alcun controllo del tipo di file su `file$`. GIMP parte
come programma esterno, e controllo e fuoco tornano al programma RenkuBASIC.
`psd` restituisce 0 in caso di successo e 1 in caso di errore. Restituisce anche
1 se `gimp` non può partire; `x = psd` è valido.

```basic
x = psd "image.psd"
```

## Parole riservate

Ogni nome di comando e di funzione è una parola chiave e non si può usare come nome
di variabile. L'elenco completo è nell'[Appendice A](Appendice-A.html); i nomi su
cui è più facile inciampare sono `to`, `at`, `color`, `count`, `text`, `line`,
`set`, `get`, `send`, `save`, `new`, `add`, `remove`, `sort`, `select`, `expand`,
`collapse` e `scale`, che sembrano parole comuni finché il compilatore non li
rifiuta come variabili.

I nomi di funzione che finiscono in `$` sono distinti da quelli numerici: `get` e
`get$` sono due funzioni diverse, e una variabile può chiamarsi `getter$` perché
non è una parola chiave.

Sono riservati anche alcuni identificatori che sembrano variabili: `argument`,
`debug`, `fatal`, `infolevel`, `library`, `main`, `note`, `os`, `screen`,
`screenheight`, `screenwidth`, `version`, `warning`, più i nomi dei tasti
restituiti da `inkey$` e da `keyboard message$()` come `up`, `down`, `left`,
`right`, `home`, `end`, `ins`, `del`, `esc`, `enter`, `backspace`, `tab`, `scrnup`,
`scrndown` e da `f1` a `f24`.

## Cose varie

- `to` è sia il limite superiore nei cicli `for` sia il separatore tra due punti
  nei comandi di disegno: `draw line 10,10 to 100,100, "Main"`.
- `;` alla fine di `print` sopprime la nuova riga; `,` passa alla tabulazione
  successiva.
- `\--` come unico argomento di una voce di menu o di un menu a comparsa è una
  linea separatrice.
- Un programma può cominciare con una riga shebang,
  `\#!/boot/system/bin/renkubasic`, per essere eseguito direttamente da un
  Terminale; il `\#` deve essere il primo carattere.

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

