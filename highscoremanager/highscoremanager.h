#ifndef HIGHSCOREMANAGER_H
#define HIGHSCOREMANAGER_H

#include <QObject>
#include <QList>
#include <QString>

struct HighScoreEntry{
    QString name;
    int score;
};

class HighScoreManager : public QObject
{
    Q_OBJECT
private:
    void loadHighScore();
    void saveHighScore();
    QList<HighScoreEntry> highscores;
    HighScoreEntry entry;
    QString filename = "scores.txt"; //containing the high scores
public:
    void addHighScore(const QString&name, int&score);
    explicit HighScoreManager(QObject * parent = nullptr);
    QList<HighScoreEntry> getHighscores();
};

#endif // HIGHSCOREMANAGER_H
