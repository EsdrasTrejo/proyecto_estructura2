#include "discoopcionitem.h"
#include <QCursor>
#include <QGraphicsSceneMouseEvent>


DiscoOpcionItem::DiscoOpcionItem(int indiceOpcion, const QPixmap& img, QGraphicsItem* parent)
    : QGraphicsPixmapItem(img, parent), m_indice(indiceOpcion)
{
    setAcceptedMouseButtons(Qt::LeftButton);
    setCursor(Qt::PointingHandCursor);
    setZValue(120);
}

void DiscoOpcionItem::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    emit discoClickeado(m_indice);
    QGraphicsPixmapItem::mousePressEvent(event);
}
