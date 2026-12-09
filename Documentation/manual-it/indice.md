# Manuale utente di RenkuBASIC

RenkuBASIC è un interprete BASIC per RenkuOS. Deriva da yab, che a sua volta
deriva da yabasic; il linguaggio è in gran parte compatibile con entrambi, e
questo manuale descrive RenkuBASIC come è oggi.

Ogni capitolo spiega un gruppo di parole chiave e funzioni collegate. Ogni voce
dà la sintassi, quello che il comando fa, e un breve programma che potete
salvare in un file `.yab` ed eseguire con `renkubasic`. Gli esempi usano solo
funzioni spiegate prima nel manuale, dove è possibile; dove non lo è, il testo
rimanda al capitolo che le spiega.

## Capitoli

1. [Introduzione](01-Introduzione.html) - eseguire i programmi, il linguaggio in
   breve, i commenti, le variabili, la modalità diretta.
2. [Numeri](02-Numeri.html) - aritmetica, funzioni numeriche, operazioni sui bit,
   numeri casuali e conversione dei numeri.
3. [Stringhe](03-Stringhe.html) - variabili di stringa, unire e confrontare
   stringhe, estrarre e cercare testo, conversione e formattazione.
4. [Cicli, condizioni e sottoprogrammi](04-Cicli_e_condizioni.html) - `if`,
   `switch`, le istruzioni di ciclo, `goto`, `gosub`, `sub` e le librerie.
5. [Array e dati](05-Array.html) - `dim`, riferimenti agli array, `data`/`read`,
   limiti degli array e cancellazione degli array.
6. [Gestione dei file](06-Gestione_dei_file.html) - aprire, leggere e scrivere
   file, `eof`, `seek`, `tell` e gli attributi dei file.
7. [Stampa sulla console e input](07-Stampa_sulla_console.html) - `print`,
   `input`, formattazione con `using`, colori dello schermo e posizione del
   cursore, `inkey$`.
8. [Interazioni con il sistema](08-Interazioni_con_il_sistema.html) - eseguire
   altri programmi, data e ora, attesa, `peek`/`poke`, gli appunti, le funzioni
   sui file, la localizzazione e la documentazione incorporata.
9. [Avvisi e pannelli dei file](09-Avvisi_e_pannelli_dei_file.html) - `alert` e
   `filepanel`.
10. [Finestre](10-Finestre.html) - aprire, chiudere e controllare le finestre
    dell'applicazione, e ricevere messaggi da esse.
11. [Viste e disegno](11-Viste.html) - viste, boxview, canvas, viste divise e a
    schede, e i comandi `draw`.
12. [Widget](12-Widget.html) - pulsanti, caselle di controllo, cursori, controlli
    di testo e gli altri controlli singoli.
13. [Widget di elenco](13-Widget_di_elenco.html) - listbox, dropbox, columnbox e
    treebox.
14. [Menu](14-Menu.html) - barre dei menu, sottomenu e menu a comparsa.
15. [Gestione multimediale](15-Gestione_multimediale.html) - bitmap, suono e
    stampa.
16. [Miscellanea](16-Miscellanea.html) - eseguire codice, parole riservate,
    sequenze di escape e altre cose varie.
17. [Librerie standard](17-Librerie_standard.html) - le librerie standard che
    accompagnano RenkuBASIC.

## Appendici

- [Appendice A](Appendice-A.html) - ogni comando e funzione, in ordine
  alfabetico, con i link al capitolo che ne parla.
- [Appendice B](Appendice-B.html) - comandi e funzioni esclusivi di RenkuBASIC.
- [Appendice C](Appendice-C.html) - comandi e funzioni di yab rimossi da
  RenkuBASIC.
- [Appendice D](Appendice-D.html) - lo stub `rkb_launcher`.
