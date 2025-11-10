#include "heartshud.h"

HeartsHud::HeartsHud(QWidget* parent) : QWidget(parent) {
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAutoFillBackground(false);
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(0,0,0,0);
    lay->setSpacing(6);
    for (int i=0;i<4;++i) {
        hearts[i] = new QLabel(this);
        hearts[i]->setScaledContents(true);
        hearts[i]->setFixedSize(28, 28);   // tamaño del icono en HUD
        lay->addWidget(hearts[i]);
    }
    setLayout(lay);
}

void HeartsHud::setSprites(const QPixmap& vacio, const QPixmap& lleno) {
    pixVacio = vacio;  pixLleno = lleno;
    setCount(0);
}

void HeartsHud::setCount(int llenos) {
    for (int i=0;i<4;++i) {
        hearts[i]->setPixmap(i < llenos ? pixLleno : pixVacio);
    }
}
