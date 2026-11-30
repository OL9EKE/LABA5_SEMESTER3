#pragma once
#include "Entities.h"

class Player : public Entities {
    int moveCooldown_;   // пауза между шагами (чтобы корабль не «летал» слишком быстро)
    int shotCooldown_;   // перезарядка выстрела
public:
    Player(int x, int y);
    void update(Game& game) override;
    EntityKind kind() const override { return EntityKind::Player; }
};
