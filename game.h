#ifndef GAME_H
#define GAME_H

#include "specificdragons.h"
#include "hero.h"
#include<vector>

class Game:public QObject
{
    Q_OBJECT;
private:
    Hero* hero_;
    std::vector<Enemy*> enemies_;
    int index_ = 0;
public:
    Game(QObject* parent = nullptr);
    Hero* GiveHero();
    Enemy* GiveNowEnemy();
    QPixmap GiveHeroPaint();
    QPixmap GiveEnemyPaint();
    bool CheckAnswer(const QString& a);
    void NextEnemy();
    void InitializeGame(QString hero_name);
    bool IsGameOver();
    bool IsVictory();
signals:
    void GameStarted();
    void EnemyChanged(Enemy* new_enemy);
    void AnswerResult(bool ok);
    void GameOver(bool victory);
    void HealthChanged();
};

#endif // GAME_H
