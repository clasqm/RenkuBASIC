# Fremde Unterprogramme

**Verwenden fremde Programme im RenkuBASIC-Code.**

Diese Unterprogramme nutzen Dienstprogramme, die nicht mit einer
Standardinstallation von RenkuOS geliefert werden und nicht aus dem
RenkuOSPorts-Repository installiert werden können, sondern von einer fremden
Website geladen und möglicherweise kompiliert werden müssen,
**oder** die mit RenkuBASIC geliefert werden. Anweisungen folgen für jede
Routine.

Sie müssen sicherstellen, dass Ihr Benutzer die zugrunde liegenden
Dienstprogramme hat.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:

`import stdlib_core`  
`import stdlib_foreign`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------
## Banner()

Zeigt großen Text

Das ist eine einfachere Alternative zu `figlet` und `toilet` und verwendet das
mitgelieferte Dienstprogramm `stdlib_banner`. Den ursprünglichen Quellcode
finden Sie [hier](https://github.com/UffeJakobsen/sysvbanner). Die ursprüngliche
Lizenz gilt weiter.

Wenn Sie Ihr Programm verteilen, müssen Sie diese ausführbare Datei mit
verteilen.

**Verwendung**: Banner (text$)

## ButtonBox()

Erzeugt ein Fenster mit einer Spalte von Schaltflächen

Erzeugt und zeigt dynamisch eine Reihe von Schaltflächen in einem GTK3-Fenster,
die jeweils beim Drücken einen Befehl ausführen.

**Verwendung**: `ButtonBox(label$, buttons$)`

+ `label$`: Der Text im gelben Tab. Leerzeichen sind erlaubt.
+ `buttons$`: Eine Zeichenkette mit abwechselnden Schaltflächentiteln und Befehlen, getrennt durch Leerzeichen.

**Beispiel**

```
import stdlib_core: import stdlib_foreign
ButtonBox("This is a test", "Editor StyledEdit Browser WebPositive Updater SoftwareUpdater")
```

![](imgs/foreign_buttonbox.png)

`ButtonBox()` verwendet das Dienstprogramm `sgt`. Sie können es
[hier](https://sourceforge.net/projects/misc-RenkuOS-utilities-and-ports/files/sgt/)
laden, und der Quellcode ist
[hier](https://github.com/ngpaladi/simple-gtk-tools). Die ursprüngliche Lizenz
gilt weiter.

`ButtonBox()` *wird* einige Fehlermeldungen in Ihrem Terminal ausgeben. Das ist
nicht die Schuld des Programms, sondern der GTK-Implementierung von RenkuOS.
Zeichnen Sie Ihren Bildschirm nach dem Aufruf dieses Dienstprogramms neu!

## Rain()

Ein Bildschirmschoner für das Terminal

**Verwendung**: `Rain()`

Drücken Sie q, um den Bildschirmschoner zu beenden

Rain verwendet das mitgelieferte Dienstprogramm `stdlib_rain`. Den
ursprünglichen Quellcode finden Sie
[hier](https://github.com/nkleemann/ascii-rain). Wenn Sie Ihr Programm
verteilen, müssen Sie diese ausführbare Datei mit verteilen.

## Suck()

Suck leert den Bildschirm des Terminals auf lustige Weise, indem es alles in die
Mitte des Bildschirms „saugt“. Eine Alternative zum Befehl CLS.

Suck verwendet das mitgelieferte Dienstprogramm `stdlib_suck`. Den
ursprünglichen Quellcode finden Sie
[hier](http://mama.indstate.edu/users/ice/progs.html). Wenn Sie Ihr Programm
verteilen, müssen Sie diese ausführbare Datei mit verteilen.

**Verwendung**: `Suck()`


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

