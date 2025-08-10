#include "highscoremanager.h"
#include <QFile>
#include <QCoreApplication>
#include <QTextStream>
#include <algorithm>

HighScoreManager::HighScoreManager(QObject * parent):QObject(parent) {
    loadHighScore();
}

QList<HighScoreEntry> HighScoreManager::getHighscores()
{
    std::sort(highscores.begin(), highscores.end(), [](const HighScoreEntry&a, const HighScoreEntry&b){
        return a.score > b.score;//sorting in descending order
    });
    if(highscores.size()>10){
        highscores = highscores.mid(0,10);
    }
    return highscores;
}

void HighScoreManager::addHighScore(const QString &name, int &score)
{
    //here i will need to add the player's score to the struct and append it to the list of scores
    HighScoreEntry highscoreEntry;
    highscoreEntry.name = name;
    highscoreEntry.score = score;
    highscores.append(highscoreEntry);
    saveHighScore();
}

void HighScoreManager::loadHighScore()
{
    HighScoreEntry entry;
    QFile file(QCoreApplication::applicationDirPath() + "/" + filename);
    if(!file.open(QIODevice::Text|QIODevice::ReadOnly)){
        return;
    }
    QTextStream in(&file);
    highscores.clear();
    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList line_parts = line.split(',');
        if(line_parts.size()==2){
            bool ok;
            int score = line_parts.at(1).toInt(&ok);
            entry.name = line_parts.at(1);
            entry.score = score;
            if (ok) {
                entry.name = line_parts.at(0);
                entry.score = score;
                highscores.append(entry);
            }
        }
    }
    file.close();
}

void HighScoreManager::saveHighScore()
{
    QFile file(QCoreApplication::applicationDirPath()+ "/"+filename);
    if(!file.open(QIODevice::Truncate|QIODevice::WriteOnly|QIODevice::Text)){
        return;
    }

    QTextStream out(&file);
    getHighscores();
    HighScoreEntry highEntry;
    for(const auto &entry:std::as_const(highscores)){
        out<<highEntry.name<<","<<highEntry.score<<"\n";
    };
    file.close();
}
