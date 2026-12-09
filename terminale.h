#ifndef TERMINALE_H
#define TERMINALE_H
#include <algorithm>
#include <climits>
#include <print>
#include <string>
#include <string_view>
#include <vector>
#include <sys/ioctl.h>
#include <unistd.h>

// Larghezza del terminale; 80 se l'output non e' un terminale (pipe, test).
inline int colonne()
{
    winsize w{};
    return ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0 ? w.ws_col : 80;
}

inline int margine(int larghezza) { return std::max(0, (colonne() - larghezza) / 2); }

inline std::string centra(std::string_view testo)
{
    return std::string(margine(static_cast<int>(testo.size())), ' ').append(testo);
}

// Colora gli asterischi delle cornici dei menu.
inline std::string cornice(std::string_view riga)
{
    std::string r;
    for (char c : riga)
        r += c == '*' ? "\033[36m*\033[39m" : std::string(1, c);
    return r;
}

// espande i tab a 8 colonne senza contare le sequenze ANSI
inline std::string espandi(std::string_view s)
{
    std::string r;
    int col = 0;
    for (std::size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == '\033')
        {
            while (i < s.size() && s[i] != 'm')
                r += s[i++];
            r += 'm';
        }
        else if (s[i] == '\t')
        {
            const int n = 8 - col % 8;
            r.append(n, ' ');
            col += n;
        }
        else
        {
            r += s[i];
            col++;
        }
    }
    return r;
}

inline int visibili(std::string_view s)
{
    int n = 0;
    for (std::size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == '\033')
            while (i < s.size() && s[i] != 'm')
                i++;
        else
            n++;
    }
    return n;
}

// Stampa le righe centrate come un unico blocco: toglie l'indentazione comune e gli spazi finali,
// cosi' la forma (le cornici oblique) resta quella scritta. Restituisce lo spostamento da sommare
// alle colonne originali per allineare altro testo al blocco, come il prompt sotto un menu.
inline int stampaBlocco(std::vector<std::string> righe)
{
    int indent = INT_MAX, larghezza = 0;
    for (auto &r : righe)
    {
        r = espandi(r);
        r.erase(r.find_last_not_of(' ') + 1);
        const auto p = r.find_first_not_of(' ');
        if (p == std::string::npos)
            r.clear();
        else
            indent = std::min(indent, static_cast<int>(p));
    }
    if (indent == INT_MAX)
        indent = 0;
    for (const auto &r : righe)
        if (!r.empty())
            larghezza = std::max(larghezza, visibili(r) - indent);
    const int m = margine(larghezza);
    std::string out;
    for (const auto &r : righe)
    {
        if (!r.empty())
            out.append(m, ' ').append(r, indent, std::string::npos);
        out += '\n';
    }
    std::print("{}", out);
    return m - indent;
}

#endif
