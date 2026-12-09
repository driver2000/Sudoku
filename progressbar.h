#ifndef PROGRESS_BAR_H
#define PROGRESS_BAR_H
#include <chrono>
#include <cstdio>
#include <print>
#include <string>
#include <thread>
#include "terminale.h"

// Barra da 40 caselle con uno spinner in testa, centrata. Ridisegna la stessa riga con \r e svuota stdout
// a ogni frame: con il buffer a righe altrimenti non si vedrebbe l'animazione.
inline void progressBar()
{
    using namespace std::chrono_literals;
    const std::string rientro(margine(50), ' ');
    for (int i = 0; i <= 40; i++)
    {
        std::string barra(i, '=');
        if (i < 40)
            barra += "\\|/-"[i % 4];
        barra.resize(40, ' ');
        std::print("{}[{}] {:.2f}%\r", rientro, barra, i * 2.5);
        std::fflush(stdout);
        std::this_thread::sleep_for(35ms);
    }
}

#endif
