# RenkuBASIC Benutzerhandbuch

RenkuBASIC ist ein BASIC-Interpreter für RenkuOS. Er basiert auf yab, das
wiederum auf yabasic basiert; die Sprache ist weitgehend mit beiden kompatibel,
und dieses Handbuch beschreibt RenkuBASIC so, wie es heute ist.

Jedes Kapitel erklärt eine Gruppe verwandter Schlüsselwörter und Funktionen.
Jeder Eintrag nennt die Syntax, die Wirkung des Befehls und ein kurzes Programm,
das Sie in einer `.yab`-Datei speichern und mit `renkubasic` starten können.
Beispiele verwenden nach Möglichkeit nur Funktionen, die früher im Handbuch
erklärt wurden; wo das nicht möglich ist, verweist der Text auf das Kapitel, das
sie erklärt.

## Kapitel

1.  [Einleitung](01-Einleitung.html) \- Programme starten, die Sprache auf einen
    Blick, Kommentare, Variablen, Direktmodus.
2.  [Zahlen](02-Zahlen.html) \- Arithmetik, numerische Funktionen,
    Bitoperationen, Zufallszahlen und Zahlenumwandlung.
3.  [Zeichenketten](03-Zeichenketten.html) \- Zeichenkettenvariablen, Verknüpfen
    und Vergleichen von Zeichenketten, Ausschneiden und Suchen von Text,
    Umwandlung und Formatierung.
4.  [Schleifen, Bedingungen und Unterprogramme](04-Schleifen_und_Bedingungen.html)
    \- `if`, `switch`, die Schleifenanweisungen, `goto`, `gosub`, `sub` und
    Bibliotheken.
5.  [Felder und Daten](05-Felder.html) \- `dim`, Feldverweise, `data`/`read`,
    Feldgrenzen und Löschen von Feldern.
6.  [Dateiverwaltung](06-Dateiverwaltung.html) \- Öffnen, Lesen und Schreiben von
    Dateien, `eof`, `seek`, `tell` und Dateiattribute.
7.  [Bildschirmausgabe und Eingabe](07-Bildschirmausgabe.html) \- `print`,
    `input`, Formatierung mit `using`, Bildschirmfarben und Cursorposition,
    `inkey$`.
8.  [Systeminteraktionen](08-Systeminteraktionen.html) \- andere Programme
    starten, Datum und Uhrzeit, Warten, `peek`/`poke`, die Zwischenablage,
    Dateifunktionen, Lokalisierung und eingebettete Dokumentation.
9.  [Hinweise und Dateifenster](09-Hinweise_und_Dateifenster.html) \- `alert` und
    `filepanel`.
10. [Fenster](10-Fenster.html) \- Programmfenster öffnen, schließen und
    steuern, und Nachrichten von ihnen empfangen.
11. [Ansichten und Zeichnen](11-Ansichten.html) \- Views, Boxviews, Canvas,
    Split- und Tab-Views und die `draw`-Befehle.
12. [Widgets](12-Widgets.html) \- Schaltflächen, Kontrollkästchen, Schieberegler,
    Textfelder und die anderen einzelnen Steuerelemente.
13. [Listenwidgets](13-Listenwidgets.html) \- Listboxen, Dropboxen, Columnboxen
    und Treeboxen.
14. [Menüs](14-Menues.html) \- Menüleisten, Untermenüs und Popup-Menüs.
15. [Medien](15-Medien.html) \- Bitmaps, Ton und Drucken.
16. [Verschiedenes](16-Verschiedenes.html) \- Code ausführen, reservierte Wörter,
    Escape-Sequenzen und anderes mehr.
17. Die [Standardbibliothek](17-Standardbibliothek.html) \- ein ziemlich
    hochtrabender Name für eine Sammlung von Routinen

## Anhänge

- [Anhang A](Anhang-A.html) \- jeder Befehl und jede Funktion in alphabetischer
  Reihenfolge, mit Verweisen auf das Kapitel, das sie behandelt.
- [Anhang B](Anhang-B.html) \- Befehle und Funktionen, die es nur in RenkuBASIC
  gibt.
- [Anhang C](Anhang-C.html) \- yab-Befehle und -Funktionen, die aus RenkuBASIC
  entfernt wurden.
- [Anhang D](Anhang-D.html) \- der `rkb_launcher`-Stub.
