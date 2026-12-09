# Sottoprogrammi per i colori

**Sottoprogrammi che gestiscono il testo e i colori oltre a quello che `RenkuBASIC` può fare facilmente.**

Per usare questa libreria mettete questo comando presto nel vostro codice:  
`import stdlib_color`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------

## Bold()

Attiva e disattiva il grassetto

**Uso**: `Bold(mode)`

+ `mode`: 1 per attivare, 0 (o omesso) per disattivare

**ATTENZIONE**: Il testo in grassetto non è attivo di default nelle impostazioni del Terminale di RenkuOS.

## ClearToBlack()

Pulisce lo schermo rendendolo nero - notate che le scritture successive saranno nei colori predefiniti di quel terminale, a meno che non abbiate cura di usare istruzioni PRINT COLOR specifiche.

**Uso**: `ClearToBlack()`

## ClearToWhite()

Pulisce lo schermo rendendolo bianco - notate che le scritture successive saranno nei colori predefiniti di quel terminale, a meno che non abbiate cura di usare istruzioni PRINT COLOR specifiche.

**Uso**: `ClearToWhite()`

## Inverse()

Attiva e disattiva la modalità inversa  
(stesso effetto di `PRINT REVERSE`, ma chiamarla `reverse` sarebbe cercare guai)

**Uso**: `Inverse(mode)`

+ `mode`: 1 per attivare, 0 (o omesso) per disattivare

## Underline()

Attiva e disattiva la sottolineatura

**Uso**: `Underline(mode)`

+ `mode`: 1 per attivare, 0 (o omesso) per disattivare


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

