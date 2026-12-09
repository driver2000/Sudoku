#include <algorithm>
#include <charconv>
#include <chrono>
#include <cstdio>
#include <cctype>
#include <cstdlib>
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <print>
#include <random>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include "progressbar.h"
#include "sudoku.h"

using namespace std::chrono_literals;

enum class Esito { ok, assente, invalido };

constexpr std::string_view predefinito = "530070000600195000098000060800060003400803001700020006060000280000419005000080079";

void attendi(std::chrono::milliseconds ms) { std::this_thread::sleep_for(ms); }

// Unico punto di lettura: svuota stdout prima (std::print e std::cin non sono sincronizzati)
// ed esce se l'input finisce, cosi' non ci sono cicli infiniti.
std::string leggiRiga()
{
    std::fflush(stdout);
    std::string s;
    if (!std::getline(std::cin, s))
    {
        std::println("\n{}", centra("Grazie per aver giocato !!! ;-)"));
        std::exit(0); // senza input non si puo' continuare
    }
    if (!s.empty() && s.back() == '\r')
        s.pop_back();
    return s;
}

// Rilegge finche' la riga e' interamente un intero in [min, max].
int leggiNumero(const std::string &prompt, int min, int max, const std::string &errore)
{
    for (;;)
    {
        std::print("{}", prompt);
        std::string s = leggiRiga();
        const auto b = s.find_first_not_of(" \t");
        const auto e = s.find_last_not_of(" \t");
        if (b != std::string::npos)
        {
            const char *inizio = s.data() + b, *fine = s.data() + e + 1;
            int v = 0;
            const auto [p, ec] = std::from_chars(inizio, fine, v);
            if (ec == std::errc{} && p == fine && v >= min && v <= max)
                return v;
        }
        std::println("{}", errore);
    }
}

// Il nome diventa un percorso di file: solo lettere, numeri, _ e - (niente / o ..).
std::string leggiNome(const std::string &prompt)
{
    for (;;)
    {
        std::print("{}", prompt);
        std::string s = leggiRiga();
        const bool ok = !s.empty() && s.size() <= 32 &&
                        std::ranges::all_of(s, [](unsigned char c) { return std::isalnum(c) || c == '_' || c == '-'; });
        if (ok)
            return s;
        std::println("Nome non valido: usa lettere, numeri, _ e - (max 32)");
    }
}

void pausa()
{
    std::println("{}", centra("Premere INVIO per continuare..."));
    leggiRiga();
}

bool soloCifre(std::string_view s)
{
    return s.size() == 81 && std::ranges::all_of(s, [](char c) { return c >= '0' && c <= '9'; });
}

Sudoku daCifre(std::string_view cifre)
{
    Sudoku s;
    for (int p = 0; p < 81; p++)
        s.setNumber(p / 9, p % 9, static_cast<short>(cifre[p] - '0'));
    s.fissa();
    return s;
}

// Una riga: puzzle da giocare. Due righe: numeri fissi e griglia corrente, e ogni numero fisso deve
// coincidere con la griglia. Il chiamante distingue file assente da file non valido.
std::pair<Esito, Sudoku> caricaFile(const std::string &path)
{
    std::ifstream file(path);
    if (!file.is_open())
        return {Esito::assente, {}};
    std::string righe[2], riga;
    int n = 0;
    while (n < 2 && std::getline(file, riga))
    {
        std::erase_if(riga, [](char c) { return c == '\r' || c == ' ' || c == '\t'; });
        if (!riga.empty())
            righe[n++] = riga;
    }
    if (n == 0 || !soloCifre(righe[0]) || (n == 2 && !soloCifre(righe[1])))
        return {Esito::invalido, {}};
    Sudoku s = daCifre(righe[0]);
    for (int p = 0; p < 81; p++)
    {
        if (n == 2 && righe[0][p] != '0' && righe[0][p] != righe[1][p])
            return {Esito::invalido, {}};
        if (n == 2)
            s.setNumber(p / 9, p % 9, static_cast<short>(righe[1][p] - '0'));
    }
    return {Esito::ok, s};
}

// Formato a due righe, lo stesso che legge caricaFile.
bool salvaFile(const Sudoku &s, const std::string &path)
{
    std::ofstream file(path, std::ios::trunc);
    file << s.toString(true) << '\n' << s.toString(false) << '\n';
    return file.good();
}

// Splash: il logo scompare da sinistra ridisegnando sul posto (cursore a casa, senza clear a ogni frame) per non sfarfallare.
void print()
{
    static constexpr std::string_view s[7] = {" SSSS U   U DDD    OOO  K    K U   U",
                                              "S     U   U D  D  O   O K   K  U   U",
                                              "S     U   U D   D O   O K  K   U   U",
                                              " SSS  U   U D   D O   O KKK    U   U",
                                              "    S U   U D   D O   O K  K   U   U",
                                              "    S U   U D  D  O   O K   K  U   U",
                                              "SSSS   UUU  DDD    OOO  K    K  UUU "};
    const std::string m(margine(static_cast<int>(s[0].size())), ' ');
    auto quadro = [&](std::size_t k) {
        std::string q = "\033[H\n";
        for (auto riga : s)
            q += std::format("{}{}{}\n", m, std::string(k, ' '), riga.substr(k));
        std::print("{}", q);
        std::fflush(stdout);
    };
    std::print("\033[2J\033[?25l");
    quadro(0);
    attendi(750ms);
    for (std::size_t k = 1; k < s[0].size(); k++)
    {
        quadro(k);
        attendi(30ms);
    }
    std::print("\033[2J\033[H\033[?25h");
}

const std::string sceltaErrata = "Rivedi il menu', hai effettuato una scelta errata";

int menu()
{
    Sudoku{}.viewSudoku(true);
    const int off = stampaBlocco({"", "", "",
                                  cornice("\t        * * * * * * * M * E * N * U * * * * * * *   "),
                                  cornice("\t       *   1 - Gioca con Sudoku predefinito      *  "),
                                  cornice("\t      *   2 - Gioca Sudoku generato casualmente   * "),
                                  cornice("\t     *   3 - Gioca con un Sudoku creato da te      *"),
                                  cornice("\t      *   4 - Carica Sudoku salvato               * "),
                                  cornice("\t       *   0 - Alla prossima :-)                 *  "),
                                  cornice("\t        * * * * * * * * * * * * * * * * * * * * *   ")});
    // 29 e' la colonna originale del prompt: `off` la sposta insieme alla cornice centrata.
    return leggiNumero(std::string(std::max(0, 29 + off), ' ') + "Scegli : ", 0, 4, sceltaErrata);
}

void menu1(Sudoku &s)
{
    // Stato a inizio partita, a cui torna "Riavvia".
    const Sudoku iniziale = s;
    const std::string erroreCifra = "Attento, devi inserire un numero fra 1 e 9";
    for (;;)
    {
        s.viewSudoku();
        const int off = stampaBlocco({cornice("\t\t   **** P * A * R * T * I * T * A **** "),
                                      cornice("\t\t  *   1 - Inserisci numero            *"),
                                      cornice("\t\t  *   2 - Cancella numero             *"),
                                      cornice("\t\t  *   3 - Riavvia Sudoku              *"),
                                      cornice("\t\t  *   4 - Soluzione                   *"),
                                      cornice("\t\t  *   5 - Salva Sudoku                *"),
                                      cornice("\t\t  *   0 - ..torna al menu' principale *"),
                                      cornice("\t\t   *********************************** ")});
        // 30 e' la colonna originale del prompt, spostata di `off` come nel menu principale.
        switch (leggiNumero(std::string(std::max(0, 30 + off), ' ') + "Scegli : ", 0, 5, sceltaErrata))
        {
        case 1:
        {
            const int n = leggiNumero("NUMERO : ", 1, 9, erroreCifra);
            const int i = leggiNumero("RIGA : ", 1, 9, erroreCifra) - 1;
            const int j = leggiNumero("COLONNA : ", 1, 9, erroreCifra) - 1;
            if (s.getNumber(i, j) != 0)
            {
                std::println("{}", centra("Posizione occupata"));
                pausa();
                break;
            }
            s.setNumber(i, j, static_cast<short>(n));
            if (s.risolto())
            {
                s.viewSudoku();
                std::println("\n{}\a", centra("Complimenti, hai risolto il Sudoku!"));
                pausa();
                return;
            }
            break;
        }
        case 2:
        {
            const int i = leggiNumero("RIGA : ", 1, 9, erroreCifra) - 1;
            const int j = leggiNumero("COLONNA : ", 1, 9, erroreCifra) - 1;
            if (s.isFixed(i, j))
            {
                std::println("{}", centra("Numero fisso, non puoi cancellarlo"));
                pausa();
            }
            else
                s.setNumber(i, j);
            break;
        }
        case 3:
            s = iniziale;
            break;
        case 4:
            if (!s.resolveSudoku())
            {
                std::println("\n{}", centra("Soluzione non trovata!"));
                pausa();
            }
            break;
        case 5:
        {
            const std::string nome = leggiNome("Inserisci il nome della partita da salvare\n");
            if (!salvaFile(s, nome + ".su"))
            {
                std::println("{}", centra("Impossibile salvare la partita"));
                pausa();
                break;
            }
            std::println("");
            progressBar();
            std::println("\n\n{}\a", centra("Partita Salvata!"));
            attendi(2s);
            break;
        }
        default:
            return;
        }
    }
}

std::optional<Sudoku> inputSudoku()
{
    Sudoku s;
    std::println("Digita le righe del Sudoku(0 per le caselle vuote)");
    for (int r = 0; r < 9; r++)
    {
        for (;;)
        {
            std::print("Riga {} : ", r + 1);
            std::string riga = leggiRiga();
            std::erase(riga, ' ');
            if (riga.size() == 9 && std::ranges::all_of(riga, [](char c) { return c >= '0' && c <= '9'; }))
            {
                for (int j = 0; j < 9; j++)
                    s.setNumber(r, j, static_cast<short>(riga[j] - '0'));
                break;
            }
            std::println("Attento, devi inserire 9 numeri fra 0 e 9");
        }
        std::println("la  riga {} e' stata completata", r + 1);
    }
    s.fissa();
    if (!s.valida() || s.contaSoluzioni(1) == 0)
    {
        std::println("{}", centra("Sudoku non valido: nessuna soluzione"));
        pausa();
        return std::nullopt;
    }
    return s;
}

void apri(const std::string &path)
{
    auto [esito, s] = caricaFile(path);
    if (esito != Esito::ok)
    {
        std::println("{}", centra(esito == Esito::assente ? "Impossibile aprire il file" : "File non valido"));
        pausa();
        return;
    }
    std::println("");
    progressBar();
    std::println("\n\n{}\a", centra("Partita Caricata!"));
    attendi(2s);
    menu1(s);
}

int main()
{
    std::mt19937 rng{std::random_device{}()};
    print();
    for (;;)
    {
        switch (menu())
        {
        case 1:
        {
            Sudoku s = daCifre(predefinito);
            menu1(s);
            break;
        }
        case 2:
        {
            Sudoku s;
            s.sudokuRand(rng);
            menu1(s);
            break;
        }
        case 3:
            if (auto s = inputSudoku())
                menu1(*s);
            break;
        case 4:
            apri(leggiNome("Nome della partita da caricare : ") + ".su");
            break;
        default:
            std::print("\033[2J\033[H");
            std::println("{}", centra("Grazie per aver giocato !!! ;-)"));
            attendi(2s);
            return 0;
        }
    }
}
