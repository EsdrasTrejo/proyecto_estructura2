#include "mapa.h"
#include "preguntas.h"
#include "discoopcionitem.h"
#include <QList>

class mapa_historia : public Mapa
{
    Q_OBJECT
public:
    explicit mapa_historia(QObject* parent = nullptr);

    QPointF spawn(const QString& nombre, const QPointF& porDefecto) const {
        return m_spawns.value(nombre, porDefecto);
    }

    // 🔹 llamado desde el SceneController al presionar E en poso_agua
    void mostrarPreguntaConPergaminos(const Preguntas::Pregunta& p);
    void validarRespuestaHistoria(int indiceElegido);

signals:
    void rondaHistoriaTerminada(bool sinErrores); // por si luego querés sumar corazón

private:
    QMap<QString, QPointF> m_spawns;

    // --- UI de preguntas ---
    Preguntas::Pregunta      preguntaActual;
    QList<QGraphicsItem*>    uiPreguntaItems;   // banner de pregunta + textos
    QList<DiscoOpcionItem*>  opcionesActuales;  // pergaminos clickeables
    bool                     m_procesandoRespuesta = false;

    // si luego quieres hacer lógica de 5 preguntas como en ciencia/política:
    bool m_huboErrorEnRonda = false;
    int  m_preguntasRespondidas = 0;
    static constexpr int PREGUNTAS_HISTORIA_RONDA = 5;
    QVector<QGraphicsPixmapItem*> m_fuegos;          // los 5 sprites de fuego
    QMap<QString,int>             m_fuegoIndexPorNombre; // "fuego_1" → índice
    int                      m_creditosFuego = 0;
    void mostrarResultadoFinal(bool gano);
    QGraphicsPixmapItem* m_resultadoItem = nullptr;

    QGraphicsPixmapItem* m_feedbackItemHistoria = nullptr;

    void mostrarFeedbackHistoria(bool correcto);
public:
    // nueva función para cuando el jugador presiona E sobre un fuego
    void intentarApagarFuego(const QString& nombreFuego);


};
