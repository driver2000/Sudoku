#ifndef SUDOKU_H
#define SUDOKU_H
#include <algorithm>
#include <array>
#include <format>
#include <numeric>
#include <print>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "terminale.h"

// Griglia 9x9 in ordine per righe (indice i*9+j, 0 = vuota); `fissi` segna le caselle del puzzle,
// che il giocatore non puo' cancellare.
class Sudoku
{
    std::array<short, 81> griglia{};
    std::array<bool, 81> fissi{};

    // Backtracking semplice sulla prima casella vuota. Conta le soluzioni complete in `trovate`;
    // a `limite` ritorna true lasciando la griglia riempita, altrimenti la griglia torna com'era.
    bool cerca(int &trovate, int limite)
    {
        const auto it = std::ranges::find(griglia, 0);
        if (it == griglia.end())
            return ++trovate == limite;
        const int pos = static_cast<int>(it - griglia.begin());
        for (short k = 1; k <= 9; k++)
            if (checkRules(k, pos / 9, pos % 9))
            {
                griglia[pos] = k;
                if (cerca(trovate, limite))
                    return true;
                griglia[pos] = 0;
            }
        return false;
    }

    // Come cerca, ma con i candidati in ordine casuale: produce una griglia completa diversa a ogni partita.
    bool riempi(std::mt19937 &rng)
    {
        const auto it = std::ranges::find(griglia, 0);
        if (it == griglia.end())
            return true;
        const int pos = static_cast<int>(it - griglia.begin());
        std::array<short, 9> ordine;
        std::iota(ordine.begin(), ordine.end(), short{1});
        std::ranges::shuffle(ordine, rng);
        for (short k : ordine)
            if (checkRules(k, pos / 9, pos % 9))
            {
                griglia[pos] = k;
                if (riempi(rng))
                    return true;
                griglia[pos] = 0;
            }
        return false;
    }

public:
    short getNumber(int i, int j) const { return griglia[i * 9 + j]; }
    void setNumber(int i, int j, short n = 0) { griglia[i * 9 + j] = n; } // senza controllo delle regole: il giocatore puo' sbagliare
    bool isFixed(int i, int j) const { return fissi[i * 9 + j]; }

    // Da chiamare quando il puzzle e' definito: tutte le caselle non vuote diventano fisse.
    void fissa()
    {
        for (int p = 0; p < 81; p++)
            fissi[p] = griglia[p] != 0;
    }

    // Vera solo se la casella e' vuota e n non compare in riga, colonna e riquadro 3x3.
    // La usa il solver; l'inserimento del giocatore non la chiama.
    bool checkRules(short n, int i, int j) const
    {
        if (i < 0 || i > 8 || j < 0 || j > 8 || n < 1 || n > 9)
            return false;
        if (griglia[i * 9 + j] != 0)
            return false;
        for (int k = 0; k < 9; k++)
            if (griglia[i * 9 + k] == n || griglia[k * 9 + j] == n)
                return false;
        for (int k = i / 3 * 3; k < i / 3 * 3 + 3; k++)
            for (int z = j / 3 * 3; z < j / 3 * 3 + 3; z++)
                if (griglia[k * 9 + z] == n)
                    return false;
        return true;
    }

    // Cerca conflitti tra le cifre presenti (una maschera di bit per riga, colonna e riquadro); le caselle vuote non contano.
    bool valida() const
    {
        std::array<unsigned, 9> righe{}, colonne{}, box{};
        for (int p = 0; p < 81; p++)
        {
            const short n = griglia[p];
            if (n == 0)
                continue;
            const unsigned bit = 1u << n;
            unsigned &r = righe[p / 9], &c = colonne[p % 9], &b = box[p / 27 * 3 + p % 9 / 3];
            if ((r | c | b) & bit)
                return false;
            r |= bit;
            c |= bit;
            b |= bit;
        }
        return true;
    }

    bool piena() const { return std::ranges::none_of(griglia, [](short n) { return n == 0; }); }
    bool risolto() const { return piena() && valida(); }

    // Risolve sul posto. Con cifre in conflitto fallisce subito; se fallisce la griglia non cambia.
    bool resolveSudoku()
    {
        if (!valida())
            return false;
        int trovate = 0;
        return cerca(trovate, 1);
    }

    // Conta le soluzioni su una copia, fermandosi a `limite`: con limite 2 si sa se la soluzione e' unica.
    int contaSoluzioni(int limite) const
    {
        if (!valida())
            return 0;
        Sudoku copia = *this;
        int trovate = 0;
        copia.cerca(trovate, limite);
        return trovate;
    }

    // Parte da una griglia completa casuale e svuota 50-59 caselle, tenendo un vuoto solo se la soluzione
    // resta unica; se non ci riesce ne lascia meno.
    void sudokuRand(std::mt19937 &rng)
    {
        griglia.fill(0);
        riempi(rng);
        int zeri = 50 + static_cast<int>(rng() % 10);
        std::array<int, 81> indici;
        std::iota(indici.begin(), indici.end(), 0);
        std::ranges::shuffle(indici, rng);
        for (int p : indici)
        {
            if (zeri == 0)
                break;
            const short salvato = griglia[p];
            griglia[p] = 0;
            if (contaSoluzioni(2) == 1)
                zeri--;
            else
                griglia[p] = salvato;
        }
        fissa();
    }

    // Pulisce lo schermo e stampa logo e griglia come un unico blocco centrato; con soloLogo, solo il logo (menu).
    void viewSudoku(bool soloLogo = false) const
    {
        static constexpr const char *logo[5] = {" SSS U  U DDD   OO  K  K U  U",
                                                "S    U  U D  D O  O K K  U  U",
                                                " SS  U  U D  D O  O KK   U  U",
                                                "   S U  U D  D O  O K K  U  U",
                                                "SSS   UU  DDD   OO  K  K  UU "};
        std::vector<std::string> righe;
        for (const char *riga : logo)
            righe.push_back(std::string("\t\t      ") + riga);
        if (!soloLogo)
        {
            righe.push_back("");
            righe.push_back("\t\t\t  1 2 3   4 5 6   7 8 9  ");
            righe.push_back("");
            righe.push_back("\t\t\t-------------------------");
            for (int i = 0; i < 9; i++)
            {
                std::string r = std::format("\t\t     {}  | ", i + 1);
                for (int j = 0; j < 9; j++)
                {
                    const short n = griglia[i * 9 + j];
                    if (n == 0)
                        r += "  ";
                    else if (fissi[i * 9 + j])
                        r += std::format("\033[1;34m{}\033[22;39m ", n);
                    else
                        r += std::format("\033[32m{}\033[39m ", n);
                    if ((j + 1) % 3 == 0)
                        r += "| ";
                }
                righe.push_back(r);
                if ((i + 1) % 3 == 0 && i < 8)
                    righe.push_back("\t\t\t|-----------------------|");
                else if (i == 8)
                    righe.push_back("\t\t\t-------------------------");
            }
        }
        std::print("\033[2J\033[H\n");
        stampaBlocco(std::move(righe));
    }

    // 81 cifre; con soloFissi le caselle del giocatore diventano 0. E' il formato delle righe nei file salvati.
    std::string toString(bool soloFissi) const
    {
        std::string s(81, '0');
        for (int p = 0; p < 81; p++)
            if (!soloFissi || fissi[p])
                s[p] = static_cast<char>('0' + griglia[p]);
        return s;
    }
};

#endif
