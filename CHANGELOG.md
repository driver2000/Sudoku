# Changelog

Formato basato su [Keep a Changelog](https://keepachangelog.com/it/1.1.0/).

## [Non rilasciato]

### Aggiunto
- `Makefile` con i target `make`, `make run`, `make docker` e `make clean`; il binario va in `target/sudoku`.
- `Dockerfile` che compila un binario Linux statico con g++ 14 (Debian trixie); l'architettura si sceglie con `MARCH`.
- Il Sudoku predefinito è incluso nel programma.
- Colori: numeri fissi in blu grassetto, numeri inseriti in verde, cornici dei menu in ciano; sfondo e testo restano quelli del terminale.
- Logo, griglia, menu, barra di avanzamento e messaggi centrati sulla larghezza del terminale.
- Riconoscimento della vittoria quando la griglia è completa e corretta.
- Formato di salvataggio a due righe (numeri fissi, poi griglia corrente); i vecchi file di una riga si caricano ancora.
- `terminal.h`: larghezza del terminale e stampa centrata dei blocchi di testo.
- Commenti brevi sui pezzi chiave (solver, generatore, formato dei file, centratura).
- `CHANGELOG.md`; `README` diventa `README.md`.

### Modificato
- Programma riscritto in C++26 (`std::array`, `<random>`, `std::print`, `<chrono>`/`<thread>`), senza `new`/`delete` né `system()`.
- La generazione casuale produce Sudoku con soluzione unica.
- L'animazione iniziale ridisegna lo schermo sul posto, senza flicker.
- Il branch principale è stato rinominato da `master` a `main`.
- Metodi interni della classe `Sudoku` rinominati in inglese: `search`, `fill`, `fix`.
- Quasi tutti i commenti originali rimossi; fine riga LF.

### Corretto
- Il programma non compilava più (`system("cls")`, `system("pause")`, `system("color F")`, header mancanti).
- Overflow di `sprintf` nella barra di avanzamento, che inoltre non veniva mai svuotata.
- Cicli infiniti con input non numerico o a fine input.
- Ciclo infinito di `putZero` nella generazione casuale.
- Una 82ª cella spuria letta alla fine del file di caricamento.
- Accesso fuori dai limiti inserendo coordinate non valide.
- I numeri fissi si potevano cancellare.
- La soluzione veniva calcolata anche con numeri in conflitto; ora viene rifiutata.
- File mancante o non valido faceva uscire il programma; ora si torna al menu.
- Nomi di partita come `../x` potevano scrivere fuori dalla cartella corrente; ora sono rifiutati.
- L'opzione 1 non funzionava più perché dipendeva da `sudoku.su` nella cartella corrente.

### Rimosso
- `sudoku.su`.
