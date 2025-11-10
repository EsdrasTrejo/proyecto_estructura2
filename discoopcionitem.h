#pragma once
#include <QGraphicsPixmapItem>
#include <QObject>

class DiscoOpcionItem : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    DiscoOpcionItem(int indiceOpcion, const QPixmap& img, QGraphicsItem* parent = nullptr);

signals:
    void discoClickeado(int indice);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;

private:
    int m_indice;
};
