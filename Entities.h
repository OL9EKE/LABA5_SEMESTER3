#pragma once
// Базовый класс всех игровых сущностей (пришельцы, пули, игрок).

class Game;  // опережающее объявление, чтобы избежать циклических включений

// Вид сущности: нужен игре, чтобы понимать, кто с кем столкнулся
enum class EntityKind { Player, Alien, PlayerBullet, AlienBullet };

class Entities {
protected:
    int x_, y_;        // координаты
    int dx_, dy_;      // направление движения (-1, 0, 1)
    int speed_;        // скорость: сущность двигается раз в speed_ тактов (меньше = быстрее)
    int counter_;      // счётчик тактов до следующего движения
    char symbol_;      // символ объекта
    int color_;        // цвет символа (ANSI-код), «текстура» объекта
    bool alive_;       // жив ли объект

    bool tick();       // true, если на этом такте объект должен сдвинуться

public:
    Entities(int x, int y, int dx, int dy, int speed, char symbol, int color);
    virtual ~Entities() {}

    virtual void update(Game& game) = 0;
    virtual EntityKind kind() const = 0;

    int x() const { return x_; }
    int y() const { return y_; }
    int dx() const { return dx_; }
    int dy() const { return dy_; }
    int speed() const { return speed_; }
    char symbol() const { return symbol_; }
    int color() const { return color_; }
    bool alive() const { return alive_; }
    void kill() { alive_ = false; }
    void setDirection(int dx, int dy) { dx_ = dx; dy_ = dy; }
};
