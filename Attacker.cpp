#include "Attacker.h"


Attacker::Attacker(int health, int damage, QPixmap paint, QObject *parent) : QObject(parent), health_(health),
                                                                             damage_(damage), paint_(paint),
                                                                             max_health_(health_) {
};

bool Attacker::IsAlive() {
    return health_ > 0;
}

void Attacker::SetHealth(int new_health) {
    health_ = new_health;
}

int Attacker::GetHealth() {
    return health_;
}

int Attacker::GetDamage() {
    return damage_;
}

QPixmap Attacker::GivePaint() {
    return paint_;
}

int Attacker::GiveMaxHealth() {
    return max_health_;
}
