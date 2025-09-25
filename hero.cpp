#include "hero.h"

Hero::Hero(int health,int damage,QString name,QObject* parent):
    Attacker(health,damage,QPixmap("/Users/mityaz/Hero_and_dragons/Hero.png"),parent),name_(name){};

bool Hero::IsEnemy(){
    return false;
}

QString Hero::GetName(){
    return name_;
}

void Hero::Attack(Attacker& a){
    if(!a.IsAlive())return;
    a.SetHealth(a.GetHealth() - damage_);
    experience_ += 10;
}

int Hero::GetExperience(){
    return experience_;
}

void Hero::Killed(){
    paint_ = QPixmap("/Users/mityaz/Hero_and_dragons/KilledHero.png");
}
