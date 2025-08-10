#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFont>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QInputDialog>
#include <QLabel>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent){
    setWindowTitle("Litu wonderer");
    setFixedSize(800,650);
    QWidget * centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout * mainLayout = new QVBoxLayout(centralWidget);

    QHBoxLayout * topLayout = new QHBoxLayout();

    score_label = new QLabel("Score: 0", this);
    QFont font = score_label->font();
    font.setPointSize(16);
    score_label->setFont(font);
    score_label->setAlignment(Qt::AlignRight);

    rem_time = new QTimer();

    connect(rem_time, &QTimer::timeout, this, &MainWindow::updateTimer);

    start_btn = new QPushButton("Start Game");
    start_btn->setStyleSheet("QPushButton {"
                             "background-color: #4CAF50;" // A nice green
                             "color: white;"
                             "border-style: solid;"
                             "border-width: 2px;"
                             "border-radius: 10px;"
                             "border-color: #2E8B57;"
                             "padding: 6px;"
                             "}"
                             "QPushButton:hover {"
                             "background-color: #66BB6A;" // Lighter green on hover
                             "}");

    connect(start_btn, &QPushButton::clicked, this, &MainWindow::startGame);

    highscores_btn = new QPushButton("High Scores");
    highscores_btn->setStyleSheet("QPushButton {"
                                  "background-color: #4CAF50;" // A nice green
                                  "color: white;"
                                  "border-style: solid;"
                                  "border-width: 2px;"
                                  "border-radius: 10px;"
                                  "border-color: #2E8B57;"
                                  "padding: 6px;"
                                  "}"
                                  "QPushButton:hover {"
                                  "background-color: #66BB6A;" // Lighter green on hover
                                  "}");
    connect(highscores_btn, &QPushButton::clicked, this, &MainWindow::showHighScores);

    topLayout->addWidget(score_label);
    topLayout->addWidget(start_btn);
    topLayout->addWidget(highscores_btn);

    mainLayout->addLayout(topLayout);

    //game scene
    gamescene = new GameScene(this);
    view = new QGraphicsView(gamescene, this);
    view->setRenderHint(QPainter::Antialiasing);//gives smooth edges
    view->setFixedSize(800,600);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    mainLayout->addWidget(view);

    //connecting the high score watcher
    highscoremanager = new HighScoreManager(this);

    connect(gamescene, &GameScene::scoreChanged, this, &MainWindow::handleScoreChanged);
    connect(gamescene, &GameScene::gameOver, this, &MainWindow::handleGameOver);

    start_btn->setEnabled(true);
    highscores_btn->setEnabled(true);
}

MainWindow::~MainWindow(){}

void MainWindow::handleScoreChanged(int score)
{
    score_label->setText(QString("Score: %1").arg(score));
}

void MainWindow::handleGameOver(){
    int final_score = gamescene->property("current_scene").toInt();
    QList<HighScoreEntry> currentHighScores = highscoremanager->getHighscores();

    bool isNewHighScore = false;
    //if the list is not full, a new high score has been set, also if the current socre is bigger
    //than the last(lowest) score in the list
    if(currentHighScores.size() < 10){
        isNewHighScore = true;
    }else if(final_score > currentHighScores.last().score){
        isNewHighScore = true;
    }

    if(isNewHighScore){
        bool ok;
        QString name = QInputDialog::getText(this,
                                             tr("New High score!"),
                                             tr("Enter your name: "),
                                             QLineEdit::Normal,
                                             QString(),
                                             &ok);
        if(ok && !name.isEmpty()){
            highscoremanager->addHighScore(name, final_score);
        }
    }
    showHighScores();

    start_btn->setEnabled(true);
}

void MainWindow::startGame(){
    gamescene->startGame();
    start_btn->setEnabled(false);
}

void MainWindow::showHighScores(){

}

void MainWindow::updateTimer(){

}
