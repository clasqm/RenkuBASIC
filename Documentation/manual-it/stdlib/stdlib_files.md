# Sottoprogrammi per i file

**Sottoprogrammi che ottengono informazioni sui file o li gestiscono.**

Tenete presente che se c'è anche solo la minima possibilità che il nome del file
contenga spazi, dovete metterlo tra virgolette, per esempio
`a$ = chr$(34) + "/boot/home/Desktop/New text file" + chr$(34)`.

Per usare questa libreria mettete questo comando presto nel vostro codice:  
`import stdlib_files`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------

## BaseName$()

Ottiene un nome di file togliendo i componenti di directory iniziali.

**Uso:** `a$ = BaseName(filename$)`

**Esempio**

```
import stdlib_files:clear screen
print BaseName$("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## ByteCount()

Restituisce un numero con il numero di byte di un file

**Uso**: `a = ByteCount(File$)`

## CharCount()

Restituisce un numero con il numero di caratteri di un file

**Uso**: `a = CharCount(File$)`

## DirectoryExists()

Verifica se esiste una directory.

**Uso**: DirectoryExists(File$)

Restituisce: 1 per sì, 0 per no

## ExecutableFileExists()

Verifica se esiste un file eseguibile.

**Uso**: ExecutableFileExists(File$)

Restituisce: 1 per sì, 0 per no

## FileExists()

Verifica se esiste un file.

**Uso**: FileExists(File$)

Restituisce: 1 per sì, 0 per no

## Killfile()

Cancella un file

**Uso**: KillFile(filename$)

No, non farò una versione per cancellare un mucchio di file. La possibilità di
trovare spazi nei nomi dei file è troppo da gestire. Provate un ciclo FOR...NEXT.

## LineCount()

Restituisce un numero con il numero di righe di un file

**Uso**: `a = LineCount(File$)`

## MakeFileExecutable()
Rende un file eseguibile

**Uso**: `MakeFileExecutable(File$)`

## MakeFileReadable()
Rende un file eseguibile

**Uso**: `MakeFileReadable(File$)`

## MakeFileWritable()
Rende un file eseguibile

**Uso**: `MakeFileWritable(File$)`

## MakeFileUnUnExecutable()
Rende un file eseguibile

**Uso**: `MakeFileUnUnExecutable(File$)`

## MakeFileUnUnReadable()
Rende un file eseguibile

**Uso**: `MakeFileUnUnReadable(File$)`

## MakeFileUnUnWritable()
Rende un file eseguibile

**Uso**: `MakeFileUnUnWritable(File$)`

## RemoveExtension$()

Toglie l'estensione di un file

Può essere utile come primo passo quando volete cambiare l'estensione di un file,
anche se non sapete quale sia.

I dotfile (file che cominciano con un punto, di solito usati per la configurazione
e le impostazioni) e i file senza un punto nel nome NON vengono cambiati, perché in
entrambi i casi otterreste una stringa vuota.

Notate che questa routine non rinomina davvero il file: lo fa il vostro codice. Vi
dà solo il nome del file senza l'estensione.

**Uso** `a$ = RemoveExtension$(filename$)`

**Restituisce:** `filename$` con l'estensione tolta.

**Esempio**

```
import stdlib_files:clear screen
print RemoveExtension$("stdlib_files.yab")
print RemoveExtension$("stdlib_files.yab") + ".bas"
print RemoveExtension$("/boot/home/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## SymlinkExists()

Verifica se esiste un collegamento simbolico.

**Uso**: SymlinkExists(File$)

Restituisce: 1 per sì, 0 per no

## WordCount()

Restituisce un numero con il numero di parole di un file

**Uso**: `a = WordCount(File$)`


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

