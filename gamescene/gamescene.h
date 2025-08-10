#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include "player.h"

class GameScene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit GameScene(QObject *parent = nullptr);
    ~GameScene();
    void startGame();
    void stopGame();
    void resetGame();
signals:
    void scoreChanged(int score);
    void gameOver();
protected:
    void keyPressEvent(QKeyEvent * key_event)override;
private slots:
    void gameLoop();
    void itemSpawner();
private:
    Player * player;
    QGraphicsTextItem * score_label;
    QTimer * game_timer;
    QTimer * spawn_timer;
    int current_score;
    int target_score = 1000;
    bool isRunning;
    void checkCollission();
    void showWinMessage();
};

#endif // GAMESCENE_H
