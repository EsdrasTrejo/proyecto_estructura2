#pragma once
#include "discoopcionitem.h"
#include "mapa.h"
#include "npc_enemigo.h"
#include "bandodialog.h"   // donde está BandoDialog::Resultado
#include "personaje.h"
#include "preguntas.h"
#include "usuario.h"
#include <qmediaplayer.h>

class mapa_pelea : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_pelea(Usuario* usuario,BandoDialog::Resultado bandoJugador,
                        QObject* parent = nullptr);
    NpcEnemigo* enemigoPrincipal() const { return m_enemigoPrincipal; }

     void setPersonaje(Personaje* pj) { m_pj = pj; }
     void iniciarPelea(NpcEnemigo* enemigo, Preguntas* banco);

signals:
    void peleaTerminada(bool ganoJugador);
private slots:
    void onOpcionJugadorClickeada(int indice);

private:
    void mostrarTurnoJugador();
    void ejecutarTurnoNpc();
    void limpiarUIBatalla();
    void iniciarBatalla();
private:

    QMediaPlayer*  m_playerVictoria = nullptr;
    QAudioOutput*  m_audioVictoria  = nullptr;

    void reproducirMusicaFinal(bool ganoJugador);
    QGraphicsTextItem* m_lblVidaJugador = nullptr;
    QGraphicsTextItem* m_lblVidaEnemigo = nullptr;


private:
    Preguntas* m_banco = nullptr;
    QGraphicsPixmapItem* m_feedbackItemPelea = nullptr;

    void mostrarFeedbackPelea(bool correcto);

private:
    BandoDialog::Resultado m_bandoJugador = BandoDialog::Ninguno;
    QVector<NpcEnemigo*> enemigos;
    double m_probAciertoNpc = 0.7;
    NpcEnemigo* m_enemigoPrincipal = nullptr;
    static constexpr int TURNOS_TOTALES = 8;
    void animarDerrotaJugador();
    void animarDerrotaEnemigo();
    // ...

    bool evaluarEstadoPelea(bool finPorTurnos);
    void mostrarResultadoPelea(bool ganoJugador);
    // estado de la pelea
    int  m_turnoActual  = 0;   // 0..7
    bool m_turnoJugador = true;

    Preguntas::Pregunta m_preguntaActual;
    Personaje*   m_pj             = nullptr;

    // helpers para animaciones
    void animarAtaqueJugador();
    void animarAtaqueNpc();

    // UI de la pregunta actual
    QVector<DiscoOpcionItem*> m_opciones;
    QVector<QGraphicsItem*>   m_uiPregunta;   // fondo + textos
    QGraphicsRectItem*        m_resaltadoNpc = nullptr;
    Usuario*        m_usuario     = nullptr;
};
