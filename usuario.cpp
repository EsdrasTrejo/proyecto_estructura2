#include "usuario.h"
#include <QDebug>

#include "usuario.h"

Usuario::Usuario(QObject* parent)
    : QObject(parent),
    m_puntaje(0),
    m_logros()     // lista vacía explícitamente
{
}



void Usuario::setNombre(const QString& nombre)
{
    qDebug() << "[Usuario::setNombre] llamada con:" << nombre;

    m_nombre = nombre.trimmed();
    if (m_nombre.isEmpty())
        m_nombre = "Invitado";
    qDebug() << "[Usuario] nombre =" << m_nombre;
}


void Usuario::sumarPuntos(int puntos)
{
    if (puntos <= 0) return;
    m_puntaje += puntos;
    emit puntajeActualizado(m_puntaje);
    qDebug() << "[Usuario] puntaje ahora =" << m_puntaje;
}

void Usuario::agregarLogro(const QString& logro)
{
    QString l = logro.trimmed();
    if (l.isEmpty() || m_logros.contains(l)) return;

    m_logros.append(l);

    // Emite de forma diferida (evita señales durante destrucción)
    QMetaObject::invokeMethod(this, [this]() {
        emit logrosActualizados(m_logros);
    }, Qt::QueuedConnection);

    qDebug() << "[Usuario] Logro agregado con seguridad:" << l;
}
