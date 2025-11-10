#pragma once

#include "mapa.h"
#include "preguntas.h"
#include "discoopcionitem.h"

#include <QVector>

class Npc;

class mapa_laboratorio : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_laboratorio(QObject *parent = nullptr);

    // El controlador te pasa la pregunta que toque para esa máquina
    void mostrarPreguntaLab(const Preguntas::Pregunta& p);

signals:
    // Cuando se terminan las 5 preguntas, avisamos si nunca falló
    void rondaLaboratorioTerminada(bool sinErrores);

private slots:
    void validarRespuestaLab(int indiceElegido);

private:
    // UI de la pregunta (fondos, textos, etc.)
    QVector<QGraphicsItem*>   m_uiLab;
    // Opciones clickeables (las imágenes tipo disco/libro)
    QVector<DiscoOpcionItem*> m_opcionesLab;

    Preguntas::Pregunta m_preguntaActual;
    bool m_procesandoRespuestaLab   = false;
    int  m_preguntasRespondidasLab  = 0;
    bool m_huboErrorEnLaboratorio   = false;

    static constexpr int PREGUNTAS_LAB_RONDA = 5;
    QGraphicsPixmapItem* m_feedbackItemLab = nullptr;

    void mostrarFeedbackLab(bool correcto);
};
