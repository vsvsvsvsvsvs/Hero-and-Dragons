#include "hero.h"

Hero::Hero(int health, int damage, QString name, QObject *parent) : Attacker(health, damage, QPixmap(":/Hero.png"),
                                                                             parent), name_(name) {
};

bool Hero::IsEnemy() {
    return false;
}

QString Hero::GetName() {
    return name_;
}

void Hero::Attack(Attacker &a) {
    if (!a.IsAlive())return;
    a.SetHealth(a.GetHealth() - damage_);
    experience_ += 1;
}

int Hero::GetExperience() {
    return experience_;
}
