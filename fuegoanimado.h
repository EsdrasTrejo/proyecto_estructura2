#pragma once
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QVector>
#include <QPixmap>

class FuegoAnimado : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit FuegoAnimado(const QString& rutaBase, int numFrames = 7, QGraphicsItem* parent = nullptr);

    void iniciar();
    void detener();

private:
    QVector<QPixmap> m_frames;
    int m_frameActual = 0;
    QTimer m_timer;
};
