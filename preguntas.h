#pragma once
#include <QObject>
#include <QQueue>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QRandomGenerator>

class Preguntas : public QObject {
    Q_OBJECT
public:
    enum Categoria { Arte = 0, Ciencia = 1, Politica = 2, Historia = 3, Pelea=4, Aula=5,Lab=6};

    struct Pregunta {
        QString enunciado;
        QStringList opciones;
        int indiceCorrecta = -1;      // >=0 si es multiple choice
        QString respuestaLibre;       // usada en preguntas abiertas
        int correcta;
        // 🔹 NUEVO: pistas opcionales
        QString pistaObjeto;          // pista sobre el objeto
        QString pistaRespuesta;       // pista sobre la respuesta
         QString objetoClave;
    };


    explicit Preguntas(QObject* parent = nullptr);

    // ---- Altas / carga ----
    void agregarPregunta(Categoria cat, const Pregunta& p);
    void agregarPreguntaMultiple(Categoria cat, const QString& enunciado,
                                 const QStringList& opciones, int indiceCorrecta);
    void agregarPreguntaAbierta(Categoria cat, const QString& enunciado,
                                const QString& respuestaLibre);

    // Carga desde "dos colas" (preguntas/respuestas) – útil si ya tenés ese formato
    // Inserta como preguntas abiertas (sin opciones)
    void cargarDesdeDosColas(Categoria cat,
                             const QQueue<QString>& colaPreguntas,
                             const QQueue<QString>& colaRespuestas);

    // ---- Operaciones ----
    bool hayPreguntas(Categoria cat) const;
    int  cantidad(Categoria cat) const;

    // Toma la siguiente pregunta (FIFO). Si "ciclica" es true, reencola al final
    bool tomarSiguiente(Categoria cat, Pregunta& out, bool ciclica = false);

    // Toma una aleatoria y la quita. Si "noQuitar" es true, no la elimina.
    bool tomarAleatoria(Categoria cat, Pregunta& out, bool noQuitar = false);

    // Mezcla la cola de la categoría
    void barajar(Categoria cat);

    // Limpia una categoría o todas
    void limpiar(Categoria cat);
    void limpiarTodo();

    // Utilidad de evaluación
    static bool esCorrecta(const Pregunta& p, int opcionElegida);          // para multiple choice
    static bool esCorrectaLibre(const Pregunta& p, const QString& texto);  // para abiertas
    void agregarPreguntaConPistas(Categoria cat,
                                          const QString& enunciado,
                                          const QStringList& opciones,
                                          int indiceCorrecta,
                                          const QString& pistaObjeto,
                                          const QString& pistaRespuesta,
                                          const QString& objetoClave);


private:
    QQueue<Pregunta> m_colas[7];
};
