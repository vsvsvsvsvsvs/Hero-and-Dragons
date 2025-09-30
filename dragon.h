#ifndef DRAGON_H
#define DRAGON_H

#include "enemy.h"

class Dragon : public Enemy {
public:
    Dragon(int health, int damage, QString name, QPixmap paint, QObject *parent = nullptr);

protected:
    int number1_;
    int number2_;
};

#endif // DRAGON_H
