# Anhang D. Der Stub rkb_launcher


[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

RenkuBASIC selbst ist eine Hintergrundanwendung: Es hat kein eigenes Fenster und
keinen Deskbar-Eintrag. Ein aus einem Terminal gestartetes Programm sieht daher
wie ein anonymer Prozess aus. Der Launcher-Stub `rkb_launcher` hüllt ein Programm
in eine kleine native Anwendung, damit es in der Deskbar und in den Zuletzt
verwendeten Anwendungen erscheint und damit das Schließen der einen Seite die
andere schließt.

Der Stub liegt in `cppstub/` und wird mit einem einfachen Makefile gebaut,
getrennt vom CMake-Build des Interpreters.

## Einen Launcher bauen

Pro Programm wird ein Launcher gebaut. Nennen Sie das Programm, das eingehüllt
werden soll, und führen Sie `make` mit diesem Namen aus:

```sh
cd cppstub
make AllInOne.yab
```
Das schreibt `./AllInOne`, eine einfache ELF-Datei. Nichts ist darin fest
verdrahtet außer der Art, wie sie den Interpreter findet: Der Launcher sucht das
Programm, dessen Name der eigene Name der ausführbaren Datei plus `.yab` ist
(`AllInOne` startet `AllInOne.yab`), zuerst neben dem Launcher selbst und dann im
aktuellen Verzeichnis. `make clean` entfernt den Launcher und seine Objektdatei.

Ein auf der Kommandozeile angegebener Programmpfad oder eine auf den Launcher
gezogene Datei hat Vorrang vor der Namensregel. Ein Launcher startet ein
Programm: Ein weiteres Ziehen wird ignoriert, solange ein Programm läuft.

Der Stub trägt keine eigenen Ressourcen, er ist also eine einfache ELF-Datei: Das
FileTypes-Tracker-Add-on kann ihm ein Symbol geben, aber seine
Anwendungssignatur ist die in `rkb_launcher.cpp` kompilierte (siehe
Einschränkungen unten). Er kann überall gebaut werden; er findet sein Programm
neben sich oder im aktuellen Verzeichnis.

![filetypes addon](../manual-images/d.0.png)

Die Datei AllInOne.zip im Verzeichnis Examples enthält einen Beispiel-Launcher
mit bereits vorhandener Appsig und Symbol. Entpacken Sie sie in ein Verzeichnis
zusammen mit AllInOne.yab und doppelklicken Sie sie. Beobachten Sie, dass es,
anders als bei Yab-Anwendungen, keinen eigenen Deskbar-Eintrag für den
Interpreter selbst gibt,

![deskbar current](../manual-images/d.1.png)

und dass es nach dem Schließen des Programms im Menü der Zuletzt verwendeten
Anwendungen erscheint.

![recent apps](../manual-images/d.2.png)

## Einen Launcher verwenden

Legen Sie den Launcher und die `.yab`-Datei in dasselbe Verzeichnis und starten
Sie den Launcher aus dem Tracker, aus der Deskbar oder aus einem Terminal:

```sh
./AllInOne
```
Deskbar und Zuletzt verwendete Anwendungen zeigen den eigenen Namen des Launchers
(`AllInOne`). Weil der Launcher eine gewöhnliche Vordergrundanwendung ist, ist er
der Deskbar-Eintrag für das Programm; der Interpreter läuft im Hintergrund
dahinter weiter.

## Beenden

Jede Seite beendet die andere. Wenn das Programm endet, beendet sich der
Launcher; wenn der Launcher beendet wird, wird der Interpreter gebeten zu
beenden und getötet, wenn er das nach 1,5 Sekunden nicht getan hat. Ein Programm
mit ungespeicherten Daten sollte daher `_QuitRequested` selbst behandeln (siehe
[Kapitel 10](10-Fenster.html#nachrichten)), statt sich auf das Schließen zu
verlassen.

## Den Interpreter finden

Der Stub sucht `renkubasic` in dieser Reihenfolge: das Verzeichnis, das die
Umgebungsvariable `RENKUBASIC_DIR` nennt, das eigene Verzeichnis des Launchers,
die Verzeichnisse in `PATH` und schließlich die standardmäßigen
Binärverzeichnisse. Ist der Interpreter an einer ungewöhnlichen Stelle
installiert, setzen Sie `RENKUBASIC_DIR`.

## Einschränkungen

Alle Stubs werden aus derselben Quelle gebaut und verwenden dieselbe
Anwendungssignatur, `application/x-vnd.renkubasic-launcher`, daher kann die
Signatur allein zwei Launcher nicht unterscheiden; sie werden durch ihre Namen
der ausführbaren Dateien unterschieden. Jedem Launcher eine eigene Signatur zu
geben, würde bedeuten, `kApplicationSignature` in `rkb_launcher.cpp` zu ändern
und neu zu bauen, was diese Version nicht tut.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)

