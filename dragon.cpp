#include "dragon.h"


Dragon::Dragon(int health, int damage, QString name, QPixmap paint,
               QObject *parent) : Enemy(health, damage, paint, name, parent) {
};
