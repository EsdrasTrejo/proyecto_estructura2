#include "mapa_aula.h"
#include "npc.h"
#include <QDebug>
#include "preguntas.h"
#include "discoopcionitem.h"
#include <QFont>
#include <QTimer>


mapa_aula::mapa_aula(Usuario* usuario,QObject *parent)
    : Mapa(parent)
{
    setIdMapa("aula");
    // 🏫 Fondo del aula
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/ESCENARIOSDESCARTESGAGA.png");

    // 📍 Spawns
     QMap<QString, QPointF> spawns;
    spawns.insert("desde_lobby", QPointF(60, 540));
    spawns.insert("inicio", QPointF(200, 520));
    addRect(QRectF(550, 450, 70, 50), QPen(Qt::green));
    agregarObjetoInteractivo(QRectF(550, 450, 70, 50),"sistema_solar");
    addRect(QRectF(870, 450, 70, 50));
    agregarObjetoInteractivo(QRectF(870, 450, 70, 50),"mapa");
    addRect(QRectF(310, 470, 30, 50));
    agregarObjetoInteractivo(QRectF(310, 470, 30, 50),"planta");
    addRect(QRectF(200, 465, 50, 40));
    agregarObjetoInteractivo(QRectF(200, 465, 50, 40),"libros");
    addRect(QRectF(94, 460, 70, 50));
    agregarObjetoInteractivo(QRectF(94, 460, 70, 50),"mesa");
    addRect(QRectF(1034, 498, 70, 50));
    agregarObjetoInteractivo(QRectF(1034, 498, 70, 50),"pizarra");
    addRect(QRectF(918, 528, 90, 120));
    agregarObjetoInteractivo(QRectF(918, 528, 90, 120),"mesa_pista");
    agregarColision(QRectF(938, 528, 60, 120));
    addRect(QRectF(628, 540, 60, 60), QPen(Qt::cyan)); // debug opcional
    agregarObjetoInteractivo(QRectF(628, 540, 60, 60), "npc_a_pregunta");

    // 🚪 Objeto interactivo de salida (por ejemplo, puerta)
    agregarObjetoInteractivo(QRectF(56, 558, 50, 50), "puerta_salida_aula");
    QPixmap sistemasolar("C:/Users/Usuario/Desktop/posibles escenarios/sistema solarxd.png");
    if (sistemasolar.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(sistemasolar);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(550,390); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    QPixmap mapa("C:/Users/Usuario/Desktop/posibles escenarios/mapa_1.png");
    if (mapa.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(mapa);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(860,410); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    QPixmap libros("C:/Users/Usuario/Desktop/posibles escenarios/librosxd.png");
    if (libros.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(libros);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(194,460); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    QPixmap planta("C:/Users/Usuario/Desktop/posibles escenarios/planta.png");
    if (planta.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(planta);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(294,430); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    QPixmap mesa("C:/Users/Usuario/Desktop/posibles escenarios/mesa_libro1.png");
    if (mesa.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(mesa);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(94,460); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    QPixmap pizarra("C:/Users/Usuario/Desktop/posibles escenarios/pizarraxd.png");
    if (pizarra.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(pizarra);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(1034,498); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    // 🪑 Mesas o colisiones básicas del aula
    // (las ajustaremos más adelante con coordenadas reales)
    agregarColision(QRectF(100, 300, 500, 50)); // ejemplo: fila de mesas
    agregarColision(QRectF(100, 400, 500, 50)); // segunda fila

    // Inicializa texto, decoración, etc.


    qDebug() << "[mapa_aula] Mapa cargado correctamente.";

    auto* cronista = new Npc(this);
    cronista->setNombre("cronista");
    cronista->setPos(260, 564);
    cronista->setRadioInteraccion(80);

    // animación idle sencillita (si no tenés sprites, esto quedará vacío pero no rompe)
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i) {
        idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/ayudantee/Movimiento/movimientoo_%1.png").arg(i)));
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

    auto* a = new Npc(this);
    a->setNombre("a");
    a->setPos(638, 564);
    a->setRadioInteraccion(80);

    // animación idle sencillita (si no tenés sprites, esto quedará vacío pero no rompe)
    QVector<QPixmap> idleAbaj;
    for (int i = 1; i <= 7; ++i) {
        idleAbaj.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/emanuel/Movimiento/Movimiento_%1.png").arg(i)));
    }
    a->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbaj, 160);
    a->setAnimIdleActiva(true);

    a->setDialogo({
        "Saludos, viajero.",
        "Has entrado en la sala de la Historia.",
        "Aquí recordarás batallas pasadas y héroes olvidados.",
        "Más adelante te haré preguntas sobre fechas y personajes.",
        "Pero por ahora puedes volver cuando quieras."
    });

    addItem(a);
}

void mapa_aula::setBancoPreguntas(Preguntas* banco)
{
    m_banco = banco;
}

void mapa_aula::limpiarUIAula()
{
    for (auto* it : m_uiAula) {
        if (!it) continue;
        if (it->scene()) removeItem(it);
        delete it;
    }
    m_uiAula.clear();

    for (auto* op : m_opcionesAula) {
        if (!op) continue;
        if (op->scene()) removeItem(op);
        op->deleteLater();
    }
    m_opcionesAula.clear();
}
void mapa_aula::mostrarPreguntaIntro(const Preguntas::Pregunta& p)
{
    limpiarUIAula();

    m_preguntaActual = p;
    m_tienePregunta  = true;

    // Banner de pregunta
    QFont fPregunta;
    fPregunta.setPointSize(11);
    fPregunta.setBold(true);

    QRectF box(200, 80, 850, 80);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0,0,0,180)));
    bg->setZValue(190);
    m_uiAula << bg;

    auto* txt = addText(p.enunciado, fPregunta);
    txt->setDefaultTextColor(QColor(255,230,140));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiAula << txt;

    // Listar opciones (solo texto) para que el jugador las lea
    QFont fOp;
    fOp.setPointSize(9);
    fOp.setBold(true);

    qreal y = box.bottom() + 10;
    for (int i = 0; i < p.opciones.size(); ++i) {
        QString linea = QString("%1) %2").arg(i+1).arg(p.opciones[i]);
        auto* lbl = addText(linea, fOp);
        lbl->setDefaultTextColor(Qt::white);
        lbl->setZValue(200);
        lbl->setPos(box.left() + 20, y);
        y += lbl->boundingRect().height() + 2;
        m_uiAula << lbl;
    }
}

void mapa_aula::mostrarOpcionesInteractivo(const Preguntas::Pregunta& p)
{
    if (!m_tienePregunta) {
        qDebug() << "[mapa_aula] No hay pregunta activa para responder.";
        return;
    }
    if (m_procesandoRespuesta) return;

    limpiarUIAula();

    // Banner de pregunta de nuevo (arriba)
    QFont fPregunta;
    fPregunta.setPointSize(11);
    fPregunta.setBold(true);

    QRectF box(200, 80, 850, 80);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0,0,0,180)));
    bg->setZValue(190);
    m_uiAula << bg;

    auto* txt = addText(p.enunciado, fPregunta);
    txt->setDefaultTextColor(QColor(255,230,140));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiAula << txt;

    // Imagen de la opción (disco, libro, etc.)
    QPixmap img("C:/Users/Usuario/Desktop/posibles escenarios/DISCO.png");
    if (img.isNull()) {
        qWarning() << "[mapa_aula] No se pudo cargar DISCO.png";
        return;
    }

    QPointF base(250, 230);
    qreal   separacion = 180;
    qreal   escala     = 0.5;

    QFont fOp;
    fOp.setPointSize(8);
    fOp.setBold(true);

    for (int i = 0; i < p.opciones.size(); ++i) {
        auto* op = new DiscoOpcionItem(i, img);
        op->setScale(escala);
        op->setPos(base.x() + i * separacion, base.y());
        addItem(op);
        m_opcionesAula.append(op);

        connect(op, &DiscoOpcionItem::discoClickeado,
                this, &mapa_aula::validarRespuestaAula);

        // Texto de la opción encima del disco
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

        m_uiAula << bgLbl << lbl;
    }
}
void mapa_aula::mostrarFeedbackAula(bool correcto)
{
    // Si ya había un cartel, lo quitamos primero
    if (m_feedbackItemAula) {
        if (m_feedbackItemAula->scene())
            removeItem(m_feedbackItemAula);
        delete m_feedbackItemAula;
        m_feedbackItemAula = nullptr;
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
    m_feedbackItemAula = addPixmap(px);
    m_feedbackItemAula->setZValue(900);
    m_feedbackItemAula->setScale(0.6);   // ajusta si es muy grande/pequeña

    // Posicionarlo (por ejemplo, arriba centrado)
    QRectF sr = sceneRect();
    QRectF br = m_feedbackItemAula->boundingRect();
    qreal x = sr.center().x() - br.width()  * m_feedbackItemAula->scale() / 2.0;
    qreal y = 40;   // un poco desde arriba
    m_feedbackItemAula->setPos(x, y);

    // Hacer que desaparezca después de 1.5 segundos
    QTimer::singleShot(1500, this, [this]() {
        if (!m_feedbackItemAula) return;
        if (m_feedbackItemAula->scene())
            removeItem(m_feedbackItemAula);
        delete m_feedbackItemAula;
        m_feedbackItemAula = nullptr;
    });
}


void mapa_aula::validarRespuestaAula(int indiceElegido)
{
    // Evitar doble click mientras procesamos
    static bool procesando = false;
    if (procesando) return;
    procesando = true;

    bool correcto = Preguntas::esCorrecta(m_preguntaActual, indiceElegido);


    // Si falló alguna, marcamos que hubo error en la ronda
    if (!correcto) {
        m_huboErrorEnRondaAula = true;
    }

    // Mensaje visual
    mostrarFeedbackAula(correcto);

    // Deshabilitar opciones para que no siga clicando
    for (auto* op : m_opcionesAula) {
        if (!op) continue;
        op->setAcceptedMouseButtons(Qt::NoButton);
        op->setEnabled(false);
    }

    // Limpiar UI (opciones + textos) de forma diferida
    QTimer::singleShot(0, this, [this]() {
        for (auto* op : m_opcionesAula) {
            if (!op) continue;
            if (op->scene()) op->scene()->removeItem(op);
            op->deleteLater();
        }
        m_opcionesAula.clear();

        for (auto* ui : m_uiAula) {
            if (!ui) continue;
            if (ui->scene()) ui->scene()->removeItem(ui);
            delete ui;
        }
        m_uiAula.clear();
    });

    // Quitar mensaje al rato



    // ---- CONTADOR DE PREGUNTAS ----
    m_preguntasRespondidasAula++;
    qDebug() << "[aula] respondidas:" << m_preguntasRespondidasAula
             << "huboError=" << m_huboErrorEnRondaAula;

    // ¿Llegamos al total de la ronda (por ejemplo 6)?
    if (m_preguntasRespondidasAula == PREGUNTAS_AULA_RONDA) {
        bool sinErrores = !m_huboErrorEnRondaAula;

        // Mostrar imagen GANADOR / PERDISTE
        mostrarResultadoAula(sinErrores);

        // Avisar al SceneController
        emit rondaAulaTerminada(sinErrores);

        // Reiniciar para la próxima ronda
        m_preguntasRespondidasAula = 0;
        m_huboErrorEnRondaAula     = false;
    }

    // 👇 MUY IMPORTANTE: marcar que ya no hay pregunta activa
    m_tienePregunta = false;
     emit preguntaAulaRespondida(correcto);
    procesando = false;

}
void mapa_aula::mostrarResultadoAula(bool gano)
{
    QString ruta = gano
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/GANO.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/PERDIO.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[aula] No se pudo cargar imagen de resultado:" << ruta;
        return;
    }
    if(gano){
        m_usuario->agregarLogro("El mejor de la clase");
        m_usuario->sumarPuntos(100);
    }
    auto* item = addPixmap(px);
    item->setZValue(2000);   // bien encima de todo

    QRectF sr = sceneRect();
    item->setPos(sr.center().x() - px.width()  / 2,
                 120);


     QTimer::singleShot(3000, this, [this, item]() {
         if (item->scene()) removeItem(item);
         delete item;
    //     // aquí podrías emitir otra señal o mandar de regreso al lobby
     });
}

void mapa_aula::mostrarPistaObjeto(const Preguntas::Pregunta& p)
{
    // Limpio solo las pistas anteriores (si quieres puedes limpiar todo)
    limpiarUIAula();

    QFont f;
    f.setPointSize(10);
    f.setBold(true);

    QRectF box(220, 120, 700, 60);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 180)));
    bg->setZValue(190);
    m_uiAula << bg;

    // Aquí supongo que tu struct Pregunta tiene algo como p.pistaObjeto
    QString textoPista = p.pistaObjeto.isEmpty()
                             ? QStringLiteral("Pista del objeto: (no definida)")
                             : p.pistaObjeto;

    auto* txt = addText(textoPista, f);
    txt->setDefaultTextColor(Qt::cyan);
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiAula << txt;
}
void mapa_aula::mostrarPreguntaAula(const Preguntas::Pregunta& p)
{
    limpiarUIAula();

    QFont f;
    f.setPointSize(11);
    f.setBold(true);

    QRectF box(200, 100, 850, 70);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 180)));
    bg->setZValue(190);
    m_uiAula << bg;

    // --- Texto de la pregunta ---
    auto* txt = addText(p.enunciado, f);
    txt->setDefaultTextColor(QColor(255, 230, 140));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiAula << txt;

    // --- Opciones ---
    QPointF base(250, 230);
    qreal separacion = 180;
    qreal escala = 0.5;

    QFont fOp;
    fOp.setPointSize(8);
    fOp.setBold(true);

    for (int i = 0; i < p.opciones.size(); ++i) {
        auto* op = addText(p.opciones[i], fOp);
        op->setDefaultTextColor(Qt::white);
        op->setZValue(200);
        op->setPos(base.x() + i * separacion, base.y());
        m_uiAula << op;
    }
}


void mapa_aula::mostrarPistaRespuesta(const Preguntas::Pregunta& p,
                                      const QString& nombreObjeto)
{
    limpiarUIAula();  // siempre limpiamos antes

    QFont f;
    f.setPointSize(10);
    f.setBold(true);

    QRectF box(220, 140, 840, 60);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 180)));
    bg->setZValue(190);
    m_uiAula << bg;

    QString texto;

    // 👇 Aquí está la magia:
    if (!p.objetoClave.isEmpty() && nombreObjeto == p.objetoClave) {
        // Es el objeto correcto → mostramos la pista real
        texto = p.pistaRespuesta;
    } else {
        // No es el objeto de la pista → mensaje genérico
        texto = "Este objeto no tiene relación con la pregunta actual.";
    }

    auto* txt = addText(texto, f);
    txt->setDefaultTextColor(QColor(255, 220, 120));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiAula << txt;
}

