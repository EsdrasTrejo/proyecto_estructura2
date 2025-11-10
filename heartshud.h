#pragma once
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>

class HeartsHud : public QWidget {
    Q_OBJECT
public:
    explicit HeartsHud(QWidget* parent = nullptr);

    void setSprites(const QPixmap& vacio, const QPixmap& lleno);
public slots:
    void setCount(int llenos);   // 0..4

private:
    QLabel* hearts[4] = {nullptr,nullptr,nullptr,nullptr};
    QPixmap pixVacio, pixLleno;
};
