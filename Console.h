#pragma once
#include <string>

// Состояние клавиш на текущем такте
struct Input {
    bool left = false;
    bool right = false;
    bool fire = false;
    bool quit = false;
};

// Работа с консолью (Windows / Linux / macOS)
namespace Console {
    void init();                   // подготовка консоли
    void restore();                // возврат настроек
    void readInput(Input& in);     // неблокирующее чтение клавиш
    void write(const std::string& s);
    void sleepMs(int ms);
}
