#include "collectables.h"

#include <QBrush>
#include <QColor>

Collectables::Collectables(Collectables::Collectable type, qreal x, qreal y, qreal size, QGraphicsItem *parent)
    : QGraphicsEllipseItem(x, y, size, size, parent), m_type(type){
    if (m_type == COIN) {
        setBrush(QBrush(QColor(255, 215, 0))); // Gold color
        m_value = 10;
    } else { // Gem
        setBrush(QBrush(QColor(0, 191, 255))); // Blue color
        m_value = 50;
    }
}

Collectables::Collectable Collectables::collectable() const
{
    return m_type;
}

int Collectables::value() const
{
    return m_value;
}
