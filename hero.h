#ifndef HERO_H
#define HERO_H

#include "Attacker.h"
#include <QString>

class Hero final : public Attacker {
public:
    bool IsEnemy() final override;

    Hero(int health, int damage, QString name, QObject *parent = nullptr);

    QString GetName();

    int GetExperience();

    void Attack(Attacker &a) override;

    void Killed();

private:
    QString name_;
    int experience_ = 0;
};

#endif // HERO_H
