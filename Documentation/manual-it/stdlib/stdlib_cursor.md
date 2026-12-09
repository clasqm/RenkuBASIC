# Sottoprogrammi per il cursore

**Gestiscono il cursore.**

Queste routine richiedono l'utilità *tput*. Fa parte del pacchetto `ncurses` e
dovrebbe essere già presente in un'installazione RenkuOS predefinita.

Certo, potete farlo con PRINT AT. Così è più facile. Tenete presente che `tput`
comincia a contare da 0,0 nell'angolo in alto a sinistra.

Per usare questa libreria mettete questi comandi presto nel vostro codice:

`import stdlib_core`  
`import stdlib_cursor`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------

## CursorBottom()

Sposta il cursore in basso a sinistra

**Uso**: `CursorBottom()`

## CursorDown()

Sposta il cursore in basso di x righe

**Uso**: `CursorDown(rows)`
## CursorDownOne()

Sposta il cursore in basso di 1 riga

**Uso**: `CursorDownOne()`

## CursorHide()

Nasconde il cursore

**Uso**: `CursorHide()`

## CursorHome()

Sposta il cursore in alto a sinistra (0,0)

**Uso**: `CursorHome()`

## CursorLeft()

Sposta il cursore a sinistra di x colonne

**Uso**: `CursorLeft(columns)`

## CursorLeftOne()

Sposta il cursore a sinistra di 1 colonna

**Uso**: `CursorLeftOne()`

## CursorRestore()

Ripristina la posizione del cursore. Serve solo dopo un `CursorSave()`

Notate che viene salvata in UN solo posto, quindi se ci sono programmi che la
usano insieme i risultati sono imprevedibili

**Uso**: `CursorRestore()`

## CursorRight()

Sposta il cursore a destra di x colonne

**Uso**: `CursorRight(columns)`

## CursorRightOne()

Sposta il cursore a destra di 1 colonna

**Uso**: `CursorRightOne()`

## CursorSave()

Salva la posizione del cursore. Poi usate `CursorRestore` per rimetterlo a posto.

Notate che viene salvata in UN solo posto, quindi se ci sono programmi che la
usano insieme i risultati sono imprevedibili

**Uso**: `CursorSave()`

## CursorShow()

Mostra il cursore.

**Uso**: `CursorShow()`

## CursorToColZero()

Sposta il cursore alla colonna zero (estrema sinistra)

**Uso:** `CursorToColZero()`

## CursorToLineZero()

Sposta il cursore alla riga zero (estrema sommità)

**Uso:** `CursorToLineZero()`

## CursorToMiddle()

Sposta il cursore al centro del Terminale

**Uso**: `CursorToMiddle()`

## CursorTop()

Un sinonimo di `CursorHome()`

Sposta il cursore in alto a sinistra (0,0)

**Uso**: `CursorTop()`

## CursorToXY()

Sposta il cursore alla posizione x, y (colonna, riga)

Notate che questa è la sequenza giusta, per quanto altri BASIC, e persino tput
stesso, insistano su (riga, colonna).

**Uso**: `CursorToXY(col, row)`

## CursorUp()

Sposta il cursore in alto di x righe

**Uso**: `CursorUp(rows)`
## CursorUpOne()

Sposta il cursore in alto di 1 riga

**Uso**: `CursorUpOne()`


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

