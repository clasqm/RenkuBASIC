# Anhang C. Aus RenkuBASIC entfernte Befehle

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

Diese yab-Befehle und -Optionen gibt es in RenkuBASIC nicht mehr. Ein Programm,
das einen davon verwendet, muss geändert werden: `bind` endet mit einem
Syntaxfehler und `-bind` ist eine unbekannte Option. `peek("isbound")` ist die
einzige Ausnahme - es wird weiterhin akzeptiert, damit alte Programme unverändert
laufen, und gibt immer 0 zurück.

## bind

`bind interpreter$` machte ein yab-Programm zu einer eigenständigen
ausführbaren Datei, die ihre eigene Kopie des Interpreters trug. RenkuBASIC tut
das nicht. Um einem Programm ein Symbol und einen Deskbar-Eintrag zu geben,
bauen Sie stattdessen einen Launcher-Stub darum; siehe
[Anhang D](Anhang-D.html).

```basic
rem this is a syntax error in RenkuBASIC
rem bind "/boot/system/bin/renkubasic"
```

## peek("isbound")

`peek("isbound")` meldete, ob das Programm aus einer gebundenen ausführbaren
Datei lief. Der Aufruf wird weiterhin akzeptiert, damit alte Programme ohne
Änderung laufen, gibt aber immer 0 zurück.

```basic
print peek("isbound")
```

## Die Kommandozeilenoption -bind

Der Interpreter hat keine Option `-bind` mehr und sucht auch nicht mehr nach
einem eingebetteten Programm in der ausführbaren Datei, aus der er gestartet
wurde. Nichts ersetzt sie: Starten Sie die `.yab`-Datei direkt, oder über einen
Launcher-Stub.

## Verwandte Entfernungen ohne Schlüsselwort

- Der Interpreter hat keine eigene Signaturressource, daher wird ein Programm
  ohne `#mimetype`-Zeile als `application/x-vnd.renkubasic-app` angemeldet statt
  als yabs `application/x-vnd.yab-app`. Programme, die ihre eigene Signatur
  nennen, sind nicht betroffen. Ein Programm, das auf den Interpreter gezogen
  wird, wird einfach gestartet.
- Die Skripteigenschaft `YabSendString` und die `Yab*`-Klassennamen der
  gemeinsamen Bibliothek bleiben erhalten, damit vorhandene RenkuOS-Skripte, die
  ein laufendes RenkuBASIC-Programm steuern, weiter funktionieren.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)

