#ifndef PROGRESS_BAR_H
#define PROGRESS_BAR_H
#include <chrono>
#include <cstdio>
#include <print>
#include <string>
#include <thread>

inline void progressBar()
{
    using namespace std::chrono_literals;
    for (int i = 0; i <= 40; i++)
    {
        std::string barra(i, '=');
        if (i < 40)
            barra += "\\|/-"[i % 4];
        barra.resize(40, ' ');
        std::print("\t\t[{}] {:.2f}%\r", barra, i * 2.5);
        std::fflush(stdout);
        std::this_thread::sleep_for(35ms);
    }
}

#endif
