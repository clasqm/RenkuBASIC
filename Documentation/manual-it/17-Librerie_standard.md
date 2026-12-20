# 17\. Librerie standard

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------

## Introduzione

Questa è la documentazione delle librerie standard di RenkuBASIC.
Queste librerie derivano da un insieme precedente chiamato *Basenji*,
per il dialetto *yabasic* riservato alla CLI. Prima di allora, alcune parti
erano chiamate *Basku* ed erano scritte per il dialetto *bas*. Tracce di questa
origine possono restare nella documentazione.

## Librerie:

Tutte queste librerie sono lavori in corso! Per esempio,
potete vedere che solo alcune funzioni dell'utilità `dialog`
sono disponibili. Quelle routine non spariranno nelle versioni
successive, ma si aggiungeranno a nuove che esplorano altri
aspetti di `dialog`.

Molte funzionalità che vedete qui saranno in seguito incorporate in RenkuBASIC stesso. Infatti, uno dei principali punti focali dello sviluppo di RenkuBASIC è togliere funzionalità dalla libreria standard, renderle funzionalità del linguaggio stesso e deprecare gli equivalenti della libreria. Ci sarà documentazione riguardo a qualsiasi misura transitoria. Questo processo è già iniziato.

### stdlib_colors.yab: sottoprogrammi per i colori

Sottoprogrammi che gestiscono i colori del testo e dello sfondo di un Terminale oltre a quello che RenkuBASIC può fare facilmente.

Cliccate [qui](./stdlib/stdlib_colors.html) per più dettagli sulle routine disponibili.

### stdlib_compat.yab: sottoprogrammi per la compatibilità

**Sperimentale!!** - Creato per rendere un po' più facile importare programmi BASIC da altri dialetti, creando alias per i comandi `yabasic` esistenti.

Cliccate [qui](./stdlib/stdlib_compat.html) per più dettagli sulle routine disponibili.

### stdlib_core.yab: sottoprogrammi di base

Sottoprogrammi che si possono chiamare da altre routine.

Cliccate [qui](./stdlib/stdlib_core.html) per più dettagli sulle routine disponibili.

### stdlib_cursor.yab: sottoprogrammi per il cursore

Gestiscono il cursore in un programma CLI.

Queste routine richiedono l'utilità *tput*. Fa parte del pacchetto `ncurses` e dovrebbe essere già presente in un'installazione RenkuOS predefinita.

Cliccate [qui](./stdlib/stdlib_cursor.html) per più dettagli sulle routine disponibili.

### stdlib_dialog.yab: sottoprogrammi per dialog

Mostrano vari widget di testo e prendono informazioni dall'utente.

Queste routine richiedono l'utilità `dialog`. Non fa parte dell'installazione predefinita di RenkuOS e va installata con il comando `pkgman install dialog` o impostata come dipendenza nel `.PackageInfo.` della vostra app.

Cliccate [qui](./stdlib/stdlib_dialog.html) per più dettagli sulle routine disponibili.

### stdlib_figlet.yab: sottoprogrammi per figlet

Mostrano messaggi di testo con caratteri elaborati.

Queste routine richiedono l'utilità `figlet`. Non fa parte dell'installazione predefinita di RenkuOS e va installata con il comando `pkgman install figlet` o impostata come dipendenza nel `.PackageInfo.` della vostra app.

Cliccate [qui](./stdlib/stdlib_figlet.html) per più dettagli sulle routine disponibili.

### stdlib_files.yab: sottoprogrammi per i file

Sottoprogrammi che ottengono informazioni sui file o li gestiscono in qualche modo.

Cliccate [qui](./stdlib/stdlib_files.html) per più dettagli sulle routine disponibili.

### stdlib_foreign.yab: sottoprogrammi esterni

Usano programmi esterni dentro il codice yabmm.

Queste routine usano utilità che non sono incluse in un'installazione predefinita di RenkuOS e non si possono installare dal repository RenkuOSDepot, ma vanno scaricate da un sito esterno, oppure sono incluse con `yabmm`.

Dovete assicurarvi che il vostro utente le abbia.

Cliccate [qui](./stdlib/stdlib_foreign.html) per più dettagli sulle routine disponibili.

### stdlib_renkuos.yab: sottoprogrammi per RenkuOS

Queste routine usano utilità incluse in un'installazione predefinita di RenkuOS.

Cliccate [qui](./stdlib/stdlib_renkuos.html) per più dettagli sulle routine disponibili.

### stdlib_hdialog.yab: sottoprogrammi per hdialog

Mostrano vari widget grafici e prendono informazioni dall'utente.

Queste routine richiedono l'utilità `hdialog`. Non fa parte dell'installazione predefinita di RenkuOS e va installata con il comando `pkgman install hdialog` o impostata come dipendenza nel `.PackageInfo.` della vostra app.

Cliccate [qui](./stdlib/stdlib_hdialog.html) per più dettagli sulle routine disponibili.

### stdlib_kdialog.yab: sottoprogrammi per kdialog

Mostrano vari widget grafici e prendono informazioni dall'utente.

Queste routine richiedono l'utilità `kdialog`. Non fa parte dell'installazione predefinita di RenkuOS e va installata con il comando `pkgman install dialog` o `pkgman install dialog_kf6`, secondo come sono impostate le vostre app KDE, oppure impostata come dipendenza nel `.PackageInfo.` della vostra app.

Cliccate [qui](./stdlib/stdlib_kdialog.html) per più dettagli sulle routine disponibili.

### stdlib_menu.yab: sottoprogrammi per i menu

Routine che creano menu sullo schermo per il vostro programma.

Queste routine richiedono varie utilità esterne. Le istruzioni per l'installazione sono in ogni sezione.

Cliccate [qui](./stdlib/stdlib_menu.html) per più dettagli sulle routine disponibili.

### stdlib_native.yab: sottoprogrammi nativi di RenkuBASIC

Usano varie routine BASIC.

Queste routine sono scritte in BASIC e non richiedono utilità esterne tranne `tput`, parte di `ncurses`, che è installato di default su RenkuOS.

Cliccate [qui](./stdlib/stdlib_native.html) per più dettagli sulle routine disponibili.

### stdlib_repo.yab: sottoprogrammi per RenkuOS

Usano varie utilità del repository Haiports.

Queste routine usano utilità che non sono incluse in un'installazione predefinita di RenkuOS, ma si possono installare dal repository RenkuOSPorts. Dovete assicurarvi che il vostro utente le abbia, per esempio impostandole come dipendenza nel `.PackageInfo` della vostra app.

Cliccate [qui](./stdlib/stdlib_repo.html) per più dettagli sulle routine disponibili.

### stdlib_shanty.yab: sottoprogrammi per shanty

Mostrano vari widget grafici e prendono informazioni dall'utente.

Queste routine richiedono l'utilità `shanty`. Non fa parte dell'installazione predefinita di RenkuOS e va installata con il comando `pkgman install shanty` o impostata come dipendenza nel `.PackageInfo.` della vostra app.

Cliccate [qui](./stdlib/stdlib_shanty.html) per più dettagli sulle routine disponibili.

### stdlib_toilet.yab: sottoprogrammi per toilet (niente battute, per favore)

Mostrano messaggi di testo con caratteri elaborati.

Queste routine richiedono l'utilità `toilet`. Non fa parte dell'installazione predefinita di RenkuOS e va installata con il comando `pkgman install toilet`, oppure impostata come dipendenza nel `.PackageInfo.` della vostra app.

Cliccate [qui](./stdlib/stdlib_toilet.html) per più dettagli sulle routine disponibili.

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

