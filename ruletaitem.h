#pragma once
#include <QGraphicsObject>
#include <QTimer>
#include <QPixmap>
#include <QVector>

class RuletaItem : public QGraphicsObject {
    Q_OBJECT
public:
    explicit RuletaItem(QGraphicsItem* parent=nullptr);

    QRectF boundingRect() const override { return m_bounds; }
    void paint(QPainter*, const QStyleOptionGraphicsItem*, QWidget*) override {}

    void setFrames(const QString& patron, int n, int msPorFrame = 120);

    // Manual (por si lo usas en otro lado)
    void start();
    void stopAndDecide();
    void toggle();
    bool isRunning() const { return m_running; }

    // Automático con reveal (ms): gira aleatorio entre msMin..msMax, luego muestra
    // el resultado durante revealMs y emite ganador.
    void playAutoRound(int msMin = 1800, int msMax = 2500, int revealMs = 1200);

    // Deshabilitar manualmente una opción (0..n-1). Útil si quieres persistir estado.
    void disableOption(int idx0based);

signals:
    void winnerDecided(int frameIndex, const QString& categoria);

private slots:
    void tick();
    void stopAndDecideRandom();
    void revealTimeout();  // ← fin de la pausa de revelación

private:
    void setFrame(int idx);
    QString categoriaDe(int idx) const;

    QVector<QPixmap> m_frames;   // ruleta_1..N (no se borran)
    QVector<bool>    m_enabled;  // opciones disponibles
    int              m_frame = 0;

    QTimer m_timer;        // anima frames
    bool   m_running = false;

    QTimer m_roundTimer;   // duración de la ronda
    QTimer m_revealTimer;  // pausa de revelación
    int    m_revealMs = 1200;

    class Pix : public QGraphicsPixmapItem {
    public: using QGraphicsPixmapItem::QGraphicsPixmapItem;
    } *m_sprite = nullptr;

    QRectF m_bounds;
};
