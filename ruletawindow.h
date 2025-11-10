#pragma once
#include <QDialog>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QTimer>

class RuletaWindow : public QDialog {
    Q_OBJECT
public:
    explicit RuletaWindow(QWidget* parent = nullptr);

signals:
    // frameIndex = 0..3  (1..4 “humano”); categoria: "Ciencia"/"Arte"/"Politica"/"Historia"
    void winnerDecided(int frameIndex, const QString& categoria);

protected:
    void keyPressEvent(QKeyEvent* e) override;

private slots:
    void tick();

private:
    void cargarFrames(const QString& patron, int n, int msPorFrame);
    void decidirGanadorYCerrar();   // ← NUEVO

    QGraphicsView*       m_view   = nullptr;
    QGraphicsScene*      m_scene  = nullptr;
    QGraphicsPixmapItem* m_item   = nullptr;

    QVector<QPixmap> m_frames; // 4 imágenes ruleta_1..4
    int              m_frame = 0;
    QTimer           m_timer;
    bool             m_animando = false;
};
