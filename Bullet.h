#pragma once
#include "Entities.h"

// Общий класс пули: летит по вертикали и исчезает за границей поля
class Bullet : public Entities {
public:
    Bullet(int x, int y, int dy, int speed, char symbol, int color)
        : Entities(x, y, 0, dy, speed, symbol, color) {}
    void update(Game& game) override;
};

// Пуля игрока: летит вверх, быстро
class PlayerBullet : public Bullet {
public:
    PlayerBullet(int x, int y) : Bullet(x, y, -1, 1, '|', 33) {}
    EntityKind kind() const override { return EntityKind::PlayerBullet; }
};

// Пуля пришельца: летит вниз, медленнее
class AlienBullet : public Bullet {
public:
    AlienBullet(int x, int y) : Bullet(x, y, 1, 3, '!', 31) {}
    EntityKind kind() const override { return EntityKind::AlienBullet; }
};
