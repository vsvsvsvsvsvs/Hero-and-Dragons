#include "game.h"
#include<QRandomGenerator>
#include<random>
#include<QThread>

Game::Game(QObject *parent) : QObject(parent), index_(0) {
};

Hero *Game::GiveHero() {
    return hero_;
}

Enemy *Game::GiveNowEnemy() {
    if (index_ >= enemies_.size())return nullptr;
    return enemies_[index_];
}


QPixmap Game::GiveHeroPaint() {
    return hero_->GivePaint();
}

QPixmap Game::GiveEnemyPaint() {
    return GiveNowEnemy()->GivePaint();
}

bool Game::IsVictory() {
    return (index_ >= enemies_.size() && hero_->IsAlive());
}

bool Game::IsGameOver() {
    return !(hero_->IsAlive()) || IsVictory();
}

bool Game::CheckAnswer(const QString &a) {
    Enemy *now = GiveNowEnemy();
    if (now == nullptr || !hero_->IsAlive()
        || !now->IsAlive()) {
        return false;
    }
    bool is_right = now->CheckAnswer(a);

    if (is_right) {
        hero_->Attack(*now);
        if (!now->IsAlive()) {
            emit HealthChanged();
            NextEnemy();
        }
    } else {
        now->Attack(*hero_);
        if (!hero_->IsAlive()) {
            emit HealthChanged();
        }
    }
    now->GenerateQuestion();
    emit HealthChanged();
    if (IsGameOver()) {
        emit GameOver(IsVictory());
    }
    return is_right;
}

void Game::NextEnemy() {
    index_++;
    if (index_ >= enemies_.size()) {
        emit GameOver(IsVictory());
    } else {
        emit EnemyChanged(GiveNowEnemy());
    }
}

void Game::InitializeGame(QString hero_name) {
    hero_ = new Hero(QRandomGenerator::global()->bounded(5, 20), QRandomGenerator::global()->bounded(1, 10), hero_name);
    enemies_.clear();
    enemies_.push_back(new GreenDragon());
    enemies_.push_back(new GreenDragon());
    enemies_.push_back(new BlueDragon());
    enemies_.push_back(new BlueDragon());
    enemies_.push_back(new BlackDragon());
    enemies_.push_back(new BlackDragon());
    std::mt19937 rnd(std::chrono::steady_clock::now().time_since_epoch().count());
    std::shuffle(enemies_.begin(), enemies_.end(), rnd);
    emit EnemyChanged(GiveNowEnemy());
}
