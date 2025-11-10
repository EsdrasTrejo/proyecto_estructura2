#pragma once
#include "npc.h"
#include "bandodialog.h"

class NpcEnemigo : public Npc
{
    Q_OBJECT
public:
    explicit NpcEnemigo(QObject* parent = nullptr);

    void configurarContraBando(BandoDialog::Resultado bandoJugador);

    // --- vidas / corazones ---
    int vidas()     const { return m_vidas; }
    int vidasMax()  const { return m_vidasMax; }
    void resetVidas();
    void perderCorazon(int n = 1);
    void recibirGolpe();
signals:
    void vidasActualizadas(int vidasActuales);
signals:
    void corazonesActualizados(int);
    void enemigoDerrotado();

public:
    BandoDialog::Resultado m_bandoEnemigo = BandoDialog::Ninguno;

    int m_vidasMax = 4;   // siempre 4 corazones
    int m_vidas    = 4;
    int m_corazones = 4;
 BandoDialog::Resultado bandoEnemigo()  { return m_bandoEnemigo; }
    void cargarSpritesBando1();
    void cargarSpritesBando2();
};
