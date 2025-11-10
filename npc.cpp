#include "npc.h"
#include <QGraphicsScene>
#include <QFont>
#include <QtMath>

Npc::Npc(QObject* parent)
    : QObject(parent)
{
    // Burbuja de texto
    m_burbuja = new QGraphicsTextItem;
    m_burbuja->setZValue(1000);
    QFont f; f.setPointSize(10); f.setBold(true);
    m_burbuja->setFont(f);
    m_burbuja->setDefaultTextColor(Qt::white);
    m_burbuja->setVisible(false);
    //e
    m_promptE = new QGraphicsTextItem("[E]");
    QFont fe; fe.setPointSize(9); fe.setBold(true);
    m_promptE->setFont(fe);
    m_promptE->setDefaultTextColor(Qt::yellow);
    m_promptE->setZValue(999);
    m_promptE->setVisible(false);

    // Animación idle
    connect(&m_timerIdle, &QTimer::timeout, this, &Npc::tickAnimIdle);
    m_timerIdle.setInterval(120);
}

void Npc::setNombre(const QString& nombre) { m_nombre = nombre; }

void Npc::setDialogo(const QStringList& lineas) {
    m_dialogo = lineas;
    m_idxDialogo = -1;
}

void Npc::appendDialogo(const QString& linea) {
    m_dialogo.append(linea);
}

void Npc::iniciarDialogo() {
    if (m_dialogo.isEmpty()) return;
    if (m_enConversacion) return;

    m_enConversacion = true;
    m_idxDialogo = 0;
    mostrarLineaActual();
    if (scene() && m_burbuja && !m_burbuja->scene()) {
        scene()->addItem(m_burbuja);
    }
    m_burbuja->setVisible(true);
    actualizarBurbuja();

    emit dialogoEmpezado(this);
    onDialogoInicia();
}

void Npc::avanzarDialogo() {
    if (!m_enConversacion) return;
    if (m_idxDialogo + 1 < m_dialogo.size()) {
        ++m_idxDialogo;
        mostrarLineaActual();
        onDialogoLineaCambia(m_idxDialogo);
    } else {
        cerrarDialogo();
    }
}

void Npc::cerrarDialogo() {
    if (!m_enConversacion) return;
    m_enConversacion = false;
    m_idxDialogo = -1;
    if (m_burbuja) m_burbuja->setVisible(false);
    emit dialogoTerminado(this);
    onDialogoTermina();
}

void Npc::mostrarLineaActual() {
    if (!m_burbuja) return;
    if (m_idxDialogo >= 0 && m_idxDialogo < m_dialogo.size()) {
        const QString linea = m_dialogo[m_idxDialogo];
        m_burbuja->setPlainText(linea);
        actualizarBurbuja();
        emit dialogoLineaCambio(this, linea, m_idxDialogo, m_dialogo.size());
    }
}

void Npc::setRadioInteraccion(qreal r) {
    m_radioInteraccion = qMax<qreal>(0.0, r);
}

bool Npc::puedeInteractuarCon(const QRectF& hitboxJugador) const {
    // Centro del jugador vs centro del NPC
    const QPointF cNpc = mapToScene(boundingRect().center());
    const QPointF cJ   = hitboxJugador.center();
    const qreal dist2  = QLineF(cNpc, cJ).length();
    return dist2 <= m_radioInteraccion;
}

void Npc::setOrientacion(Orientacion o) {
    if (m_orientacion == o) return;
    m_orientacion = o;
    aplicarFrameIdle();
}

void Npc::setAnimacionIdle(Orientacion o, const QVector<QPixmap>& frames, int msPorFrame) {
    Anim a; a.frames = frames; a.msPorFrame = msPorFrame; a.frame = 0;
    m_idlePorOrientacion.insert(keyOrient(o), a);
    if (!frames.isEmpty() && o == m_orientacion) {
        setPixmap(frames.first());
        m_timerIdle.setInterval(msPorFrame);
    }
}

void Npc::setAnimIdleActiva(bool on) {
    if (on) {
        if (!m_timerIdle.isActive())
            m_timerIdle.start();
    } else {
        m_timerIdle.stop();
    }
}

void Npc::tickAnimIdle() {
    auto it = m_idlePorOrientacion.find(keyOrient(m_orientacion));
    if (it == m_idlePorOrientacion.end() || it->frames.isEmpty()) return;
    it->frame = (it->frame + 1) % it->frames.size();
    setPixmap(it->frames[it->frame]);
}

void Npc::aplicarFrameIdle() {
    auto it = m_idlePorOrientacion.find(keyOrient(m_orientacion));
    if (it != m_idlePorOrientacion.end() && !it->frames.isEmpty()) {
        setPixmap(it->frames.first());
        m_timerIdle.setInterval(it->msPorFrame);
    }
}
void Npc::mostrarPromptE(bool visible)
{
    if (!m_promptE) return;
    if (visible == m_promptE->isVisible()) return;

    m_promptE->setVisible(visible);
    if (visible) {
        if (scene() && !m_promptE->scene())
            scene()->addItem(m_promptE);
        actualizarBurbuja();
    } else {
        if (m_promptE->scene())
            m_promptE->scene()->removeItem(m_promptE);
    }
}

void Npc::actualizarBurbuja() {
    if (!m_burbuja || !m_burbuja->isVisible()) return;
    const QRectF b = boundingRect();
    const QPointF p = pos();
    const qreal px = p.x() + b.width()/2.0 - m_burbuja->boundingRect().width()/2.0;
    const qreal py = p.y() - m_burbuja->boundingRect().height() - 8.0;
    m_burbuja->setPos(px, py);
    if (m_promptE && m_promptE->isVisible()) {
        const QRectF b = boundingRect();
        const QPointF p = pos();
        const qreal px = p.x() + b.width()/2.0 - m_promptE->boundingRect().width()/2.0;
        const qreal py = p.y() - m_promptE->boundingRect().height() - 30.0; // un poco más arriba
        m_promptE->setPos(px, py);
    }
}

QRectF Npc::hitboxColisionScene() const {
    // Por defecto, el rect completo del sprite
    return mapRectToScene(boundingRect());
}
