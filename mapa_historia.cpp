#include "mapa_historia.h"
#include <QPen>
#include <QDebug>
#include "fuegoanimado.h"
#include "npc.h"

mapa_historia::mapa_historia(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("historia");
    // 1. Fondo básico (cámbialo por el tuyo real)
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/Historiaopcion2.png");

    // 2. Spawns
    // viene desde la ruleta, desde la puerta de Historia
    m_spawns.insert("desde_ruleta", QPointF(90, 540));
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


     addRect(274, 485, 50, 55, QPen(Qt::cyan));
    agregarColision(QRectF(42, 420, 1500, 80));
     agregarObjetoInteractivo(QRectF(274, 485, 50, 55),"Poso_Agua");

    // 6. (Opcional) un NPC de prueba
    auto* cronista = new Npc(this);
    cronista->setNombre("Cronista");
    cronista->setPos(140, 520);
    cronista->setRadioInteraccion(80);

    // animación idle sencillita (si no tenés sprites, esto quedará vacío pero no rompe)
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i) {
        idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/HISTORIA/MOVIMIENTO/Movimiento_1.png").arg(i)));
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
    QPixmap poso("C:/Users/Usuario/Desktop/posibles escenarios/poso.png");
    if (poso.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(poso);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(264, 480); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        Item->setScale(0.5);
    }

    QString baseRuta = "C:/Users/Usuario/Desktop/posibles escenarios/Fuego/fuego_";
    // fuego_1.png, fuego_2.png, ..., fuego_7.png

    struct DefFuego {
        QString nombre;
        QRectF  zona;
        QPointF pos;
    };

    QVector<DefFuego> defs = {
                              {"fuego_1", QRectF(370, 520, 48, 64), {370, 520}},
                              {"fuego_2", QRectF(540, 520, 48, 64), {540, 520}},
                              {"fuego_3", QRectF(710, 520, 48, 64), {710, 520}},
                              {"fuego_4", QRectF(880, 520, 48, 64), {880, 520}},
                              {"fuego_5", QRectF(1050, 520, 48, 64), {1050, 520}},
                              };

    for (const auto& def : defs) {
        auto* fuego = new FuegoAnimado(baseRuta); // 7 frames por defecto
        fuego->setZValue(80);
        fuego->setScale(0.6);
        fuego->setPos(def.pos);
        fuego->iniciar();               // 🔥 aquí empieza la animación
        addItem(fuego);

        m_fuegos.append(fuego);
        m_fuegoIndexPorNombre.insert(def.nombre, m_fuegos.size() - 1);

        agregarObjetoInteractivo(def.zona, def.nombre);
        // addRect(def.zona, QPen(Qt::red)); // debug
    }


}
void mapa_historia::mostrarFeedbackHistoria(bool correcto)
{
    // Si ya había un cartel, lo quitamos primero
    if (m_feedbackItemHistoria) {
        if (m_feedbackItemHistoria->scene())
            removeItem(m_feedbackItemHistoria);
        delete m_feedbackItemHistoria;
        m_feedbackItemHistoria = nullptr;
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
    m_feedbackItemHistoria = addPixmap(px);
    m_feedbackItemHistoria->setZValue(900);
    m_feedbackItemHistoria->setScale(0.6);   // ajusta si es muy grande/pequeña

    // Posicionarlo (por ejemplo, arriba centrado)
    QRectF sr = sceneRect();
    QRectF br = m_feedbackItemHistoria->boundingRect();
    qreal x = sr.center().x() - br.width()  * m_feedbackItemHistoria->scale() / 2.0;
    qreal y = 40;   // un poco desde arriba
    m_feedbackItemHistoria->setPos(x, y);

    // Hacer que desaparezca después de 1.5 segundos
    QTimer::singleShot(1500, this, [this]() {
        if (!m_feedbackItemHistoria) return;
        if (m_feedbackItemHistoria->scene())
            removeItem(m_feedbackItemHistoria);
        delete m_feedbackItemHistoria;
        m_feedbackItemHistoria = nullptr;
    });
}


void mapa_historia::mostrarPreguntaConPergaminos(const Preguntas::Pregunta& p)
{
    if (m_procesandoRespuesta) return;

    // si quieres limitar a 5 por ronda, opcional:
    if (m_preguntasRespondidas >= PREGUNTAS_HISTORIA_RONDA) {
        qDebug() << "[mapa_historia] Ya se respondieron las 5 de esta ronda.";
        return;
    }

    preguntaActual = p;
    if (m_preguntasRespondidas == 0) {
        m_huboErrorEnRonda = false;
    }// arranca “limpio” para esta pregunta

    // Imagen que usarás como “opción” (pergamino, libro, etc.)
    QPixmap pergamino("C:/Users/Usuario/Desktop/posibles escenarios/cubo de agua.png");
    if (pergamino.isNull()) {
        qWarning() << "No se pudo cargar la imagen del pergamino. Usando DISCO.";
        pergamino.load("C:/Users/Usuario/Desktop/posibles escenarios/DISCO.png");
        if (pergamino.isNull()) {
            qWarning() << "Tampoco se pudo cargar DISCO.png";
            return;
        }
    }

    // --- Banner de pregunta ---
    QFont fPregunta;
    fPregunta.setPointSize(11);
    fPregunta.setBold(true);

    QRectF box(200, 100, 850, 70);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 180)));
    bg->setZValue(190);
    uiPreguntaItems << bg;

    auto* txt = addText(p.enunciado, fPregunta);
    txt->setDefaultTextColor(QColor(255, 230, 140));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    uiPreguntaItems << txt;

    // --- Opciones como pergaminos ---
    QPointF base(250, 200);     // posición base
    qreal   separacion = 180;   // espacio horizontal entre opciones
    qreal   escala = 0.5;

    QFont fOpcion;
    fOpcion.setPointSize(8);
    fOpcion.setBold(true);

    for (int i = 0; i < p.opciones.size(); ++i) {
        // item clickeable
        auto* op = new DiscoOpcionItem(i, pergamino);
        op->setScale(escala);
        op->setPos(base.x() + i * separacion, base.y());
        addItem(op);
        opcionesActuales.append(op);

        connect(op, &DiscoOpcionItem::discoClickeado,
                this, &mapa_historia::validarRespuestaHistoria);

        // texto encima del pergamino
        auto* lbl = addText(p.opciones[i], fOpcion);
        lbl->setDefaultTextColor(Qt::white);
        lbl->setZValue(200);

        QRectF br = lbl->boundingRect();
        const qreal cx = op->sceneBoundingRect().center().x();
        const qreal y  = base.y() - br.height() - 6;
        lbl->setPos(cx - br.width() / 2.0, y);

        auto* bgLbl = addRect(QRectF(lbl->pos(), br.size()),
                              QPen(Qt::NoPen),
                              QBrush(QColor(0, 0, 0, 160)));
        bgLbl->setZValue(195);

        uiPreguntaItems << bgLbl << lbl;
    }
}
void mapa_historia::validarRespuestaHistoria(int indiceElegido)
{
    if (m_procesandoRespuesta) return;
    m_procesandoRespuesta = true;

    bool correcto = Preguntas::esCorrecta(preguntaActual, indiceElegido);

    // Si falló alguna, marcamos error de la ronda
    if (!correcto) {
        m_huboErrorEnRonda = true;
    } else {
        // ✅ respuesta correcta = un fuego que puedes apagar
        if (m_creditosFuego < m_fuegos.size()) {
            m_creditosFuego++;
            qDebug() << "[historia] crédito de fuego ganado. créditos =" << m_creditosFuego;
        }
    }

    // feedback visual
       mostrarFeedbackHistoria(correcto);
    // deshabilitar opciones (evita doble click)
    for (auto* op : opcionesActuales) {
        if (!op) continue;
        op->setAcceptedMouseButtons(Qt::NoButton);
        op->setEnabled(false);
    }

    // limpiar UI (pergaminos + textos) de forma diferida
    QTimer::singleShot(0, this, [this]() {
        for (auto* op : opcionesActuales) {
            if (!op) continue;
            if (op->scene()) op->scene()->removeItem(op);
            op->deleteLater();
        }
        opcionesActuales.clear();

        for (auto* ui : uiPreguntaItems) {
            if (!ui) continue;
            if (ui->scene()) ui->scene()->removeItem(ui);
            delete ui;
        }
        uiPreguntaItems.clear();

        m_procesandoRespuesta = false;
    });

    // quitar mensaje luego de 1.5 s


    // ✅ 1) marcar que respondió una pregunta
    m_preguntasRespondidas++;
    qDebug() << "[historia] respondidas:" << m_preguntasRespondidas
             << "huboError=" << m_huboErrorEnRonda;

    // ✅ 2) solo cuando llegue EXACTAMENTE a 5
    if (m_preguntasRespondidas == PREGUNTAS_HISTORIA_RONDA) {
        bool sinErrores = !m_huboErrorEnRonda;

        // avisar al SceneController si se ganó o no el corazón
        emit rondaHistoriaTerminada(sinErrores);
        mostrarResultadoFinal(sinErrores);
        // reiniciar para la siguiente ronda
        m_preguntasRespondidas = 0;
        m_huboErrorEnRonda = false;
        // si quisieras, aquí podrías también resetear m_creditosFuego
        // m_creditosFuego = 0;

        qDebug() << "[historia] FIN RONDA (5 preg). sinErrores =" << sinErrores;
    }
}

void mapa_historia::intentarApagarFuego(const QString& nombreFuego)
{
    // ¿tenemos créditos para apagar?
    if (m_creditosFuego <= 0) {
        qDebug() << "[historia] No tienes fuegos disponibles para apagar";
        return;
    }

    int idx = m_fuegoIndexPorNombre.value(nombreFuego, -1);
    if (idx < 0 || idx >= m_fuegos.size()) {
        qWarning() << "[historia] Nombre de fuego desconocido:" << nombreFuego;
        return;
    }

    FuegoAnimado* item = dynamic_cast<FuegoAnimado*>(m_fuegos[idx]);

    if (!item) {
        qDebug() << "[historia] fuego ya estaba apagado:" << nombreFuego;
        return;
    }

    // detener animación
    item->detener();

    // quitar sprite
    if (item->scene()) {
        removeItem(item);
    }
    delete item;
    m_fuegos[idx] = nullptr;

    // 🔹 quitar también la zona interactiva de este fuego
    eliminarObjetoInteractivo(nombreFuego);

    m_creditosFuego--;
    qDebug() << "[historia] fuego apagado:" << nombreFuego
             << "restantes disponibles =" << m_creditosFuego;
}

void mapa_historia::mostrarResultadoFinal(bool gano)
{
    // Elimina cartel anterior si existía
    if (m_resultadoItem) {
        if (m_resultadoItem->scene())
            removeItem(m_resultadoItem);
        delete m_resultadoItem;
        m_resultadoItem = nullptr;
    }

    // Rutas de tus imágenes (cámbialas por las tuyas reales)
    QString ruta = gano
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/GANO.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/PERDIO.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[historia] No se pudo cargar imagen de resultado:" << ruta;
        return;
    }

    // Crear item
    m_resultadoItem = addPixmap(px);
    m_resultadoItem->setZValue(1000);  // bien por encima de todo
    m_resultadoItem->setScale(0.8);    // ajusta si es muy grande o pequeña

    // Centrarla en la escena
    QRectF sr = sceneRect();
    QRectF br = m_resultadoItem->boundingRect();
    qreal x = sr.center().x() - br.width()  * m_resultadoItem->scale() / 2.0;
    qreal y = sr.center().y() - br.height() * m_resultadoItem->scale() / 2.0;
    m_resultadoItem->setPos(428, 100);

    // Opcional: ocultar el cartel después de unos segundos
    QTimer::singleShot(4000, this, [this]() {
        if (!m_resultadoItem) return;
        if (m_resultadoItem->scene())
            removeItem(m_resultadoItem);
        delete m_resultadoItem;
        m_resultadoItem = nullptr;
    });

    agregarObjetoInteractivo(QRectF(42,534,50,50),"Salida_Historia");
}




