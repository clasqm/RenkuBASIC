# 17\. Standardbibliotheken

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

## Einleitung

Dies ist die Dokumentation der Standardbibliotheken von RenkuBASIC.
Diese Bibliotheken wurden aus einer früheren Sammlung namens *Basenji*
für den reinen CLI-Dialekt *yabasic* umgewandelt. Davor hießen einige Teile
*Basku* und waren für den Dialekt *bas* geschrieben. Spuren dieser Herkunft
können in der Dokumentation erhalten bleiben.

## Bibliotheken:

Alle diese Bibliotheken sind in Arbeit! Zum Beispiel
sehen Sie vielleicht, dass nur einige Funktionen des Dienstprogramms `dialog`
verfügbar sind. Diese Routinen werden in späteren Versionen nicht verschwinden,
sondern durch neue ergänzt, die andere Aspekte von `dialog` erkunden.

Viele Funktionen, die Sie hier sehen, werden später in RenkuBASIC selbst aufgenommen. Tatsächlich ist einer der Hauptschwerpunkte der RenkuBASIC-Entwicklung, Features aus der Standardbibliothek herauszunehmen, sie zu Features der Sprache selbst zu machen und die Bibliotheks-Entsprechungen zu veralten. Zu allen Übergangsmaßnahmen wird es Dokumentation geben. Dieser Prozess hat bereits begonnen.

### stdlib_colors.yab: Farbbezogene Unterprogramme

Unterprogramme, die Text- und Hintergrundfarben eines Terminals bearbeiten,
über das hinaus, was RenkuBASIC leicht kann.

Klicken Sie [hier](./stdlib/stdlib_colors.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_compat.yab: Kompatibilitäts-Unterprogramme

**Experimentell!!** - Erstellt, um das Einlesen von BASIC-Programmen aus anderen
Dialekten etwas leichter zu machen, indem Aliasnamen für vorhandene
`yabasic`-Befehle angelegt werden.

Klicken Sie [hier](./stdlib/stdlib_compat.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_core.yab: Kern-Unterprogramme

Unterprogramme, die aus anderen Routinen aufgerufen werden können.

Klicken Sie [hier](./stdlib/stdlib_core.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_cursor.yab: Cursorbezogene Unterprogramme

Bearbeiten den Cursor in einem CLI-Programm.

Diese Unterprogramme brauchen das Dienstprogramm *tput*. Es ist Teil des Pakets
`ncurses` und sollte in einer Standardinstallation von RenkuOS schon vorhanden
sein.

Klicken Sie [hier](./stdlib/stdlib_cursor.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_dialog.yab: Dialog-Unterprogramme

Zeigen verschiedene textbasierte Widgets und holen Informationen vom Benutzer.

Diese Unterprogramme brauchen das Dienstprogramm `dialog`. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install dialog` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.

Klicken Sie [hier](./stdlib/stdlib_dialog.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_figlet.yab: Figlet-Unterprogramme

Zeigen Textmeldungen in verzierte Schriften.

Diese Unterprogramme brauchen das Dienstprogramm `figlet`. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install figlet` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.

Klicken Sie [hier](./stdlib/stdlib_figlet.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_files.yab: Dateibezogene Unterprogramme

Unterprogramme, die Informationen über Dateien holen oder sie in irgendeiner
Weise bearbeiten.

Klicken Sie [hier](./stdlib/stdlib_files.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_foreign.yab: Fremde Unterprogramme

Verwenden fremde Programme im yabmm-Code.

Diese Unterprogramme nutzen Dienstprogramme, die nicht mit einer
Standardinstallation von RenkuOS geliefert werden und nicht aus dem
RenkuOSDepot-Repository installiert werden können, sondern von einer fremden
Website geladen werden müssen, oder die mit `yabmm` geliefert werden.

Sie müssen sicherstellen, dass Ihr Benutzer sie hat.

Klicken Sie [hier](./stdlib/stdlib_foreign.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_renkuos.yab: RenkuOS-Unterprogramme

Diese Unterprogramme nutzen Dienstprogramme, die mit einer Standardinstallation
von RenkuOS geliefert werden.

Klicken Sie [hier](./stdlib/stdlib_renkuos.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_hdialog.yab: Hdialog-Unterprogramme

Zeigen verschiedene grafische Widgets und holen Informationen vom Benutzer.

Diese Unterprogramme brauchen das Dienstprogramm `hdialog`. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install hdialog` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.

Klicken Sie [hier](./stdlib/stdlib_hdialog.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_kdialog.yab: Kdialog-Unterprogramme

Zeigen verschiedene grafische Widgets und holen Informationen vom Benutzer.

Diese Unterprogramme brauchen das Dienstprogramm `kdialog`. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install dialog` oder `pkgman install dialog_kf6` installiert werden, je
nachdem, wie Ihre KDE-Anwendungen eingerichtet sind, oder als Abhängigkeit im
`.PackageInfo.` Ihrer Anwendung angegeben werden.

Klicken Sie [hier](./stdlib/stdlib_kdialog.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_menu.yab: Menü-Unterprogramme

Routinen, die Bildschirmmenüs für Ihr Programm erzeugen.

Diese Unterprogramme brauchen verschiedene externe Dienstprogramme.
Installationsanweisungen stehen in jedem Abschnitt.

Klicken Sie [hier](./stdlib/stdlib_menu.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_native.yab: RenkuBASIC-eigene Unterprogramme

Verwenden verschiedene BASIC-Routinen.

Diese Unterprogramme sind in BASIC geschrieben und brauchen keine externen
Dienstprogramme außer `tput`, Teil von `ncurses`, das auf RenkuOS standardmäßig
installiert ist.

Klicken Sie [hier](./stdlib/stdlib_native.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_repo.yab: RenkuOS-Unterprogramme

Verwenden verschiedene Dienstprogramme aus dem Haiports-Repository.

Diese Unterprogramme nutzen Dienstprogramme, die nicht mit einer
Standardinstallation von RenkuOS geliefert werden, aber aus dem
RenkuOSPorts-Repository installiert werden können. Sie müssen sicherstellen,
dass Ihr Benutzer sie hat, z. B. indem Sie sie als Abhängigkeit im
`.PackageInfo` Ihrer Anwendung angeben.

Klicken Sie [hier](./stdlib/stdlib_repo.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_shanty.yab: Shanty-Unterprogramme

Zeigen verschiedene grafische Widgets und holen Informationen vom Benutzer.

Diese Unterprogramme brauchen das Dienstprogramm `shanty`. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install shanty` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.

Klicken Sie [hier](./stdlib/stdlib_shanty.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

### stdlib_toilet.yab: Toilet-Unterprogramme (bitte keine Witze)

Zeigen Textmeldungen in verzierte Schriften.

Diese Unterprogramme brauchen das Dienstprogramm `toilet`. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install toilet` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.

Klicken Sie [hier](./stdlib/stdlib_toilet.html) für mehr Einzelheiten zu den
verfügbaren Routinen.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)



