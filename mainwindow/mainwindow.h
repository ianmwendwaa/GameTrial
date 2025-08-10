#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "gamescene.h"
#include "highscoremanager.h"

#include <QMainWindow>
#include <QWidget>
#include <QLabel>
#include <QPainter>
#include <QTimer>
#include <QKeyEvent>
#include <QGraphicsView>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleScoreChanged(int score);
    void handleGameOver();
    void updateTimer();
    void showHighScores();
    void startGame();

private:
    QGraphicsView * view;
    GameScene * gamescene;
    QLabel * score_label;
    HighScoreManager * highscoremanager;

    QPushButton * start_btn;
    QPushButton * highscores_btn;

    QTimer * rem_time;

};
#endif // MAINWINDOW_H
