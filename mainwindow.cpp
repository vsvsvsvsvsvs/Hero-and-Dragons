#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QMessageBox>
#include<QProgressBar>
#include<QPropertyAnimation>
#include<QInputDialog>
#include "game.h"


class MainWindow final : public QMainWindow {

public:
    MainWindow(QWidget *parent = nullptr) {
        SetupUi();
        ConnectSignals();
        NewGame();
    }

protected:
    void SetupUi() {
        QWidget *central_widget = new QWidget(this);
        QVBoxLayout *mainLayout = new QVBoxLayout(central_widget);

        hero_label_ = new QLabel("Hero: ");
        experience_ = new QLabel("Experience: ");
        mainLayout->addWidget(hero_label_);
        mainLayout->addWidget(experience_);
        hero_paint_ = new QLabel("no paint yet");
        enemy_paint_ = new QLabel("no paint yet");

        QHBoxLayout *progressLayout = new QHBoxLayout();
        hero_health_ = new QProgressBar();
        hero_health_->setStyleSheet(
            "QProgressBar {"
            "   text-align: center;"
            "   border: 2px solid #388E3C;"
            "   border-radius: 8px;"
            "   background-color: #E8F5E9;"
            "}"
            "QProgressBar::chunk {"
            "   background-color: qlineargradient(x1:0, y1:0, x2:1, y2:0,"
            "   stop:0 #4CAF50, stop:1 #81C784);"
            "   border-radius: 6px;"
            "}"
        );

        hero_health_->setMinimum(0);
        hero_health_->setMaximum(100);
        hero_health_->setValue(100);

        enemy_health_ = new QProgressBar();
        enemy_health_->setStyleSheet(
            "QProgressBar {"
            "   text-align: center;"
            "   border: 2px solid #C0C0C0;"
            "   border-radius: 5px;"
            "   background-color: #F0F0F0;"
            "   color: #333333;"
            "}"
            "QProgressBar::chunk {"
            "   background-color: #FF4444;"
            "   border-radius: 3px;"
            "}"
        );
        enemy_health_->setMinimum(0);
        enemy_health_->setMaximum(100);
        enemy_health_->setValue(100);

        progressLayout->addWidget(hero_health_);
        progressLayout->addWidget(enemy_health_);

        progressLayout->setSpacing(200);

        mainLayout->addLayout(progressLayout);


        QHBoxLayout *helpLayout = new QHBoxLayout();
        helpLayout->addWidget(hero_paint_);
        helpLayout->addWidget(enemy_paint_);
        helpLayout->setSpacing(100);

        mainLayout->addLayout(helpLayout);


        enemy_label_ = new QLabel("Enemy: ");
        mainLayout->addWidget(enemy_label_);

        question_label_ = new QLabel("Question: ");
        mainLayout->addWidget(question_label_);

        QHBoxLayout *answerLayout = new QHBoxLayout();
        answerLayout->addWidget(new QLabel("Answer:"));
        answer_input_ = new QLineEdit();
        answer_input_->setPlaceholderText("Write your answer...");
        answerLayout->addWidget(answer_input_);
        mainLayout->addLayout(answerLayout);

        QHBoxLayout *buttonLayout = new QHBoxLayout();
        submit_button_ = new QPushButton("Answer");
        restart_ = new QPushButton("New game");
        buttonLayout->addWidget(submit_button_);
        buttonLayout->addWidget(restart_);
        mainLayout->addLayout(buttonLayout);


        setCentralWidget(central_widget);
        setWindowTitle("Game");
        resize(900, 400);
    }


    void ConnectSignals() {
        connect(submit_button_, &QPushButton::clicked, this, &MainWindow::AnswerResult);
        connect(restart_, &QPushButton::clicked, this, &MainWindow::NewGame);
        connect(answer_input_, &QLineEdit::returnPressed, this, &MainWindow::AnswerResult);

        connect(&game_, &Game::EnemyChanged, this, &MainWindow::EnemyChanged);
        connect(&game_, &Game::GameOver, this, &MainWindow::GameOver);
        connect(&game_, &Game::GameStarted, this, &MainWindow::NewGame);
        connect(&game_, &Game::HealthChanged, this, &MainWindow::UpdateUi);
    }

    void NewGame() {
        bool ok;

        QString text = QInputDialog::getText(
            nullptr,
            "Write hero name",
            "Name :",
            QLineEdit::Normal,
            "Your name",
            &ok
        );

        game_.InitializeGame(text);
        UpdateUi();
        answer_input_->clear();
    }


    void UpdateUi() {
        Hero *hero = game_.GiveHero();
        Enemy *enemy = game_.GiveNowEnemy();
        hero_paint_->setPixmap(game_.GiveHeroPaint().scaled(hero_paint_->width(), hero_paint_->height(),
                                                            Qt::KeepAspectRatio, Qt::SmoothTransformation));
        enemy_paint_->setPixmap(game_.GiveEnemyPaint().scaled(hero_paint_->width(), hero_paint_->height(),
                                                              Qt::KeepAspectRatio, Qt::SmoothTransformation));
        hero_paint_->setScaledContents(true);
        enemy_paint_->setScaledContents(true);

        hero_health_->setMaximum(hero->GiveMaxHealth());
        hero_health_->setMinimum(0);
        hero_health_->setValue(std::max(0, hero->GetHealth()));


        hero_label_->setText(QString("Герой: %1 (%2 hp, %3 урона)")
            .arg(hero->GetName()).
            arg(hero->GetHealth()).arg(hero->GetDamage()));

        if (enemy) {
            enemy_health_->setMaximum(enemy->GiveMaxHealth());
            enemy_health_->setMinimum(0);
            enemy_health_->setValue(std::max(0, enemy->GetHealth()));

            enemy_label_->setText(
                QString("Враг: %3: (%1 hp, %2 урона)").arg(enemy->GetHealth()).arg(enemy->GetDamage()).arg(
                    enemy->GetName()));
            question_label_->setText(enemy->GetQuestion());
        } else {
            enemy_label_->setText("Все враги побеждены!");
            question_label_->setText("");
            GameOver(hero->IsAlive());
        }
        experience_->setText(QString("Правильных ответов: %1").arg(hero->GetExperience()));
        submit_button_->setEnabled(enemy != nullptr && hero->IsAlive());
    }

    void GameOver(bool victory) {
        if (victory) {
            QMessageBox::information(this, "Победа!", "Вы победили всех врагов!");
        } else {
            QMessageBox::critical(this, "Поражение", "Герой погиб в бою.");
        }
        NewGame();
        submit_button_->setEnabled(false);
    }

    void EnemyChanged(Enemy *new_enemy) {
        UpdateUi();
    }

    void AnswerResult() {
        QString a = answer_input_->text();
        bool help;
        a.toInt(&help);
        if (!help) {
            QMessageBox::critical(this, "Ошибка", "Неправильный ввод");
            return;
        }
        game_.CheckAnswer(a);
        UpdateUi();
    }
private:
        Game game_;
        QLabel *hero_label_;
        QLabel *hero_paint_;
        QLabel *enemy_label_;
        QLabel *enemy_paint_;
        QLabel *question_label_;
        QLineEdit *answer_input_;
        QPushButton *submit_button_;
        QPushButton *restart_;
        QLabel *experience_;
        QProgressBar *hero_health_;
        QProgressBar *enemy_health_;

};
