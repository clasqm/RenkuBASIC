# Sottoprogrammi per i menu

**Routine che creano menu sullo schermo per il vostro programma.**

Queste routine richiedono varie utilità esterne. Le istruzioni per
l'installazione sono in ogni sezione.

Per usare questa libreria mettete questo comando presto nel vostro codice:  
`import stdlib_menu`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------

## LotusMenu$()

Crea un menu in stile Lotus 1-2-3

Per i più giovani tra noi, Lotus 1-2-3 era un foglio di calcolo dell'epoca DOS che
usava un menu orizzontale di una riga in fondo allo schermo. Questo sottoprogramma
imita quella funzione, ma potete anche metterlo in cima allo schermo. O davvero
ovunque.

Questo sottoprogramma richiede l'utilità inclusa `stdlib_smenu`, un programma che
crea menu. Il codice sorgente e le condizioni di licenza sono
[qui](https://github.com/p-gen/smenu).

**Uso**: `a$ = LotusMenu$(Itemlist$)`

- `Itemlist$`:	Un elenco di opzioni di menu di UNA PAROLA, separate da spazi

Spostatevi nel menu con i tasti freccia sinistra e destra,
premete INVIO per scegliere. L'uso del mouse è disattivato
(il clic singolo funzionava, il doppio clic no).

In alternativa premete / e poi digitate il nome della voce finché quella giusta
non è l'unica evidenziata, poi premete Invio.

Se le opzioni superano lo spazio orizzontale disponibile, il menu
scorre per compensare.

LotusMenu usa sempre il video inverso, quindi il colore non è una cosa di cui
dovete preoccuparvi.

![](imgs/menu_lotusmenu2.png)

**Esempio**:

```
#!  renkubasic
import stdlib_menu: import stdlib_cursor: clear screen
while(instr(a$,"Exit") = 0)
	CursorHome()
	a$ = LotusMenu$("This is just a demo. Select Exit")
wend
a$ = ""
while(instr(a$,"Exit") = 0)
	CursorBottom()
	a$ = LotusMenu$("This is the second demo. Select Exit")
wend: exit
```

![](imgs/menu_lotusmenu.png)

## Pmenu()

Crea un semplice menu a tendina

Questo sottoprogramma richiede l'utilità inclusa `stdlib_pmenu`, un programma
python che crea semplici menu a tendina. Il codice sorgente e le condizioni di
licenza sono [qui](https://github.com/sgtpep/pmenu). Usare questa utilità aggiunge
`python3` alle dipendenze della vostra app.

`Pmenu` pulisce lo schermo mentre mostra il menu, quindi preparatevi a ricreare il
vostro schermo.

Una volta creato, l'utente può spostarsi nel menu con i tasti freccia o digitare
le opzioni finché ne resta una sola. INVIO sceglie. ESC esce e produce una stringa
vuota.

**Uso**: `a$ = Pmenu$ (Title$, Item$)`

- `Title$:` 	Quello che viene stampato sopra il menu. Può essere composto da più parole.
- `Item$:` 		Un elenco di voci di menu di UNA PAROLA, separate da spazi.

**Esempio**:

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
for f = 1 to 2: LoremIpsum(): next f
while (m$ <> "esc"): m$ = inkey$ : wend
a$ = Pmenu$( "The Menu!", "File Edit Search View Window Help")
a$ = StripLF$(a$) //get rid of unwanted LF
clear screen: print: print: 
for f = 1 to 2: LoremIpsum(): next f   //recreate screen
Print reverse at (0,0) "   You selected " + a$ + "   "
inkey$: exit
```

![](imgs/menu_pmenu.png)

## PmenuDir()

Crea un semplice menu a tendina che sceglie una directory

Questo sottoprogramma richiede l'utilità inclusa `stdlib_pmenu`, un programma
python che crea semplici menu a tendina. Il codice sorgente e le condizioni di
licenza sono [qui](https://github.com/sgtpep/pmenu). Usare questa utilità aggiunge
`python3` alle dipendenze della vostra app.

`Pmenu` pulisce lo schermo mentre mostra il menu, quindi preparatevi a ricreare il
vostro schermo.

Una volta creato, l'utente può spostarsi nel menu con i tasti freccia o digitare
le opzioni finché ne resta una sola. INVIO sceglie. ESC esce e produce una stringa
vuota.

**Uso**: `a$ = PmenuDir$ (Title$, InitialDir$)`

- `Title$:` 		Quello che viene stampato sopra il menu. Può essere composto da più parole.
- `InitialDir$:` 	La directory facoltativa da cui partire.

**Restituisce**: La directory scelta come stringa

Purtroppo possiamo usarla solo per costruire percorsi, perché non abbiamo un
comando CHDIR.

**Esempio**

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
while (m$ <> "esc"): m$ = inkey$ : wend
d$ = StripLF$(system$("pwd"))
a$ = PmenuDir$( "Directories in " + d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ : 
print reverse "Press ESC to access the menu again": inkey$
d$ = "/boot/home/Desktop"
a$ = PmenuDir$( "Directories in " + d$, d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ 
inkey$: exit
```


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

