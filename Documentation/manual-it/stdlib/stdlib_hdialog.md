# Sottoprogrammi per hdialog

**Mostrano vari widget grafici e prendono informazioni dall'utente.**

Queste routine richiedono l'utilità *hdialog*. Non fa parte
dell'installazione predefinita di RenkuOS e va installata con il comando
`pkgman install hdialog`
oppure impostata come dipendenza nel `.PackageInfo.` della vostra app.
Le routine NON controllano se *hdialog* è disponibile.

In questa libreria lasciamo che `hdialog` decida da solo la larghezza e l'altezza
più adatte, ma se volete intervenire di persona potete adattare queste routine.

Per usare questa libreria mettete questi comandi presto nel vostro codice:  
`import stdlib_core`  
`import stdlib_hdialog`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------

## HD_Checkbox$()

Mostra una casella di controllo con opzioni

**Uso**:	a$ = `HD_CheckBox$(tab, Msg$, Options$, Title$)`

- *tab:*         1 per mostrare una scheda, 0 per nessuna scheda (aspetto modale, ma comportamento non modale)
- *Msg$:*     Il messaggio che volete che la finestra mostri
- *Options$:*     Una stringa di opzioni tra cui dovete sceglierne UNA.
                  Devono essere parole singole (senza spazi), ma potete usare
                  un carattere di sottolineatura o uno spazio non divisibile (Unicode U+00A0). Notate che
                  vengono restituiti anche gli spazi non divisibili, quindi preparatevi a toglierli! A
                  pensarci bene, restate sulle opzioni di una sola parola.
- *Title$:*       Quello che viene stampato nella scheda, se c'è. Può essere una stringa vuota. Viene ignorato
                  in una finestra senza scheda.

**Restituisce**:      L'opzione scelta come stringa. Se ne viene scelta più di una, vengono restituite con un LF che le separa.

**Esempio**:
```
import stdlib_core: import stdlib_hdialog
print HD_Checkbox$(1, "How good is RenkuBASIC?\nSelect one or more options", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_checkbox.png)

Notate come possiamo dividere Msg$ in 2 righe inserendo un LF (\n).

## HD_Color$()

Mostra un selettore di colore di RenkuOS.
 
**Uso**: `a$ = HD_Color$ (tab, Msg$, Title$)`

- *tab:* 1 per mostrare una scheda, 0 per nessuna scheda (aspetto modale, ma comportamento non modale)
- *Msg$:* Il messaggio che volete che la finestra mostri
- *Title$:* Quello che viene stampato nella scheda, se c'è. Può essere vuoto. Viene ignorato
in una finestra senza scheda.

**Restituisce**: Il codice del colore scelto come stringa RGB, in formato esadecimale.

**Esempio**:
```
import stdlib_core: import stdlib_hdialog
print HD_Color$(0, "Pick a colour","")
```

![](imgs/hdialog_color.png)

## HD_Info()

Mostra un messaggio (più o meno come l'`alert` a un pulsante di RenkuOS)

**Uso**: HD_Info(tab, Msg$, Title$)
- 			*tab:* 		1 per mostrare una scheda, 0 per nessuna scheda (aspetto modale, ma comportamento non modale)
- 			*Msg$:* 	Il messaggio che volete che la finestra mostri
- 			*Title$:* 		Quello che viene stampato nella scheda, se c'è. Può essere vuoto. Viene ignorato
							in una finestra senza scheda.

**Restituisce**: Niente

**Esempio**:
```
import stdlib_core: import stdlib_hdialog
HD_Info(1, "This is a hdialog Info widget\nNote how we can split the\ntext with a linefeed","Info!")
```

![](imgs/hdialog_info.png)

## HD_Input$()

Mostra un widget di inserimento di testo su una riga.

**Uso**:	a$ = HD_Input(tab, Msg$, Title$)

- 			*tab:* 			1 per mostrare una scheda, 0 per nessuna scheda (aspetto modale, ma comportamento non modale)
- 			*Msg$:* 	Il messaggio che volete che la finestra mostri
- 			*Title$:* 		Quello che viene stampato nella scheda, se c'è. Può essere vuoto. Viene ignorato
							in una finestra senza scheda.

**Restituisce**: Il testo inserito come stringa.

**Esempio**:
```
import stdlib_core: import stdlib_hdialog
print HD_Input$(1, "Send us your honest opinion of RenkuBASIC","RenkuBASIC customer feedback")
```

![](imgs/hdialog_input.png)

## HD_Radiobox$()

Mostra una casella di opzione con opzioni. Molto simile a HD_Checkbox, ma permette di scegliere UNA sola opzione.

**Uso**:	a$ = `HD_RadioBox$(tab, Msg$, Options$, Title$)`

- *tab:*         1 per mostrare una scheda, 0 per nessuna scheda (aspetto modale, ma comportamento non modale)
- *Msg$:*     Il messaggio che volete che la finestra mostri
- *Options$:*     Una stringa di opzioni tra cui dovete sceglierne UNA.
                  Devono essere parole singole (senza spazi), ma potete usare
                  un carattere di sottolineatura o uno spazio non divisibile (Unicode U+00A0). Notate che
                  vengono restituiti anche gli spazi non divisibili, quindi preparatevi a toglierli! A
                  pensarci bene, restate sulle opzioni di una sola parola.
- *Title$:*       Quello che viene stampato nella scheda, se c'è. Può essere vuoto. Viene ignorato
                  in una finestra senza scheda.

**Restituisce**:      L'opzione scelta come stringa.

**Esempio**:
```
import stdlib_core: import stdlib_hdialog
print HD_Radiobox$(1, "How good is RenkuBASIC? Select one option", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_radiobox.png)

## HD_YesNo()

Mostra una finestra con una domanda e le opzioni sì o no.

**Uso**: 				a = HD_YesNo(tab, Msg$, Title$)
- 			*tab:* 			1 per mostrare una scheda, 0 per nessuna scheda (aspetto modale, ma comportamento non modale)
- 			*Msg$:* 	Il messaggio che volete che la finestra mostri
- 			*Title$:* 		Quello che viene stampato nella scheda, se c'è. Può essere una stringa vuota. Viene ignorato
							in una finestra senza scheda.

**Restituisce**: 1 per Sì, 0 per No

**Esempio**:
```
import stdlib_core: import stdlib_hdialog
print HD_YesNo(1, "Do you really, really like  RenkuBASIC?","RenkuBASIC customer feedback")
```

![](imgs/hdialog_yesno.png)


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

