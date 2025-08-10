#ifndef PLAYER_H
#define PLAYER_H

#include <QGraphicsRectItem>
#include <QGraphicsItem>
#include <QBrush>
#include <QColor>

class Player : public QGraphicsRectItem
{
public:
    Player(qreal x, qreal y, qreal width, qreal height, QGraphicsItem *parent = nullptr)
        : QGraphicsRectItem(x, y, width, height, parent)
    {
        setBrush(QBrush(QColor(0,191,255)));
    }
};

#endif // PLAYER_H
