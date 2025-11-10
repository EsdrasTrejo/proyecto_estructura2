#include "mapagrafo.h"
#include <QDebug>

MapaGrafo::MapaGrafo(QObject* parent)
    : QObject(parent)
{
}

void MapaGrafo::agregarNodo(const QString& id,
                            const QString& nombre,
                            const QString& rutaImagen)
{
    NodoMapa n;
    n.id      = id;
    n.nombre  = nombre;
    n.imagen  = rutaImagen;
    m_nodos.insert(id, n);
}

void MapaGrafo::conectar(const QString& id1, const QString& id2)
{
    if (!m_nodos.contains(id1) || !m_nodos.contains(id2)) {
        qWarning() << "[MapaGrafo] conectar: alguno no existe:" << id1 << id2;
        return;
    }

    if (!m_nodos[id1].vecinos.contains(id2))
        m_nodos[id1].vecinos.append(id2);
    if (!m_nodos[id2].vecinos.contains(id1))
        m_nodos[id2].vecinos.append(id1);
}

bool MapaGrafo::tieneNodo(const QString& id) const
{
    return m_nodos.contains(id);
}

NodoMapa MapaGrafo::nodo(const QString& id) const
{
    return m_nodos.value(id);
}
