#include "specificdragons.h"
#include<QRandomGenerator>

GreenDragon::GreenDragon(int health, int damage, QObject *parent) : Dragon(
    health, damage, "Green Dragon", QPixmap(":/GreenDragon.png"), parent) { GenerateQuestion(); };

GreenDragon::GreenDragon(QObject *parent) : Dragon(QRandomGenerator::global()->bounded(1, 20),
                                                   QRandomGenerator::global()->bounded(1, 5),
                                                   "Green Dragon", QPixmap(":/GreenDragon.png"), parent) {
    GenerateQuestion();
};

QString GreenDragon::GetQuestion() {
    return QString("%1 + %2 = ?").arg(number1_).arg(number2_);
}

bool GreenDragon::CheckAnswer(const QString &a) {
    bool ok = true;
    int user_ans = a.toInt(&ok);
    return (ok && answer_ == user_ans);
}

void GreenDragon::GenerateQuestion() {
    number1_ = QRandomGenerator::global()->bounded(1, 30);
    number2_ = QRandomGenerator::global()->bounded(1, 30);
    answer_ = number1_ + number2_;
}

BlueDragon::BlueDragon(int health, int damage, QObject *parent) : Dragon(
    health, damage, "Blue Dragon", QPixmap(":/BlueDragon.png"), parent) { GenerateQuestion(); };

BlueDragon::BlueDragon(QObject *parent) : Dragon(QRandomGenerator::global()->bounded(1, 20),
                                                 QRandomGenerator::global()->bounded(1, 5),
                                                 "Blue Dragon", QPixmap(":/BlueDragon.png"), parent) {
    GenerateQuestion();
};

QString BlueDragon::GetQuestion() {
    return QString("%1 - %2 = ?").arg(number1_).arg(number2_);
}

bool BlueDragon::CheckAnswer(const QString &a) {
    bool ok = true;
    int user_ans = a.toInt(&ok);
    return (ok && answer_ == user_ans);
}

void BlueDragon::GenerateQuestion() {
    number1_ = QRandomGenerator::global()->bounded(1, 20);
    number2_ = QRandomGenerator::global()->bounded(1, 20);
    answer_ = number1_ - number2_;
}


BlackDragon::BlackDragon(int health, int damage, QObject *parent) : Dragon(
    health, damage, "Black Dragon", QPixmap(":/BlackDragon.png"), parent) { GenerateQuestion(); };

BlackDragon::BlackDragon(QObject *parent) : Dragon(QRandomGenerator::global()->bounded(1, 20),
                                                   QRandomGenerator::global()->bounded(1, 5),
                                                   "Black Dragon", QPixmap(":/BlackDragon.png"), parent) {
    GenerateQuestion();
};

QString BlackDragon::GetQuestion() {
    return QString("%1 * %2 = ?").arg(number1_).arg(number2_);
}

bool BlackDragon::CheckAnswer(const QString &a) {
    bool ok = true;
    int user_ans = a.toInt(&ok);
    return (ok && answer_ == user_ans);
}

void BlackDragon::GenerateQuestion() {
    number1_ = QRandomGenerator::global()->bounded(1, 10);
    number2_ = QRandomGenerator::global()->bounded(1, 10);
    answer_ = number1_ * number2_;
}
