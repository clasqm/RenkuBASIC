# Farbbezogene Unterprogramme

**Unterprogramme, die Text und Farben bearbeiten, über das hinaus, was `RenkuBASIC` leicht kann.**

Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:  
`import stdlib_color`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------

## Bold()

Schaltet den Fettmodus EIN und AUS

**Verwendung**: `Bold(mode)`

+ `mode`: 1 für EIN, 0 (oder weggelassen) für AUS

**WARNUNG**: Fetter Text ist in den Einstellungen des RenkuOS-Terminals
standardmäßig nicht aktiviert.

## ClearToBlack()

Leert den Bildschirm zu Schwarz - beachten Sie, dass spätere Ausgaben in den
Standardfarben dieses Terminals erfolgen, wenn Sie nicht ausdrücklich
PRINT COLOR-Anweisungen verwenden.

**Verwendung**: `ClearToBlack()`

## ClearToWhite()

Leert den Bildschirm zu Weiß - beachten Sie, dass spätere Ausgaben in den
Standardfarben dieses Terminals erfolgen, wenn Sie nicht ausdrücklich
PRINT COLOR-Anweisungen verwenden.

**Verwendung**: `ClearToWhite()`

## Inverse()

Schaltet den Inversmodus EIN und AUS  
(gleiche Wirkung wie `PRINT REVERSE`, aber ihn `reverse` zu nennen wäre Ärger
vorprogrammiert)

**Verwendung**: `Inverse(mode)`

+ `mode`: 1 für EIN, 0 (oder weggelassen) für AUS

## Underline()

Schaltet den Unterstreichungsmodus EIN und AUS

**Verwendung**: `Underline(mode)`

+ `mode`: 1 für EIN, 0 (oder weggelassen) für AUS


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

