#include "Console.h"
#include <chrono>
#include <cstdio>
#include <thread>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <conio.h>

void Console::init() {
    SetConsoleOutputCP(CP_UTF8);   // русский текст
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(h, &mode);
    SetConsoleMode(h, mode | 0x0004);  // ENABLE_VIRTUAL_TERMINAL_PROCESSING: цвета ANSI
    write("\033[2J\033[?25l");         // очистить экран, скрыть курсор
}

void Console::restore() {
    write("\033[0m\033[?25h\n");
}

void Console::readInput(Input& in) {
    in.left  = (GetAsyncKeyState(VK_LEFT)  & 0x8000) || (GetAsyncKeyState('A') & 0x8000);
    in.right = (GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000);
    in.fire  = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
    in.quit  = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) || (GetAsyncKeyState('Q') & 0x8000);
    while (_kbhit()) _getch();         // очищаем буфер, чтобы клавиши не «печатались»
}

#else
#include <termios.h>
#include <unistd.h>

static termios g_old;

void Console::init() {
    tcgetattr(STDIN_FILENO, &g_old);
    termios t = g_old;
    t.c_lflag &= ~(ICANON | ECHO);
    t.c_cc[VMIN] = 0;                  // read() не блокируется
    t.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
    write("\033[2J\033[?25l");
}

void Console::restore() {
    tcsetattr(STDIN_FILENO, TCSANOW, &g_old);
    write("\033[0m\033[?25h\n");
}

void Console::readInput(Input& in) {
    in = Input();
    unsigned char buf[64];
    int n;
    while ((n = static_cast<int>(read(STDIN_FILENO, buf, sizeof(buf)))) > 0) {
        for (int i = 0; i < n; ++i) {
            unsigned char c = buf[i];
            if (c == 27) {
                if (i + 2 < n && buf[i + 1] == '[') {   // стрелки: ESC [ C / ESC [ D
                    if (buf[i + 2] == 'D') in.left = true;
                    if (buf[i + 2] == 'C') in.right = true;
                    i += 2;
                } else {
                    in.quit = true;
                }
            } else if (c == ' ') in.fire = true;
            else if (c == 'a' || c == 'A') in.left = true;
            else if (c == 'd' || c == 'D') in.right = true;
            else if (c == 'q' || c == 'Q') in.quit = true;
        }
    }
}
#endif

void Console::write(const std::string& s) {
    std::fwrite(s.data(), 1, s.size(), stdout);
    std::fflush(stdout);
}

void Console::sleepMs(int ms) {
    if (ms > 0) std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}
