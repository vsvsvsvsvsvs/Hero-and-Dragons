#ifndef ENEMY_H
#define ENEMY_H

#include "Attacker.h"
#include <QString>
#include<QPixmap>

class Enemy : public Attacker {
public:
    Enemy(int health, int damage, QString name, QObject *parent = nullptr);

    Enemy(int health, int damage, QPixmap paint, QString name, QObject *parent = nullptr);

    bool IsEnemy() final override;

    virtual QString GetQuestion() = 0;

    virtual bool CheckAnswer(const QString &answer) = 0;

    virtual void GenerateQuestion() = 0;

    QString GetName();

    void Attack(Attacker &a) override;

protected:
    QString name_;
    int answer_ = 0;
};

#endif // ENEMY_H
