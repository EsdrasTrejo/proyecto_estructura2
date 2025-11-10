#pragma once
#include "mapa.h"
#include <QMap>
#include <QList>
#include "preguntas.h"
#include "discoopcionitem.h"

class mapa_politica : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_politica(QObject* parent = nullptr);

    QPointF spawn(const QString& nombre, const QPointF& porDefecto) const {
        return m_spawns.value(nombre, porDefecto);
    }

    // llamada desde el controller
    void mostrarPreguntaConPodios(const Preguntas::Pregunta& p);
    void validarRespuestaPolitica(int indiceElegido);

signals:
    void rondaPoliticaTerminada(bool sinErrores);

private:
    QMap<QString, QPointF> m_spawns;

    // para la UI de la pregunta
    Preguntas::Pregunta preguntaActual;
    QList<QGraphicsItem*> uiPreguntaItems;
    QList<DiscoOpcionItem*> opcionesActuales;
    QGraphicsPixmapItem* m_resultadoItem = nullptr;   // cartel de ganaste/perdiste
    void mostrarResultadoFinal(bool gano);
    bool m_procesandoRespuesta = false;
    // si quieres mismo sistema de 5 preguntas:
    bool m_huboErrorEnRonda = false;
    int  m_preguntasRespondidas = 0;
    static constexpr int PREGUNTAS_POLITICA_RONDA = 5;
    QGraphicsPixmapItem* m_feedbackItemPolitica = nullptr;

    void mostrarFeedbackPolitica(bool correcto);
};
