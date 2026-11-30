#include "Alien.h"
#include "Bullet.h"
#include "Game.h"

// Базовые периоды движения (в тактах): чем меньше, тем быстрее
static const int PERIOD_NORMAL = 10;
static const int PERIOD_SLOW = 20;   // M: вдвое медленнее обычного
static const int PERIOD_FAST = 6;    // W: быстрый

// С ростом номера волны пришельцы ускоряются, но не быстрее 2 тактов на шаг
static int periodFor(int base, int wave) {
    int p = base - (wave - 1);
    return p < 2 ? 2 : p;
}

Alien::Alien(int x, int y, int speed, char symbol, int color)
    : Entities(x, y, 1, 0, speed, symbol, color), moves_(0) {}

void Alien::update(Game& game) {
    if (!tick()) return;
    int nx = x_ + dx_;
    if (nx < 0 || nx >= game.width()) {
        ++y_;          // встретили стену: вниз на одну строку
        dx_ = -dx_;    // и разворот
    } else {
        x_ = nx;
    }
    ++moves_;
    afterMove(game);
}

void AlienO::update(Game& game) {
    Alien::update(game);
    // небольшой шанс выстрела на каждом такте
    if (game.random(250) == 0) {
        game.spawn(new AlienBullet(x_, y_ + 1));
    }
}

void AlienW::afterMove(Game&) {
    if (moves_ % 3 == 0) ++y_;
}

void AlienM::onDeath(Game& game) {
    AlienW* fast = new AlienW(x_, y_, PERIOD_FAST);
    fast->setDirection(dx_, 0);   // новый пришелец продолжает двигаться в ту же сторону
    game.spawn(fast);
}

Alien* createAlien(char type, int x, int y, int wave) {
    switch (type) {
        case 'O': return new AlienO(x, y, periodFor(PERIOD_NORMAL, wave));
        case 'M': return new AlienM(x, y, periodFor(PERIOD_SLOW, wave));
        case 'W': return new AlienW(x, y, periodFor(PERIOD_FAST, wave));
        default:  return new AlienV(x, y, periodFor(PERIOD_NORMAL, wave));
    }
}
