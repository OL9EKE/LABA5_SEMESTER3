#include "Player.h"
#include "Bullet.h"
#include "Game.h"

Player::Player(int x, int y)
    : Entities(x, y, 0, 0, 1, 'A', 32), moveCooldown_(0), shotCooldown_(0) {}

void Player::update(Game& game) {
    const Input& in = game.currentInput();
    if (moveCooldown_ > 0) --moveCooldown_;
    if (shotCooldown_ > 0) --shotCooldown_;

    if (moveCooldown_ == 0) {
        if (in.left && x_ > 0) {
            --x_;
            moveCooldown_ = 1;
        } else if (in.right && x_ < game.width() - 1) {
            ++x_;
            moveCooldown_ = 1;
        }
    }
    if (in.fire && shotCooldown_ == 0) {
        game.spawn(new PlayerBullet(x_, y_ - 1));
        shotCooldown_ = 6;
    }
}
