#include "enemy.h"


Enemy::Enemy(int health, int damage, QPixmap paint, QString name, QObject *parent)
    : Attacker(health, damage, paint, parent), name_(name) {
};

bool Enemy::IsEnemy() {
    return true;
}

QString Enemy::GetName() {
    return name_;
}

void Enemy::Attack(Attacker &a) {
    if (!a.IsAlive()) return;
    a.SetHealth(a.GetHealth() - damage_);
}
