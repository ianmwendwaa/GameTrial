#ifndef COLLECTABLES_H
#define COLLECTABLES_H

#include <QGraphicsEllipseItem>
#include <QGraphicsItem>


class Collectables : public QGraphicsEllipseItem
{
public:
    enum Collectable{
        GEM, COIN
    };
    Collectables(Collectable itemtype, qreal x, qreal y, qreal size,QGraphicsItem * parent = nullptr);
    int value()const;
    Collectable collectable()const;
private:
    int m_value;//to store the value of the item
    Collectable m_type;
};

#endif // COLLECTABLES_H
