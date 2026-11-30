#include "Bullet.h"
#include "Game.h"

void Bullet::update(Game& game) {
    if (tick()) {
        y_ += dy_;
    }
    if (y_ < 0 || y_ >= game.height()) {
        alive_ = false;  // вылетела за поле
    }
}
