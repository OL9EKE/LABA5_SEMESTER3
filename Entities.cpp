#include "Entities.h"

Entities::Entities(int x, int y, int dx, int dy, int speed, char symbol, int color)
    : x_(x), y_(y), dx_(dx), dy_(dy), speed_(speed), counter_(0),
      symbol_(symbol), color_(color), alive_(true) {}

bool Entities::tick() {
    ++counter_;
    if (counter_ >= speed_) {
        counter_ = 0;
        return true;
    }
    return false;
}
