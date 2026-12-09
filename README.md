# Sudoku

Sudoku da terminale in C++26 (progetto del 2007-08, rimesso in piedi). Tutti i testi sono in italiano.

## Compilazione

| Comando | Cosa fa |
|---------|---------|
| `make` | compila con il `g++` locale in `target/sudoku` (serve g++ 14 o successivo, per C++26 e `<print>`) |
| `make run` | compila, se serve, ed esegue |
| `make docker` | compila in Docker (g++ 14, Debian trixie) e produce `target/sudoku`, un binario Linux statico |
| `make clean` | elimina la cartella `target` |

Con `make docker` l'architettura del compilatore (`-march`) è `x86-64` su amd64 e `armv8-a` su arm64.
Per sceglierne un'altra:

```sh
make docker MARCH=<valore>
```

ad esempio `MARCH=native` per una build ottimizzata per la macchina che compila.

## Come si gioca

Si avvia con `./target/sudoku` (oppure `make run`).

Menu principale:

1. gioca con il Sudoku predefinito, incluso nel programma
2. gioca con un Sudoku generato casualmente, con soluzione unica
3. gioca con un Sudoku inserito da te, riga per riga (`0` per le caselle vuote)
4. carica una partita salvata

Durante la partita si può inserire o cancellare un numero, riavviare, vedere la soluzione e salvare.
Si può sbagliare: l'inserimento non controlla le regole, ma la soluzione viene rifiutata se i numeri inseriti sono in conflitto.
Quando la griglia è completa e corretta, la partita termina con un messaggio di vittoria.

I numeri fissi sono in blu grassetto e non si possono cancellare, quelli inseriti sono in verde, le cornici dei menu in ciano.
Il programma usa i colori del terminale e centra logo, menu e messaggi in base alla sua larghezza.

## Partite salvate

Le partite si salvano nella cartella corrente come `<nome>.su`. Il nome può contenere lettere, numeri, `_` e `-` (massimo 32 caratteri).

Il file ha due righe di 81 cifre: prima i numeri fissi, poi la griglia corrente (`0` per le caselle vuote).
I vecchi file di una sola riga si caricano ancora.

## Sviluppo

Il branch principale è `main` (in precedenza `master`): chi ha un clone vecchio può aggiornarlo con

```sh
git branch -m master main
git fetch origin
git branch -u origin/main main
git remote set-head origin -a
```

La documentazione originale è in `doc/sudoku.pdf`.
