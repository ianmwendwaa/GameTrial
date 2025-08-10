#include "gamescene.h"
#include "collectables.h"
#include <QTimer>
#include <QFont>
#include <QBrush>
#include <QColor>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QRandomGenerator>
#include <QMessageBox>


GameScene::GameScene(QObject * parent):QGraphicsScene(parent){
    setSceneRect(0,0,800,600);
    setBackgroundBrush(QBrush(QColor(50,50,50)));

    //init player position
    player = new Player(375,550,50,50);
    player->setFlag(QGraphicsItem::ItemIsFocusable);
    player->setFocus();
    addItem(player);

    score_label = new QGraphicsTextItem();
    score_label->setDefaultTextColor(Qt::white);
    score_label->setFont(QFont("Arial",16));
    score_label->setPos(10,10);
    addItem(score_label);

    game_timer = new QTimer(this);
    connect(game_timer, &QTimer::timeout, this, &GameScene::gameLoop);

    spawn_timer = new QTimer(this);
    connect(spawn_timer, &QTimer::timeout, this, &GameScene::itemSpawner);

    resetGame();//init game state
}

GameScene::~GameScene()
{
    stopGame();
}

void GameScene::startGame()
{
    if(!isRunning){
        resetGame();
        isRunning = true;
        game_timer->start(16);//60 FPS
        spawn_timer->start(1000);//spawning the collectables after 2s
        player->setFocus();//to ensure the player gat focus
    }
}

void GameScene::stopGame()
{
    isRunning = false;
    game_timer->stop();
    spawn_timer->stop();
}

void GameScene::gameLoop()
{
    if(!isRunning) return;

    checkCollission();

    if(current_score >= target_score){
        stopGame();
        showWinMessage();
        emit gameOver();
    }
}

void GameScene::itemSpawner()
{
    if(!isRunning) return;

    Collectables::Collectable itemtype = (QRandomGenerator::global()->bounded(100)<70)?Collectables::Collectable::COIN : Collectables::Collectable::GEM;
    qreal x = QRandomGenerator::global()->bounded(static_cast<int>(width() - 30));
    qreal y = QRandomGenerator::global()->bounded(static_cast<int>(height() - 100));
    y = qMin(y, height() - 250);//so that they do not spawn too close

    Collectables * item = new Collectables(itemtype,x,y,30);
    addItem(item);
}

void GameScene::checkCollission()
{
    QList<QGraphicsItem*> collidingItems = player->collidingItems();
    for(QGraphicsItem *item: collidingItems){
        Collectables * collectable = dynamic_cast<Collectables*>(item);
        if(collectable){
            current_score += collectable->value();
            score_label->setPlainText(QString("Score: %1").arg(current_score));
            emit scoreChanged(current_score);
            removeItem(collectable);
            delete collectable;
        }
    }
}
void GameScene::keyPressEvent(QKeyEvent * key_event){
    if(!isRunning) return;

    qreal player_speed = 13;

    int eventTrig = key_event->key();
    switch (eventTrig) {
    case Qt::Key_Left:
        // player->setX(player->x() - player_speed);
        if(player->x()<=0 || player->x() > 0 && player->x() != -370)// && player->x() != -370
            player->setX(player->x() - player_speed);
        qDebug()<<player->x();
        // qDebug()<<"Left key pressed";
        break;
    case Qt::Key_Right:
        if(player->x() + player->rect().width() < width())// && player->x()!=370
            player->setX(player->x() + player_speed);
        break;
    case Qt::Key_Up:
        if(player->y()<=0)
            player->setY(player->y() - player_speed);
        qDebug()<<player->y();
        break;
    case Qt::Key_Down:
        if(player->y() + player->rect().height() < height())
            player->setY(player->y() + player_speed);
        break;
    default:
        break;
    }

    QGraphicsScene::keyPressEvent(key_event);
}

void GameScene::showWinMessage(){
    QMessageBox msgBox;
    msgBox.setWindowTitle("Congrats");
    msgBox.setText(QString("Beat the game!"));
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.exec();
}

void GameScene::resetGame(){

}
