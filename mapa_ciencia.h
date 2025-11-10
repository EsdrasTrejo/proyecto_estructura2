#include "mapa.h"
#include "preguntas.h"
#include "discoopcionitem.h"

class mapa_ciencia : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_ciencia(QObject* parent = nullptr);
    QPointF spawn(const QString& nombre, const QPointF& porDefecto) const {
        return m_spawns.value(nombre, porDefecto);
    }

    void mostrarPreguntaConFrascos(const Preguntas::Pregunta& p);
    void validarRespuestaFrasco(int indiceElegido);

signals:
    void rondaCienciaTerminada(bool sinErrores);




private:
    void mostrarFeedbackCiencia(bool correcto);
    void mostrarResultadoCiencia(bool gano);
    QMap<QString, QPointF> m_spawns;
    Preguntas::Pregunta preguntaActual;
    QList<QGraphicsItem*> uiPreguntaItems;
    QList<DiscoOpcionItem*> frascosActuales;
    bool m_procesandoRespuesta = false;
    QTimer* m_timerShakeCiencia = nullptr;
    QPointF m_centroOriginalCiencia;
    bool m_huboErrorEnRonda = false;      // si falló alguna de las 5
    int  m_preguntasRespondidas = 0;      // cuántas lleva en esta ronda
    static constexpr int PREGUNTAS_CIENCIA_RONDA = 5;
    QGraphicsPixmapItem* m_calderoItem = nullptr;
    QVector<QPixmap> m_framesExplosion;
    QGraphicsPixmapItem* m_feedbackItemCiencia  = nullptr;
    QGraphicsPixmapItem* m_resultadoItemCiencia = nullptr;
};
