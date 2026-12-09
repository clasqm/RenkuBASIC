# Sottoprogrammi esterni

**Usano programmi esterni dentro il codice RenkuBASIC.**

Queste routine usano utilità che non sono incluse in un'installazione
predefinita di RenkuOS e non si possono installare dal repository
RenkuOSPorts, ma vanno scaricate e forse compilate
da un sito esterno,
**oppure** sono incluse con RenkuBASIC. Seguono le istruzioni per ogni routine.

Dovete assicurarvi che il vostro utente abbia le utilità sottostanti.

Per usare questa libreria mettete questi comandi presto nel vostro codice:

`import stdlib_core`  
`import stdlib_foreign`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------
## Banner()

Mostra testo grande

È un'alternativa più semplice a `figlet` e `toilet` e
usa l'utilità inclusa `stdlib_banner`. Il codice sorgente originale
è [qui](https://github.com/UffeJakobsen/sysvbanner). La licenza originale vale
ancora.

Se distribuite il programma dovrete distribuire con esso anche questo
eseguibile.

**Uso**: Banner (text$)

## ButtonBox()

Crea una finestra con una colonna di pulsanti

Crea e mostra in modo dinamico una serie di pulsanti in
una finestra GTK3, ognuno dei quali esegue un comando quando viene premuto.

**Uso**: `ButtonBox(label$, buttons$)`

+ `label$`: Il testo nella scheda gialla. Gli spazi sono ammessi.
+ `buttons$`: Una stringa con titoli di pulsanti e comandi alternati, separati da spazi.

**Esempio**

```
import stdlib_core: import stdlib_foreign
ButtonBox("This is a test", "Editor StyledEdit Browser WebPositive Updater SoftwareUpdater")
```

![](imgs/foreign_buttonbox.png)

`ButtonBox()` usa l'utilità `sgt`. La potete scaricare
[qui](https://sourceforge.net/projects/misc-RenkuOS-utilities-and-ports/files/sgt/)
e il codice sorgente è [qui](https://github.com/ngpaladi/simple-gtk-tools). La
licenza originale vale ancora.

`ButtonBox()` *stamperà* alcuni messaggi di errore nel Terminale. Non è colpa del
programma ma dell'implementazione GTK di RenkuOS. Ridisegnate lo schermo dopo
aver chiamato questa utilità!

## Rain()

Uno screensaver per il terminale

**Uso**: `Rain()`

Premete q per uscire dallo screensaver

Rain usa l'utilità inclusa `stdlib_rain`. Il codice sorgente
originale è [qui](https://github.com/nkleemann/ascii-rain).
Se distribuite il programma dovrete distribuire con esso anche questo
eseguibile.

## Suck()

Suck pulisce lo schermo del Terminale in modo divertente, "risucchiando"
tutto verso il centro dello schermo. Un'alternativa
al comando CLS.

Suck usa l'utilità inclusa `stdlib_suck`. Il codice sorgente
originale è [qui](http://mama.indstate.edu/users/ice/progs.html).
Se distribuite il programma dovrete distribuire con esso anche questo
eseguibile.

**Uso**: `Suck()`


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

