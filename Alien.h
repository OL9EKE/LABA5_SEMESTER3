#pragma once
#include "Entities.h"

// Базовый класс пришельца. Общее поведение: ходит вправо, у стены
// опускается на строку вниз и меняет направление на противоположное.
class Alien : public Entities {
protected:
    int moves_;                                  // сколько шагов сделал пришелец
    virtual void afterMove(Game&) {}             // «хук» для особого поведения после шага
public:
    Alien(int x, int y, int speed, char symbol, int color);
    void update(Game& game) override;
    EntityKind kind() const override { return EntityKind::Alien; }

    virtual int points() const = 0;              // очки за убийство
    virtual void onDeath(Game&) {}               // что происходит после смерти
};

// V - обычный пришелец
class AlienV : public Alien {
public:
    AlienV(int x, int y, int speed) : Alien(x, y, speed, 'V', 36) {}
    int points() const override { return 10; }
};

// O - стреляющий пришелец
class AlienO : public Alien {
public:
    AlienO(int x, int y, int speed) : Alien(x, y, speed, 'O', 35) {}
    void update(Game& game) override;
    int points() const override { return 20; }
};

// W - быстрый пришелец: каждые 3 шага опускается ещё на одну строку
class AlienW : public Alien {
protected:
    void afterMove(Game& game) override;
public:
    AlienW(int x, int y, int speed) : Alien(x, y, speed, 'W', 31) {}
    int points() const override { return 30; }
};

// M - медленный пришелец (вдвое медленнее обычного), после смерти становится быстрым W
class AlienM : public Alien {
public:
    AlienM(int x, int y, int speed) : Alien(x, y, speed, 'M', 33) {}
    int points() const override { return 15; }
    void onDeath(Game& game) override;
};

// Фабричная функция: создаёт пришельца нужного типа по символу
Alien* createAlien(char type, int x, int y, int wave);
