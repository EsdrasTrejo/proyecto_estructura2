#pragma once
#include "mapa.h"
#include <QMap>

class mapa_discurso : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_discurso(QObject* parent = nullptr);

    QPointF spawn(const QString& nombre, const QPointF& porDefecto) const {
        return m_spawns.value(nombre, porDefecto);
    }

private:
    QMap<QString, QPointF> m_spawns;
};
