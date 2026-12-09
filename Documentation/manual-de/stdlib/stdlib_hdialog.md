# Hdialog-Unterprogramme

**Zeigen verschiedene grafische Widgets und holen Informationen vom Benutzer.**

Diese Unterprogramme brauchen das Dienstprogramm *hdialog*. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install hdialog` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.
Die Unterprogramme prüfen NICHT, ob *hdialog* verfügbar ist.

In dieser Bibliothek lassen wir `hdialog` die passende Breite und Höhe
automatisch wählen, aber wenn Sie selbst eingreifen wollen, können Sie diese
Unterprogramme anpassen.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:  
`import stdlib_core`  
`import stdlib_hdialog`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------

## HD_Checkbox$()

Zeigt ein Kontrollkästchen mit Optionen

**Verwendung**:	a$ = `HD_CheckBox$(tab, Msg$, Options$, Title$)`

- *tab:*         1 für einen Tab, 0 für keinen Tab (modales Aussehen, aber nicht modales Verhalten)
- *Msg$:*     Die Meldung, die der Dialog zeigen soll
- *Options$:*     Eine Zeichenkette mit Optionen, aus denen Sie EINE wählen müssen.
                  Das sollten einzelne Wörter sein (keine Leerzeichen), aber Sie können
                  einen Unterstrich oder ein geschütztes Leerzeichen (Unicode U+00A0) verwenden.
                  Beachten Sie, dass die geschützten Leerzeichen auch zurückgegeben werden,
                  seien Sie also auf das Auslesen vorbereitet! Beim zweiten Nachdenken:
                  bleiben Sie einfach bei Optionen aus einem Wort.
- *Title$:*       Was im Tab steht, wenn es einen gibt. Darf eine leere Zeichenkette sein. Wird
                  in einem Dialog ohne Tab ignoriert.

**Ergebnis**:      Die gewählte Option als Zeichenkette. Wenn mehr als eine gewählt ist, werden sie durch LF getrennt zurückgegeben.

**Beispiel**:
```
import stdlib_core: import stdlib_hdialog
print HD_Checkbox$(1, "How good is RenkuBASIC?\nSelect one or more options", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_checkbox.png)

Beachten Sie, wie wir Msg$ mit einem LF (\n) in 2 Zeilen teilen können.

## HD_Color$()

Zeigt einen Farbwähler von RenkuOS.

**Verwendung**: `a$ = HD_Color$ (tab, Msg$, Title$)`

- *tab:* 1 für einen Tab, 0 für keinen Tab (modales Aussehen, aber nicht modales Verhalten)
- *Msg$:* Die Meldung, die der Dialog zeigen soll
- *Title$:* Was im Tab steht, wenn es einen gibt. Darf leer sein. Wird in einem Dialog
ohne Tab ignoriert.

**Ergebnis**: Der gewählte Farbcode als RGB-Zeichenkette im Hexadezimalformat.

**Beispiel**:
```
import stdlib_core: import stdlib_hdialog
print HD_Color$(0, "Pick a colour","")
```

![](imgs/hdialog_color.png)

## HD_Info()

Zeigt eine Meldung (ähnlich dem `alert` mit einer Schaltfläche von RenkuOS)

**Verwendung**: HD_Info(tab, Msg$, Title$)
- 			*tab:* 		1 für einen Tab, 0 für keinen Tab (modales Aussehen, aber nicht modales Verhalten)
- 			*Msg$:* 	Die Meldung, die der Dialog zeigen soll
- 			*Title$:* 		Was im Tab steht, wenn es einen gibt. Darf leer sein. Wird in einem
							Dialog ohne Tab ignoriert.

**Ergebnis**: Nichts

**Beispiel**:
```
import stdlib_core: import stdlib_hdialog
HD_Info(1, "This is a hdialog Info widget\nNote how we can split the\ntext with a linefeed","Info!")
```

![](imgs/hdialog_info.png)

## HD_Input$()

Zeigt ein einzeiliges Texteingabe-Widget.

**Verwendung**:	a$ = HD_Input(tab, Msg$, Title$)

- 			*tab:* 			1 für einen Tab, 0 für keinen Tab (modales Aussehen, aber nicht modales Verhalten)
- 			*Msg$:* 	Die Meldung, die der Dialog zeigen soll
- 			*Title$:* 		Was im Tab steht, wenn es einen gibt. Darf leer sein. Wird in einem
							Dialog ohne Tab ignoriert.

**Ergebnis**: Der eingegebene Text als Zeichenkette.

**Beispiel**:
```
import stdlib_core: import stdlib_hdialog
print HD_Input$(1, "Send us your honest opinion of RenkuBASIC","RenkuBASIC customer feedback")
```

![](imgs/hdialog_input.png)

## HD_Radiobox$()

Zeigt eine Optionsbox mit Möglichkeiten. Sehr ähnlich HD_Checkbox, erlaubt aber
nur EINE gewählte Option.

**Verwendung**:	a$ = `HD_RadioBox$(tab, Msg$, Options$, Title$)`

- *tab:*         1 für einen Tab, 0 für keinen Tab (modales Aussehen, aber nicht modales Verhalten)
- *Msg$:*     Die Meldung, die der Dialog zeigen soll
- *Options$:*     Eine Zeichenkette mit Optionen, aus denen Sie EINE wählen müssen.
                  Das sollten einzelne Wörter sein (keine Leerzeichen), aber Sie können
                  einen Unterstrich oder ein geschütztes Leerzeichen (Unicode U+00A0) verwenden.
                  Beachten Sie, dass die geschützten Leerzeichen auch zurückgegeben werden,
                  seien Sie also auf das Auslesen vorbereitet! Beim zweiten Nachdenken:
                  bleiben Sie einfach bei Optionen aus einem Wort.
- *Title$:*       Was im Tab steht, wenn es einen gibt. Darf leer sein. Wird in einem
                  Dialog ohne Tab ignoriert.

**Ergebnis**:      Die gewählte Option als Zeichenkette.

**Beispiel**:
```
import stdlib_core: import stdlib_hdialog
print HD_Radiobox$(1, "How good is RenkuBASIC? Select one option", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_radiobox.png)

## HD_YesNo()

Zeigt eine Abfragebox mit den Möglichkeiten Ja oder Nein.

**Verwendung**: 				a = HD_YesNo(tab, Msg$, Title$)
- 			*tab:* 			1 für einen Tab, 0 für keinen Tab (modales Aussehen, aber nicht modales Verhalten)
- 			*Msg$:* 	Die Meldung, die der Dialog zeigen soll
- 			*Title$:* 		Was im Tab steht, wenn es einen gibt. Darf eine leere Zeichenkette sein.
							Wird in einem Dialog ohne Tab ignoriert.

**Ergebnis**: 1 für Ja, 0 für Nein

**Beispiel**:
```
import stdlib_core: import stdlib_hdialog
print HD_YesNo(1, "Do you really, really like  RenkuBASIC?","RenkuBASIC customer feedback")
```

![](imgs/hdialog_yesno.png)


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

