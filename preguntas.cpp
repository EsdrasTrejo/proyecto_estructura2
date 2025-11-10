#include "preguntas.h"

Preguntas::Preguntas(QObject* parent)
    : QObject(parent)
{
}

void Preguntas::agregarPregunta(Categoria cat, const Pregunta& p) {
    m_colas[static_cast<int>(cat)].enqueue(p);
}

void Preguntas::agregarPreguntaMultiple(Categoria cat, const QString& enunciado,
                                        const QStringList& opciones, int indiceCorrecta) {
    Pregunta p;
    p.enunciado = enunciado;
    p.opciones = opciones;
    p.indiceCorrecta = indiceCorrecta;
    m_colas[static_cast<int>(cat)].enqueue(p);
}

void Preguntas::agregarPreguntaAbierta(Categoria cat, const QString& enunciado,
                                       const QString& respuestaLibre) {
    Pregunta p;
    p.enunciado = enunciado;
    p.indiceCorrecta = -1;
    p.respuestaLibre = respuestaLibre;
    m_colas[static_cast<int>(cat)].enqueue(p);
}

void Preguntas::cargarDesdeDosColas(Categoria cat,
                                    const QQueue<QString>& colaPreguntas,
                                    const QQueue<QString>& colaRespuestas) {
    QQueue<QString> q = colaPreguntas;
    QQueue<QString> r = colaRespuestas;
    while (!q.isEmpty() && !r.isEmpty()) {
        agregarPreguntaAbierta(cat, q.dequeue(), r.dequeue());
    }
    // si una cola es más larga, se ignora el excedente para evitar desfasaje
}

bool Preguntas::hayPreguntas(Categoria cat) const {
    return !m_colas[static_cast<int>(cat)].isEmpty();
}

int Preguntas::cantidad(Categoria cat) const {
    return m_colas[static_cast<int>(cat)].size();
}

bool Preguntas::tomarSiguiente(Categoria cat, Pregunta& out, bool ciclica) {
    auto& q = m_colas[static_cast<int>(cat)];
    if (q.isEmpty()) return false;
    out = q.dequeue();
    if (ciclica) q.enqueue(out);
    return true;
}

bool Preguntas::tomarAleatoria(Categoria cat, Pregunta& out, bool noQuitar) {
    auto& q = m_colas[static_cast<int>(cat)];
    if (q.isEmpty()) return false;

    int idx = QRandomGenerator::global()->bounded(q.size());
    // QQueue no da acceso directo por índice de forma óptima; copiamos a vector temporal
    QVector<Pregunta> tmp = q.toVector();
    out = tmp[idx];

    if (!noQuitar) {
        // reconstruir la cola sin el elemento idx
        tmp.remove(idx);
        q.clear();
        for (const auto& e : tmp) q.enqueue(e);
    }
    return true;
}
void Preguntas::agregarPreguntaConPistas(Categoria cat,
                                         const QString& enunciado,
                                         const QStringList& opciones,
                                         int indiceCorrecta,
                                         const QString& pistaObjeto,
                                         const QString& pistaRespuesta,
                                         const QString& objetoClave)
{
    Pregunta p;
    p.enunciado      = enunciado;
    p.opciones       = opciones;
    p.indiceCorrecta = indiceCorrecta;
    p.pistaObjeto    = pistaObjeto;
    p.pistaRespuesta = pistaRespuesta;
    p.objetoClave    = objetoClave;
    m_colas[static_cast<int>(cat)].enqueue(p);
}





void Preguntas::limpiar(Categoria cat) {
    m_colas[static_cast<int>(cat)].clear();
}

void Preguntas::limpiarTodo() {
    for (auto& q : m_colas) q.clear();
}

bool Preguntas::esCorrecta(const Pregunta& p, int opcionElegida) {
    return p.indiceCorrecta >= 0
           && opcionElegida == p.indiceCorrecta
           && p.indiceCorrecta < p.opciones.size();
}

bool Preguntas::esCorrectaLibre(const Pregunta& p, const QString& texto) {
    if (p.indiceCorrecta != -1) return false; // no es de texto libre
    return !p.respuestaLibre.isEmpty()
           && texto.trimmed().compare(p.respuestaLibre.trimmed(), Qt::CaseInsensitive) == 0;
}
