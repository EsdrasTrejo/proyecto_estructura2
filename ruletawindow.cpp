#include "ruletawindow.h"
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QPainter>

RuletaWindow::RuletaWindow(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Ruleta");
    setFixedSize(1024, 1024);
    setModal(true);

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(0,0,0,0);

    m_view  = new QGraphicsView(this);
    m_scene = new QGraphicsScene(this);
    m_view->setScene(m_scene);
    m_view->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    m_view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_view->setFrameShape(QFrame::NoFrame);
    lay->addWidget(m_view);

    m_scene->setSceneRect(-512, -512, 1024, 1024);
    m_item = m_scene->addPixmap(QPixmap(1,1));

    // Carga 4 frames: ruleta_1.png .. ruleta_4.png (ajusta ruta o usa :/ruleta_%1.png)
    cargarFrames("C:/Users/Usuario/Desktop/posibles escenarios/RULETAA_%1.png", 4, 120);

    if (!m_frames.isEmpty()) {
        const QPixmap& px = m_frames.first();
        m_item->setPixmap(px);
        m_item->setPos(-px.width()/2, -px.height()/2);
    }
    m_view->centerOn(0,0);

    connect(&m_timer, &QTimer::timeout, this, &RuletaWindow::tick);

    setFocusPolicy(Qt::StrongFocus);
    m_view->setFocusPolicy(Qt::NoFocus);
    this->setFocus();
}

void RuletaWindow::cargarFrames(const QString& patron, int n, int msPorFrame)
{
    m_frames.clear();
    for (int i = 1; i <= n; ++i) {
        QPixmap px(patron.arg(i));
        if (px.isNull()) {
            QPixmap tmp(400, 400); tmp.fill(Qt::darkGray);
            m_frames.append(tmp);
        } else {
            m_frames.append(px);
        }
    }
    m_timer.setInterval(msPorFrame);
    m_frame = 0;
}

void RuletaWindow::keyPressEvent(QKeyEvent* e)
{
    if (e->isAutoRepeat()) { QDialog::keyPressEvent(e); return; }

    if (e->key() == Qt::Key_E) {
        // Toggle: si no gira, empieza; si gira, se detiene y decide ganador
        if (!m_animando) {
            m_animando = true;
            m_timer.start();
        } else {
            m_animando = false;
            m_timer.stop();
            decidirGanadorYCerrar();
        }
        return;
    }
    if (e->key() == Qt::Key_Escape) {
        close();
        return;
    }
    QDialog::keyPressEvent(e);
}

void RuletaWindow::tick()
{
    if (!m_animando || m_frames.isEmpty() || !m_item) return;
    m_frame = (m_frame + 1) % m_frames.size();
    const QPixmap& px = m_frames[m_frame];
    QPointF oldCenter = m_item->pos() + QPointF(m_item->pixmap().width()/2.0, m_item->pixmap().height()/2.0);
    m_item->setPixmap(px);
    m_item->setPos(oldCenter - QPointF(px.width()/2.0, px.height()/2.0));
}

void RuletaWindow::decidirGanadorYCerrar()
{
    // m_frame: 0..3 → humano 1..4
    const int f = m_frame; // 0..3
    QString categoria;
    switch (f) {
    case 0: categoria = "Ciencia";  break; // ruleta_1
    case 1: categoria = "Arte";     break; // ruleta_2
    case 2: categoria = "Politica"; break; // ruleta_3
    case 3: categoria = "Historia"; break; // ruleta_4
    default: categoria = "Desconocido"; break;
    }
    emit winnerDecided(f, categoria);
    close();
}
