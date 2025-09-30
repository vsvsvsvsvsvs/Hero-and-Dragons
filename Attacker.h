#ifndef ATTACKER_H
#define ATTACKER_H

#include<QObject>
#include<QString>
#include<QPixmap>

class Attacker : public QObject {
    Q_OBJECT

public:
    virtual void Attack(Attacker &a) = 0;

    bool IsAlive();

    virtual bool IsEnemy() = 0;


    virtual ~Attacker() = default;

    Attacker(int health, int damage, QPixmap paint, QObject *parent = nullptr);

    void SetHealth(int new_health);

    int GetHealth();

    int GetDamage();

    int GiveMaxHealth();

    QPixmap GivePaint();

protected:
    QPixmap paint_;
    int health_;
    int damage_;
    int max_health_;
};

#endif // ATTACKER_H
