#pragma once
#include "mapa.h"
#include "preguntas.h"
#include "usuario.h"

class DiscoOpcionItem;

class mapa_aula : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_aula(Usuario* usuario,QObject *parent = nullptr);

    void setBancoPreguntas(Preguntas* banco);

    // FASE 1: solo ver enunciado + opciones en texto
    void mostrarPreguntaIntro(const Preguntas::Pregunta& p);

    // FASE 2: opciones clickeables (cuando el jugador vuelve al NPC)
    void mostrarOpcionesInteractivo(const Preguntas::Pregunta& p);

    // Pistas:
    void mostrarPistaObjeto(const Preguntas::Pregunta& p);
    void mostrarPistaRespuesta(const Preguntas::Pregunta& p, const QString& nombreObjeto);
void mostrarPreguntaAula(const Preguntas::Pregunta& p);
    void mostrarResultadoAula(bool gano);
signals:
    void preguntaAulaRespondida(bool correcta);
    void preguntaAulaTerminada();
    void rondaAulaTerminada(bool sinErrores);

public slots:
    void validarRespuestaAula(int indiceElegido);

private:
    Preguntas* m_banco = nullptr;
    Preguntas::Pregunta m_preguntaActual;
    bool m_tienePregunta       = false;   // ya hay pregunta activa
    bool m_procesandoRespuesta = false;   // para evitar doble click
    QList<QGraphicsItem*>      m_uiAula;       // textos/banners/pistas/pregunta
    QList<DiscoOpcionItem*>    m_opcionesAula; // discos clickeables
    static constexpr int PREGUNTAS_AULA_RONDA = 6;  // o el número que uses
    int  m_preguntasRespondidasAula = 0;
    bool m_huboErrorEnRondaAula    = false;
     Preguntas::Pregunta m_preguntaAula;
     Usuario*        m_usuario     = nullptr;
     QGraphicsPixmapItem* m_feedbackItemAula = nullptr;

     void mostrarFeedbackAula(bool correcto);


    void limpiarUIAula();
};
