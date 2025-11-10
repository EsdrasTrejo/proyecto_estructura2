#include "npcmovil.h"
#include "mapa.h"
#include <QtMath>

NpcMovil::NpcMovil(Mapa* mapa, QObject* parent)
    : Npc(parent), m_mapa(mapa)
{
    connect(&m_timer,    &QTimer::timeout, this, &NpcMovil::step);
    m_timer.setInterval(16); // ~60 FPS

    connect(&m_seqTimer, &QTimer::timeout, this, &NpcMovil::continuarSecuencia);
}

void NpcMovil::setDestino(const QPointF& p) { m_destino = p; }
void NpcMovil::setVelocidad(qreal pxPorTick) { m_step = qMax<qreal>(0.5, pxPorTick); }
void NpcMovil::setMoverTrasDialogo(bool v) { m_moverTrasDialogo = v; }

void NpcMovil::setSecuencia(const QVector<Paso>& pasos) { m_seq = pasos; }
void NpcMovil::iniciarSecuencia() {
    if (m_seq.isEmpty()) return;
    m_enSecuencia = true;
    m_idx = -1;
    continuarSecuencia(); // arranca en el primero
}

void NpcMovil::onDialogoTermina()
{
    // comportamiento original (por si usas diálogo manual fuera de la secuencia)
    if (!m_enSecuencia && m_moverTrasDialogo && !llego()) {
        m_timer.start();
    }
}

bool NpcMovil::llego() const {
    return QLineF(pos(), m_destino).length() <= m_step;
}

bool NpcMovil::intentaMover(const QPointF& delta)
{
    if (!m_mapa || delta.isNull()) return false;
    QRectF next = mapRectToScene(boundingRect());
    next.translate(delta);
    if (m_mapa->puedeCaminar(next)) {
        setPos(pos() + delta);
        if (qAbs(delta.x()) > qAbs(delta.y()))
            setOrientacion(delta.x() > 0 ? Orientacion::Derecha : Orientacion::Izquierda);
        else if (!qFuzzyIsNull(delta.y()))
            setOrientacion(delta.y() > 0 ? Orientacion::Abajo : Orientacion::Arriba);
        return true;
    }
    return false;
}

void NpcMovil::step()
{
    // usado durante pasos de tipo MoverA y también fuera de secuencia
    if (llego()) {
        setPos(m_destino);
        m_timer.stop();
        if (m_enSecuencia) continuarSecuencia(); // cuando llega, pasa al siguiente paso
        return;
    }

    QPointF v = m_destino - pos();
    QPointF dx(0,0), dy(0,0);
    if (!qFuzzyIsNull(v.x())) {
        dx.setX((v.x() > 0) ? m_step : -m_step);
        if (qAbs(v.x()) < qAbs(dx.x())) dx.setX(v.x());
    }
    if (!qFuzzyIsNull(v.y())) {
        dy.setY((v.y() > 0) ? m_step : -m_step);
        if (qAbs(v.y()) < qAbs(dy.y())) dy.setY(v.y());
    }

    bool moved = false;
    if (!dx.isNull()) moved = intentaMover(dx);
    if (!moved && !dy.isNull()) moved = intentaMover(dy);
    if (!moved && !dy.isNull()) moved = intentaMover(dy);
    if (!moved && !dx.isNull()) moved = intentaMover(dx);

    if (!moved) {
        m_timer.stop();
        if (m_enSecuencia) continuarSecuencia(); // evita quedarse trabado
    }
}

void NpcMovil::continuarSecuencia()
{
    m_seqTimer.stop();
    m_idx++;
    if (m_idx >= m_seq.size()) {
        m_enSecuencia = false;
        return; // fin del guion
    }

    const Paso& p = m_seq[m_idx];
    switch (p.tipo) {
    case Paso::Hablar: {
        // Mostrar UNA línea y cerrar sola luego de p.ms
        setDialogo({ p.texto });
        iniciarDialogo();
        // programamos autocierre y avance
        m_seqTimer.setSingleShot(true);
        m_seqTimer.start(qMax(500, p.ms)); // mínimo 0.5s para leer
        // cuando se cumpla el timer, cerramos la burbuja y avanzamos
        connect(&m_seqTimer, &QTimer::timeout, this, &NpcMovil::cerrarBurbujaYSeguir, Qt::UniqueConnection);
        break;
    }
    case Paso::MoverA: {
        setDestino(p.destino);
        m_timer.start(); // empieza a moverse; al llegar, llama continuarSecuencia()
        break;
    }
    case Paso::Esperar: {
        m_seqTimer.setSingleShot(true);
        m_seqTimer.start(qMax(10, p.ms));
        // al timeout, continuarSecuencia() avanza
        break;
    }
    }
}

void NpcMovil::cerrarBurbujaYSeguir()
{
    cerrarDialogo();   // ocultar burbuja
    continuarSecuencia();
}
