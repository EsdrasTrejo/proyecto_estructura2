#ifndef MAPA_ENTRADA_H
#define MAPA_ENTRADA_H

#include "mapa.h"

class mapa_entrada: public Mapa
{
    Q_OBJECT
public:
    explicit mapa_entrada(QObject *parent = nullptr);
};

#endif // MAPA_ENTRADA_H
