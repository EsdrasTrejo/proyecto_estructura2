#include "ruletaitem.h"
#include <QGraphicsPixmapItem>
#include <QRandomGenerator>
#include <QPainter>

RuletaItem::RuletaItem(QGraphicsItem* parent)
    : QGraphicsObject(parent)
{
    m_sprite = new Pix(this);
    m_sprite->setZValue(1);

    connect(&m_timer,      &QTimer::timeout, this, &RuletaItem::tick);
    connect(&m_roundTimer, &QTimer::timeout, this, &RuletaItem::stopAndDecideRandom);
    connect(&m_revealTimer,&QTimer::timeout, this, &RuletaItem::revealTimeout);
}

void RuletaItem::setFrames(const QString& patron, int n, int msPorFrame)
{
    m_frames.clear();
    m_enabled.clear();
    for (int i = 1; i <= n; ++i) {
        QPixmap px(patron.arg(i));
        if (px.isNull()) { QPixmap tmp(400,400); tmp.fill(Qt::darkGray); m_frames.push_back(tmp); }
        else              { m_frames.push_back(px); }
        m_enabled.push_back(true); // todas habilitadas al inicio
    }
    m_timer.setInterval(msPorFrame);
    m_frame = 0;

    if (!m_frames.isEmpty()) {
        setFrame(0);
        const auto& px = m_frames[0];
        m_sprite->setPos(-px.width()/2.0, -px.height()/2.0);
        m_bounds = QRectF(-px.width()/2.0, -px.height()/2.0, px.width(), px.height());
    }
}

void RuletaItem::setFrame(int idx)
{
    if (m_frames.isEmpty()) return;
    m_frame = ((idx % m_frames.size()) + m_frames.size()) % m_frames.size();
    m_sprite->setPixmap(m_frames[m_frame]);
}

QString RuletaItem::categoriaDe(int idx) const
{
    // Mapea índice original → categoría
    switch (idx) {
    case 0: return "Ciencia";
    case 1: return "Arte";
    case 2: return "Politica";
    case 3: return "Historia";
    default: return "Desconocido";
    }
}

void RuletaItem::start()
{
    // Si no hay opciones habilitadas, no hacemos nada
    if (m_frames.isEmpty() || !m_enabled.contains(true)) return;
    if (m_running) return;
    m_running = true;
    m_timer.start();
}

void RuletaItem::stopAndDecide()
{
    if (!m_running) return;
    m_running = false;
    m_timer.stop();

    // Pausa de revelación ya gestionada por stopAndDecideRandom()
    // Esta versión “manual” emite de inmediato:
    const QString cat = categoriaDe(m_frame);
    emit winnerDecided(m_frame, cat);
}

void RuletaItem::toggle()
{
    if (m_running) stopAndDecide();
    else start();
}

void RuletaItem::tick()
{
    if (!m_running || m_frames.isEmpty()) return;

    // Avanzar solo por opciones habilitadas para que el “barrido” no se estacione en deshabilitadas
    int next = m_frame;
    for (int guard=0; guard< m_frames.size(); ++guard) {
        next = (next + 1) % m_frames.size();
        if (m_enabled[next]) { setFrame(next); break; }
    }
}

void RuletaItem::playAutoRound(int msMin, int msMax, int revealMs)
{
    if (m_frames.isEmpty() || !m_enabled.contains(true)) return;

    m_revealMs = revealMs;
    if (!m_running) start();

    const int dur = QRandomGenerator::global()->bounded(msMin, msMax + 1);
    m_roundTimer.setSingleShot(true);
    m_roundTimer.start(dur);
}

void RuletaItem::stopAndDecideRandom()
{
    if (!m_running) return;

    // Elegir ALEATORIO solo entre los índices habilitados
    QVector<int> activos;
    activos.reserve(m_enabled.size());
    for (int i = 0; i < m_enabled.size(); ++i)
        if (m_enabled[i]) activos.push_back(i);

    if (activos.isEmpty()) { // nada habilitado
        m_running = false;
        m_timer.stop();
        return;
    }

    const int ganador = activos[QRandomGenerator::global()->bounded(activos.size())];
    setFrame(ganador);

    // Parar animación y arrancar PAUSA de revelación
    m_running = false;
    m_timer.stop();

    m_revealTimer.setSingleShot(true);
    m_revealTimer.start(m_revealMs);
}

void RuletaItem::revealTimeout()
{
    // Emitir ganador y DESHABILITAR esa opción para que no vuelva a salir
    m_enabled[m_frame] = false;

    const QString cat = categoriaDe(m_frame);
    emit winnerDecided(m_frame, cat);

    // Opcional: ocultar la ruleta tras revelar
    // setVisible(false);
}

void RuletaItem::disableOption(int idx0based)
{
    if (idx0based >= 0 && idx0based < m_enabled.size())
        m_enabled[idx0based] = false;
}

