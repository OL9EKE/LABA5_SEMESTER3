#pragma once
#include <list>
#include <vector>
#include "Console.h"
#include "Entities.h"

class Player;

class Game {
    int width_, height_;
    std::list<Entities*> entities_;     // все сущности хранятся через указатель на базовый класс
    std::vector<Entities*> pending_;    // новые сущности (добавляются после обхода списка)
    Player* player_;
    Input input_;
    bool gameOn_;
    int score_, lives_, wave_;

    void spawnWave();                   // создать новую волну пришельцев
    void resolveCollisions();           // обработка столкновений
    void removeDead();                  // удалить погибшие объекты
    void loseLife();
    int aliveAliens() const;

public:
    Game(int width, int height);
    ~Game();

    void run();                         // главный игровой цикл
    void input();                       // чтение клавиш
    void draw();                        // отрисовка
    void update();                      // обновление всех сущностей (полиморфизм)

    void spawn(Entities* e) { pending_.push_back(e); }
    int width() const { return width_; }
    int height() const { return height_; }
    const Input& currentInput() const { return input_; }
    int random(int n) const;            // случайное число [0, n)
};
