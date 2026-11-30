#include "Game.h"
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <string>
#include "Alien.h"
#include "Bullet.h"
#include "Player.h"

static const int TICK_MS = 50;   // длительность такта: 20 тактов в секунду

Game::Game(int width, int height)
    : width_(width), height_(height), player_(nullptr), gameOn_(true),
      score_(0), lives_(3), wave_(1) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    player_ = new Player(width_ / 2, height_ - 1);
    entities_.push_back(player_);
    spawnWave();
}

Game::~Game() {
    for (Entities* e : entities_) delete e;
    for (Entities* e : pending_) delete e;
}

int Game::random(int n) const { return std::rand() % n; }

void Game::spawnWave() {
    const char types[] = {'O', 'V', 'M', 'W'};
    int rows = (wave_ < 2) ? 3 : 4;
    for (int r = 0; r < rows; ++r) {
        for (int i = 0; i < 8; ++i) {
            int x = 2 + i * 3;
            int y = 1 + r * 2;
            entities_.push_back(createAlien(types[r], x, y, wave_));
        }
    }
}

void Game::run() {
    Console::init();
    while (gameOn_) {
        auto t0 = std::chrono::steady_clock::now();
        input();
        draw();
        update();
        auto t1 = std::chrono::steady_clock::now();
        int spent = static_cast<int>(
            std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count());
        Console::sleepMs(TICK_MS - spent);
    }
    draw();
    Console::write("\n  ИГРА ОКОНЧЕНА!  Ваш счёт: " + std::to_string(score_) +
                   ",  достигнута волна: " + std::to_string(wave_) + "\n");
    Console::restore();
}

void Game::input() {
    Console::readInput(input_);
    if (input_.quit) gameOn_ = false;
}

void Game::draw() {
    struct Cell { char ch; int color; };
    std::vector<Cell> grid(static_cast<size_t>(width_ * height_), Cell{' ', 0});
    for (Entities* e : entities_) {
        if (!e->alive()) continue;
        if (e->x() < 0 || e->x() >= width_ || e->y() < 0 || e->y() >= height_) continue;
        grid[e->y() * width_ + e->x()] = Cell{e->symbol(), e->color()};
    }

    std::string out = "\033[H\033[0m";
    out += " Счёт: " + std::to_string(score_) + "   Жизни: " + std::to_string(lives_) +
           "   Волна: " + std::to_string(wave_) + "\033[K\n";
    std::string border = "+" + std::string(width_, '-') + "+";
    out += border + "\n";
    for (int y = 0; y < height_; ++y) {
        out += "|";
        int cur = 0;
        for (int x = 0; x < width_; ++x) {
            const Cell& c = grid[y * width_ + x];
            if (c.color != cur) {
                out += "\033[" + std::to_string(c.color) + "m";
                cur = c.color;
            }
            out += c.ch;
        }
        out += "\033[0m|\n";
    }
    out += border + "\n";
    out += " Управление: стрелки или A/D - движение, пробел - огонь, Q/Esc - выход\033[K\n";
    Console::write(out);
}

void Game::update() {
    // Полиморфизм: у каждого объекта вызывается его собственная версия update()
    for (Entities* e : entities_) {
        if (e->alive()) e->update(*this);
    }
    resolveCollisions();

    for (Entities* e : pending_) entities_.push_back(e);
    pending_.clear();
    removeDead();

    if (lives_ <= 0) {
        gameOn_ = false;
    } else if (aliveAliens() == 0) {   // волна уничтожена
        ++wave_;
        score_ += 100;
        spawnWave();
    }
}

void Game::loseLife() { --lives_; }

int Game::aliveAliens() const {
    int count = 0;
    for (Entities* e : entities_)
        if (e->alive() && e->kind() == EntityKind::Alien) ++count;
    return count;
}

void Game::resolveCollisions() {
    // 1) пришелец добрался до земли (нижняя строка поля)
    for (Entities* a : entities_) {
        if (a->alive() && a->kind() == EntityKind::Alien && a->y() >= height_ - 1) {
            a->kill();
            loseLife();
        }
    }
    // 2) попарные столкновения
    for (Entities* a : entities_) {
        if (!a->alive()) continue;
        for (Entities* b : entities_) {
            if (a == b || !b->alive() || !a->alive()) continue;
            if (a->x() != b->x() || a->y() != b->y()) continue;

            if (a->kind() == EntityKind::PlayerBullet && b->kind() == EntityKind::Alien) {
                Alien* al = static_cast<Alien*>(b);
                a->kill();
                al->kill();
                score_ += al->points();
                al->onDeath(*this);
            } else if (a->kind() == EntityKind::AlienBullet && b->kind() == EntityKind::Player) {
                a->kill();
                loseLife();
            } else if (a->kind() == EntityKind::Alien && b->kind() == EntityKind::Player) {
                a->kill();
                loseLife();
            } else if (a->kind() == EntityKind::PlayerBullet && b->kind() == EntityKind::AlienBullet) {
                a->kill();
                b->kill();
            }
        }
    }
}

void Game::removeDead() {
    for (auto it = entities_.begin(); it != entities_.end();) {
        if (!(*it)->alive()) {
            delete *it;
            it = entities_.erase(it);
        } else {
            ++it;
        }
    }
}
