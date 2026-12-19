# 9\. Avvisi e pannelli dei file

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------


Due comandi mettono sullo schermo una finestra standard di RenkuOS senza che
gestiate voi una finestra: `alert` e `filepanel`.

## alert

`alert text$, button$, type$` mostra un messaggio con un pulsante e aspetta che sia
chiuso. Il tipo sceglie l'icona a sinistra: `"none"`, `"info"`, `"idea"`,
`"warning"` o `"stop"`.

```basic
alert "All your base are belong to us.", "Ok", "warning"
```
La seconda forma mostra fino a tre pulsanti e restituisce il numero del pulsante
premuto, contando da sinistra. Passate `""` per un pulsante che non deve comparire;
il pulsante più a destra ha sempre il fuoco.

```basic
choice = alert "Save before quitting?", "Save", "Discard", "Cancel", "info"
print "You chose button ", choice
```
![alert](../manual-images/9.0.png)

Usate `warning` e `stop` per le cose che possono andare storte e sono già andate
storte, mettete la scelta innocua (Cancel) nel pulsante più a destra con il fuoco,
e scrivete frasi intere con etichette dei pulsanti brevi e con l'iniziale
maiuscola.

## filepanel

`filepanel mode$, title$, directory$` apre il selettore di file standard di RenkuOS
e restituisce il percorso scelto, o `""` se l'utente ha annullato. Non apre, legge
o salva nulla da solo.

La modalità decide che cosa si può scegliere:


|Modalità                     |Permette                                                                   |
|---|---|
|`"load-file"`            |scegliere un file                                                         |
|`"load-directory"`       |scegliere una directory                                                    |
|`"load-file-and-directory"`|scegliere l'uno o l'altra                                                         |
|`"save-file"`            |scegliere un file esistente o digitare un nome nuovo (chiede prima di sovrascrivere)|

Il terzo argomento è la directory in cui parte il pannello; una directory non
valida fa ripiegare su `/boot/home`. Per `"save-file"` un quarto argomento può
dare un nome di file suggerito, e un quarto argomento vuoto è necessario per le
modalità di caricamento affinché la localizzazione funzioni.

```basic
file$ = filepanel "load-file", "Open File", "/boot/home", ""
if (file$ <> "") print "You chose ", file$
file$ = filepanel "save-file", "Save File", "/boot/home", "untitled.txt"
```
![filepanel](../manual-images/9.1.png)

Le chiamate si bloccano finché l'utente non ha finito. Mettetele nel ciclo dei
messaggi di una finestra, dove la pressione di un pulsante chiede il file:

```basic
window open 100,100 to 300,200, "Panel", "Panel"
button 10,10 to 190,30, "Open", "Open a file...", "Panel"
while (not quitting)
    if (instr(message$, "Open")) file$ = filepanel "load-file", "Open", "", ""
    if (instr(message$, "_QuitRequested")) quitting = true
wend
```

## notify

`notify text$` invia una notifica tramite il servizio di notifiche di RenkuOS.
Le notifiche spariscono dopo dieci secondi o quando si fa clic sopra. Senza
testo, o se la notifica non è stata inviata, `notify` restituisce 1; in caso di
successo restituisce 0. Sia `notify "..."` sia `x = notify "..."` sono validi.

```basic
x = notify "The download has finished."
```
---------------------------------------------------------------

[Ritorno all'indice](./index.html)

