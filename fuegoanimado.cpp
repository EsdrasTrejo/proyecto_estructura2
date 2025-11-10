#include "fuegoanimado.h"
#include <QDebug>

FuegoAnimado::FuegoAnimado(const QString& rutaBase, int numFrames, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
{
    // Cargar los frames (por ejemplo: fuego_1.png, fuego_2.png, ..., fuego_7.png)
    for (int i = 1; i <= numFrames; ++i) {
        QString ruta = QString("%1%2.png").arg(rutaBase).arg(i);
        QPixmap px(ruta);
        if (!px.isNull())
            m_frames.append(px);
        else
            qWarning() << "[FuegoAnimado] No se pudo cargar" << ruta;
    }

    if (!m_frames.isEmpty()) {
        setPixmap(m_frames[0]);
    }

    // Configurar animación
    m_timer.setInterval(120); // velocidad del cambio de frame (~8 fps)
    connect(&m_timer, &QTimer::timeout, [this]() {
        if (m_frames.isEmpty()) return;
        m_frameActual = (m_frameActual + 1) % m_frames.size();
        setPixmap(m_frames[m_frameActual]);
    });
}

void FuegoAnimado::iniciar()
{
    if (!m_timer.isActive())
        m_timer.start();
}

void FuegoAnimado::detener()
{
    m_timer.stop();
}
