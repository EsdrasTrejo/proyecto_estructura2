
#pragma once
#include "npc.h"
class Mapa;

class NpcMovil : public Npc {
    Q_OBJECT
public:
    explicit NpcMovil(Mapa* mapa, QObject* parent=nullptr);

    void setDestino(const QPointF& p);
    void setVelocidad(qreal pxPorTick);
    void setMoverTrasDialogo(bool v);

    // === SECUENCIA DE ACCIONES (HABLAR / MOVER / ESPERAR) ===
    struct Paso {
        enum Tipo { Hablar, MoverA, Esperar } tipo;
        QString  texto;    // para Hablar
        QPointF  destino;  // para MoverA
        int      ms = 0;   // para Esperar o auto-cerrar diálogo
        // atajos de fábrica:
        static Paso Decir(const QString& t, int msMostrar = 1200) { Paso p{Hablar,t,{},msMostrar}; return p; }
        static Paso Mover(const QPointF& d) { Paso p{MoverA,{},d,0}; return p; }
        static Paso Wait(int ms) { Paso p{Esperar,{}, {}, ms}; return p; }
    };

    void setSecuencia(const QVector<Paso>& pasos);
    void iniciarSecuencia();  // comienza en el paso 0

protected:
    // si sigues usando diálogos normales del NPC con E, esto no estorba
    void onDialogoTermina() override; // usado solo en modo “mover tras diálogo simple”

private slots:
    void step();              // ya lo tienes: mueve con colisiones
    void continuarSecuencia(); // avanza al siguiente paso del guion
    void cerrarBurbujaYSeguir();// cierra diálogo tras ms y continúa

private:
    bool llego() const;
    bool intentaMover(const QPointF& delta);

    // ---- movimiento base ----
    Mapa*   m_mapa = nullptr;
    QPointF m_destino;
    qreal   m_step = 3.0;
    bool    m_moverTrasDialogo = true;
    QTimer  m_timer;

    // ---- secuencia ----
    QVector<Paso> m_seq;
    int           m_idx = -1;
    QTimer        m_seqTimer; // para Esperar y para autocerrar burbuja
    bool          m_enSecuencia = false;
};

