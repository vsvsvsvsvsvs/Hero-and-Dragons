#ifndef SPECIFICDRAGONS_H
#define SPECIFICDRAGONS_H

#include "dragon.h"


class GreenDragon final : public Dragon {
public:
    GreenDragon(int health, int damage, QObject *parent = nullptr);

    GreenDragon(QObject *parent = nullptr);

protected:
    QString GetQuestion() override;

    bool CheckAnswer(const QString &a) override;

    void GenerateQuestion() override;
};


class BlueDragon final : public Dragon {
public:
    BlueDragon(int health, int damage, QObject *parent = nullptr);

    BlueDragon(QObject *parent = nullptr);

protected:
    QString GetQuestion() override;

    bool CheckAnswer(const QString &a) override;

    void GenerateQuestion() override;
};


class BlackDragon final : public Dragon {
public:
    BlackDragon(int health, int damage, QObject *parent = nullptr);

    BlackDragon(QObject *parent = nullptr);

protected:
    QString GetQuestion() override;

    bool CheckAnswer(const QString &a) override;

    void GenerateQuestion() override;
};

#endif // SPECIFICDRAGONS_H
