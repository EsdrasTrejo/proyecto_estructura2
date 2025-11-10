#ifndef MAPA_ELECCION_H
#define MAPA_ELECCION_H

#include "Mapa.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QTimer>

class mapa_eleccion : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_eleccion(QObject *parent = nullptr);
};

#endif // MAPA_ELECCION_H
