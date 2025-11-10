#pragma once
#include "mapa.h"
#include <QGraphicsPixmapItem>

class RuletaItem;

class mapa_ruleta : public Mapa {
    Q_OBJECT
public:
    explicit mapa_ruleta(QObject* parent=nullptr);

public slots:
    void ocultarCandado(int idx0based); // 0..3
    void toggleRuleta();                 // ← llamaremos esto cuando el jugador presione E en "ruleta_ui"
    void activarPuerta(int idx0based);

private:
    QGraphicsPixmapItem* m_candados[4] = {nullptr, nullptr, nullptr, nullptr};
    RuletaItem*          m_ruleta = nullptr;
    QSet<int>            m_puertasActivas;
private:
    bool m_salidaActiva = false;
public:
    void activarSalidaFinal();

};
