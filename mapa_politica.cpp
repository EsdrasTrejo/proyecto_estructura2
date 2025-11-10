#include "mapa_politica.h"
#include <QPen>
#include <QDebug>
#include "npc.h"

mapa_politica::mapa_politica(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("politica");
    // 1. Fondo básico (cámbialo por el tuyo real)
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/mapa_politica1.png");

    // 2. Spawns
    // viene desde la ruleta, desde la puerta de Historia
    m_spawns.insert("desde_ruleta", QPointF(576, 510));
    // por si lo abres directo
    m_spawns.insert("inicio",       QPointF(200, 520));

    const qreal W = sceneRect().width();
    const qreal H = sceneRect().height();

    // 3. Límites básicos
    agregarColision(QRectF(0, 0, W, 40));          // arriba
    agregarColision(QRectF(0, H - 40, W, 40));     // abajo
    agregarColision(QRectF(0, 0, 40, H));          // izquierda
    agregarColision(QRectF(W - 40, 0, 40, H));     // derecha

    // 4. Puerta de salida (para volver a la ruleta)
    // la ponemos a la izquierda como en arte/ciencia
    //QRectF puertaSalida(40, 500, 120, 80);
    //agregarObjetoInteractivo(puertaSalida, "puerta_salida_historia");
    // Debug opcional
    // addRect(puertaSalida, QPen(Qt::yellow));


    addRect(80, 534, 50, 50, QPen(Qt::cyan));
    agregarObjetoInteractivo(QRectF(80, 534, 50, 50),"puerta_discurso");
    agregarObjetoInteractivo(QRectF(280, 515, 60, 40),"mesa_discurso");
     agregarObjetoInteractivo(QRectF(576,510,50,55),"salida_politica");
    agregarColision(QRectF(42, 420, 1500, 80));
    // 6. (Opcional) un NPC de prueba
    auto* cronista = new Npc(this);
    cronista->setNombre("Cronista");
    cronista->setPos(438, 510);
    cronista->setRadioInteraccion(80);
    QPixmap mesa("C:/Users/Usuario/Desktop/posibles escenarios/mesa_libro1.png");
    if (mesa.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(mesa);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(280, 515); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        Item->setScale(0.5);
    }

    // animación idle sencillita (si no tenés sprites, esto quedará vacío pero no rompe)
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i) {
        idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/ayudante/movimiento/movimiento_%1.png").arg(i)));
    }
    cronista->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 160);
    cronista->setAnimIdleActiva(true);

    cronista->setDialogo({
        "Saludos, viajero.",
        "Has entrado en la sala de la Historia.",
        "Aquí recordarás batallas pasadas y héroes olvidados.",
        "Más adelante te haré preguntas sobre fechas y personajes.",
        "Pero por ahora puedes volver cuando quieras."
    });

    addItem(cronista);
}
void mapa_politica::mostrarFeedbackPolitica(bool correcto)
{
    // Si ya había un cartel, lo quitamos primero
    if (m_feedbackItemPolitica) {
        if (m_feedbackItemPolitica->scene())
            removeItem(m_feedbackItemPolitica);
        delete m_feedbackItemPolitica;
        m_feedbackItemPolitica = nullptr;
    }

    // Rutas de las imágenes de CORRECTO / INCORRECTO
    QString ruta = correcto
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/correctoxd.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/incorrectoxdd.png";


    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[historia] No se pudo cargar feedback:" << ruta;
        return;
    }

    // Crear el QGraphicsPixmapItem
    m_feedbackItemPolitica = addPixmap(px);
    m_feedbackItemPolitica->setZValue(900);
    m_feedbackItemPolitica->setScale(0.6);   // ajusta si es muy grande/pequeña

    // Posicionarlo (por ejemplo, arriba centrado)
    QRectF sr = sceneRect();
    QRectF br = m_feedbackItemPolitica->boundingRect();
    qreal x = sr.center().x() - br.width()  * m_feedbackItemPolitica->scale() / 2.0;
    qreal y = 40;   // un poco desde arriba
    m_feedbackItemPolitica->setPos(x, y);

    // Hacer que desaparezca después de 1.5 segundos
    QTimer::singleShot(1500, this, [this]() {
        if (!m_feedbackItemPolitica) return;
        if (m_feedbackItemPolitica->scene())
            removeItem(m_feedbackItemPolitica);
        delete m_feedbackItemPolitica;
        m_feedbackItemPolitica = nullptr;
    });
}


void mapa_politica::mostrarPreguntaConPodios(const Preguntas::Pregunta& p)
{
    // si ya estamos mostrando una → no dejar otra encima
    if (m_procesandoRespuesta) return;

    // si quieres rondas de 5 como ciencia:
    if (m_preguntasRespondidas >= PREGUNTAS_POLITICA_RONDA) {
        qDebug() << "[mapa_politica] ya se respondieron las 5 de esta ronda";
        return;
    }

    preguntaActual = p;

    // Imagen para las opciones (puede ser la misma de los discos)
    QPixmap podium("C:/Users/Usuario/Desktop/posibles escenarios/pagina juego.png");
    if (podium.isNull()) {
        qWarning() << "No se pudo cargar imagen para las opciones de política";
        return;
    }

    // --- banner de pregunta ---
    QFont f;
    f.setPointSize(11);
    f.setBold(true);

    auto* bg = addRect(QRectF(200, 130, 850, 70),
                       QPen(Qt::NoPen),
                       QBrush(QColor(0,0,0,180)));
    bg->setZValue(190);
    uiPreguntaItems << bg;

    auto* txt = addText(p.enunciado, f);
    txt->setDefaultTextColor(QColor(255,230,140));
    txt->setZValue(200);
    txt->setTextWidth(820);
    txt->setPos(215, 140);
    uiPreguntaItems << txt;

    // --- colocar 4 opciones ---
    QPointF base(250, 240);       // más arriba
    qreal separacion = 180;
    qreal escala = 0.5;

    QFont fOp;
    fOp.setPointSize(8);
    fOp.setBold(true);

    for (int i = 0; i < p.opciones.size(); ++i) {
        auto* op = new DiscoOpcionItem(i, podium);
        op->setScale(escala);
        op->setPos(base.x() + i * separacion, base.y());
        addItem(op);
        opcionesActuales.append(op);

        connect(op, &DiscoOpcionItem::discoClickeado,
                this, &mapa_politica::validarRespuestaPolitica);

        // texto de la opción
        auto* lbl = addText(p.opciones[i], fOp);
        lbl->setDefaultTextColor(Qt::white);
        lbl->setZValue(200);

        QRectF br = lbl->boundingRect();
        const qreal cx = op->sceneBoundingRect().center().x();
        const qreal y  = base.y() - br.height() - 6;
        lbl->setPos(cx - br.width()/2.0, y);

        auto* bgLbl = addRect(QRectF(lbl->pos(), br.size()),
                              QPen(Qt::NoPen),
                              QBrush(QColor(0,0,0,160)));
        bgLbl->setZValue(195);

        uiPreguntaItems << bgLbl << lbl;
    }
}
void mapa_politica::validarRespuestaPolitica(int indiceElegido)
{
    if (m_procesandoRespuesta) return;
    m_procesandoRespuesta = true;

    bool correcto = Preguntas::esCorrecta(preguntaActual, indiceElegido);
    if (!correcto) {
        m_huboErrorEnRonda = true;
    }

    // feedback
      mostrarFeedbackPolitica(correcto);

    // deshabilitar clicks
    for (auto* op : opcionesActuales) {
        if (!op) continue;
        op->setAcceptedMouseButtons(Qt::NoButton);
        op->setEnabled(false);
    }

    // limpiar UI (diferido)
    QTimer::singleShot(0, this, [this]() {
        for (auto* op : opcionesActuales) {
            if (!op) continue;
            if (op->scene()) op->scene()->removeItem(op);
            op->deleteLater();
        }
        opcionesActuales.clear();

        for (auto* it : uiPreguntaItems) {
            if (!it) continue;
            if (it->scene()) it->scene()->removeItem(it);
            delete it;
        }
        uiPreguntaItems.clear();

        m_procesandoRespuesta = false;
    });

    // quitar mensaje


    // contar pregunta
    m_preguntasRespondidas++;
    qDebug() << "[politica] respondidas:" << m_preguntasRespondidas
             << "errorEnRonda:" << m_huboErrorEnRonda;

    // si todavía no llegó a 5, no hacemos nada más
    if (m_preguntasRespondidas < PREGUNTAS_POLITICA_RONDA) {
        return;
    }
    bool sinErrores = !m_huboErrorEnRonda;
    emit rondaPoliticaTerminada(sinErrores);

    // 👇 NUEVO: mostrar cartel GANASTE / PERDISTE
    mostrarResultadoFinal(sinErrores);
    // reiniciar para otra ronda
    m_preguntasRespondidas = 0;
    m_huboErrorEnRonda = false;
}

void mapa_politica::mostrarResultadoFinal(bool gano)
{
    // Borrar cartel anterior si existe
    if (m_resultadoItem) {
        if (m_resultadoItem->scene())
            removeItem(m_resultadoItem);
        delete m_resultadoItem;
        m_resultadoItem = nullptr;
    }

    // Cambia estas rutas a las imágenes reales que tengas:
    QString ruta = gano
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/GANO.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/PERDIO.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[politica] No se pudo cargar imagen de resultado:" << ruta;
        return;
    }

    m_resultadoItem = addPixmap(px);
    m_resultadoItem->setZValue(1000);  // bien por encima de todo
    m_resultadoItem->setScale(0.8);    // ajusta si es necesario

    // Centrar en la escena
    QRectF sr = sceneRect();
    QRectF br = m_resultadoItem->boundingRect();
    qreal x = sr.center().x() - br.width()  * m_resultadoItem->scale() / 2.0;
    qreal y = sr.center().y() - br.height() * m_resultadoItem->scale() / 2.0;
    m_resultadoItem->setPos(x, y);

    // Ocultarlo automáticamente después de unos segundos (opcional)
    QTimer::singleShot(4000, this, [this]() {
        if (!m_resultadoItem) return;
        if (m_resultadoItem->scene())
            removeItem(m_resultadoItem);
        delete m_resultadoItem;
        m_resultadoItem = nullptr;
    });

}


