#pragma once

#include <QObject>
#include <QGraphicsView>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QWidget>
#include <QEvent>
#include <QPointF>
#include <qmediaplayer.h>
#include "heartshud.h"
#include "mapa.h"
#include "mapagrafo.h"
#include "mapaoverlay.h"
#include "npc_enemigo.h"
#include "personaje.h"
#include "bandodialog.h"
#include "preguntas.h"
#include "usuario.h"


// Forward declarations para evitar includes innecesarios
class mapa_entrada;
class mapa_ruleta;
class mapa_arte;
class Preguntas;
class mapa_ciencia;
class mapa_pelea;

/**
 * @brief Controlador principal de escenas.
 * Se encarga de manejar las transiciones entre mapas,
 * los efectos de fade y la interacción con objetos.
 */

class SceneController : public QObject {
    Q_OBJECT

public:
    // 🔹 Constructor principal
    SceneController(QGraphicsView* view,
                    Mapa* mapaInicial,
                    Personaje* pj,
                    Preguntas* bancoPreguntas,
                    Usuario* usuario,
                    QObject* parent = nullptr);

public slots:
    void onInteractuoCon(const QString& nombre);
     void onInteractuoConEnemigo(NpcEnemigo* enemigo);
     void onPreguntaAulaTerminada();
     void onPreguntaAulaRespondida(bool correcta);
     void onRondaAulaTerminada(bool sinErrores);
     void onMapaSolicitado();

private:
    void fadeTo(Mapa* nuevoMapa, const QPointF& spawn);
    void lanzarPreguntaArte(); // helper para preguntas de Arte

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    HeartsHud* m_hud = nullptr;
    // --- Referencias principales ---
    Preguntas* m_banco = nullptr;
    QGraphicsView* m_view = nullptr;
    Mapa* m_mapaActual = nullptr;
    Personaje* m_pj = nullptr;
    Preguntas* m_preguntas = nullptr;
    HeartsHud* m_hudEnemigo = nullptr;   // NUEVO
    HeartsHud* m_hudJugador = nullptr;
    // opcional, por si luego querés más lógica
    NpcEnemigo* m_enemigoActual = nullptr;
    // --- Efectos visuales (fade) ---
    QWidget* m_overlay = nullptr;
    QGraphicsOpacityEffect* m_eff = nullptr;
    QPropertyAnimation* m_anim = nullptr;

    bool m_politicaPerfecta = false;   // ← aquí guardamos si sacó 5/5 en política
    QMediaPlayer*  m_playerFx = nullptr;
    QAudioOutput*  m_audioFx  = nullptr;
    bool m_arteJugado     = false;
    bool m_cienciaJugado  = false;
    bool m_politicaJugado = false;
    bool m_historiaJugado = false;
    BandoDialog::Resultado m_bandoJugador = BandoDialog::Ninguno;
    Preguntas::Pregunta m_preguntaAula;
    bool m_aulaTienePregunta   = false;   // ya se escogió una pregunta
    bool m_aulaEnModoRespuesta = false;   // el jugador está respondiendo
    Usuario* m_usuario = nullptr;
    NodoMapa m_mapaActualNodo;      // en qué nodo estoy ahora
    int      m_nivelDesbloqueadoMax; // índice máximo desbloqueado (0..5)

    int indiceNodo(NodoMapa n) const;
    void desbloquearHasta(NodoMapa n);
    bool estaDesbloqueado(NodoMapa n) const;
    NodoMapa nodoDesdeMapa(Mapa* mapa) const;
    MapaGrafo*      m_grafoMapa  = nullptr;
    MapaOverlay*    m_overlayMapa = nullptr;
    bool            m_mapaVisible = false;



    void actualizarSalidaRuleta();
};
