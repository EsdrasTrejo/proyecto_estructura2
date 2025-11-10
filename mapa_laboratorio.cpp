#include "mapa_laboratorio.h"
#include "npc.h"
#include <QGraphicsTextItem>
#include <QFont>
#include <QTimer>
#include <QPen>
#include <QDebug>
#include <QGraphicsPixmapItem>

mapa_laboratorio::mapa_laboratorio(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("laboratorio");
    // 1) Fondo del laboratorio (cámbialo por la imagen final)
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/prueba21.png");

    const qreal W = sceneRect().width();
    const qreal H = sceneRect().height();

    // 2) Spawns (desde la ruleta o desde otro mapa, y uno genérico "inicio")
    QMap<QString, QPointF> spawns;
    spawns.insert("desde_eleccion", QPointF(80, 540));   // por ejemplo, desde mapa_eleccion
    spawns.insert("inicio",         QPointF(200, 520));

    // 3) Límites básicos para que no se salga del mapa
    agregarColision(QRectF(0, 0, W, 40));          // arriba
    agregarColision(QRectF(0, H - 40, W, 40));     // abajo
    agregarColision(QRectF(0, 0, 40, H));          // izquierda
    agregarColision(QRectF(W - 40, 0, 40, H));     // derecha

    // 4) Puerta de salida (para volver a ruleta o mapa_eleccion)
    //     ajusta tamaño y posición al lugar donde estará la puerta
    QRectF puertaSalida(40, 654, 50, 50);
    agregarObjetoInteractivo(puertaSalida, "puerta_salida_laboratorio");
    addRect(puertaSalida, QPen(Qt::yellow)); // debug

    agregarObjetoInteractivo(QRectF(230,636,50,50),"maquina1");
    addRect(QRectF(230,636,50,50));

    agregarObjetoInteractivo(QRectF(356,636,50,50),"maquina2");
    addRect(QRectF(356,636,50,50));

    agregarObjetoInteractivo(QRectF(464,636,50,50),"maquina3");
    addRect(QRectF(464,636,50,50));

    agregarObjetoInteractivo(QRectF(573,636,50,50),"maquina4");
    addRect(QRectF(573,636,50,50));

    agregarObjetoInteractivo(QRectF(674,636,50,50),"maquina5");
    addRect(QRectF(674,636,50,50));

    addRect(QRectF(40,588,1000,50));
    agregarColision(QRectF(40,588,1000,50));







    // 8) NPC guía del laboratorio
    auto* cientifico = new Npc(this);
    cientifico->setNombre("Doc. Final");
    cientifico->setPos(144, 654);
    cientifico->setRadioInteraccion(80);

    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 7; ++i) {
        idleAbajo.append(QPixmap(
            QString("C:/Users/Usuario/Desktop/posibles escenarios/renesito/Movimiento/rene_%1.png")
                .arg(i)
            ));
    }
    cientifico->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 160);
    cientifico->setAnimIdleActiva(true);

    cientifico->setDialogo({
        "Llegaste al laboratorio final.",
        "Aquí pondremos a prueba todo lo que aprendiste en las otras salas.",
        "Interactúa con el reactor y el panel de control para iniciar el juego final.",
        "Prepárate, esta será tu última prueba."
    });

    addItem(cientifico);

    qDebug() << "[mapa_laboratorio] Mapa cargado correctamente.";
}
void mapa_laboratorio::mostrarFeedbackLab(bool correcto)
{
    // Si ya había un cartel, lo quitamos primero
    if (m_feedbackItemLab) {
        if (m_feedbackItemLab->scene())
            removeItem(m_feedbackItemLab);
        delete m_feedbackItemLab;
        m_feedbackItemLab= nullptr;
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
    m_feedbackItemLab = addPixmap(px);
    m_feedbackItemLab->setZValue(900);
    m_feedbackItemLab->setScale(0.6);   // ajusta si es muy grande/pequeña

    // Posicionarlo (por ejemplo, arriba centrado)
    QRectF sr = sceneRect();
    QRectF br = m_feedbackItemLab->boundingRect();
    qreal x = sr.center().x() - br.width()  * m_feedbackItemLab->scale() / 2.0;
    qreal y = 40;   // un poco desde arriba
    m_feedbackItemLab->setPos(x, y);

    // Hacer que desaparezca después de 1.5 segundos
    QTimer::singleShot(1500, this, [this]() {
        if (!m_feedbackItemLab) return;
        if (m_feedbackItemLab->scene())
            removeItem(m_feedbackItemLab);
        delete m_feedbackItemLab;
        m_feedbackItemLab = nullptr;
    });
}


void mapa_laboratorio::mostrarPreguntaLab(const Preguntas::Pregunta& p)
{
    // Si ya estamos procesando (evitar superposición)
    if (m_procesandoRespuestaLab) return;

    m_preguntaActual = p;

    // 🔹 Limpiamos cualquier UI previa
    for (auto* it : m_uiLab) {
        if (!it) continue;
        if (it->scene()) removeItem(it);
        delete it;
    }
    m_uiLab.clear();

    for (auto* op : m_opcionesLab) {
        if (!op) continue;
        if (op->scene()) removeItem(op);
        op->deleteLater();
    }
    m_opcionesLab.clear();

    // --- Banner de la pregunta ---
    QFont fPregunta;
    fPregunta.setPointSize(11);
    fPregunta.setBold(true);

    QRectF box(200, 100, 750, 70);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0,0,0,180)));
    bg->setZValue(190);
    m_uiLab << bg;

    auto* txt = addText(p.enunciado, fPregunta);
    txt->setDefaultTextColor(QColor(255, 230, 140));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiLab << txt;

    // --- Opciones como imágenes (como en otros mapas) ---
    QPixmap imgOpcion("C:/Users/Usuario/Desktop/posibles escenarios/holaaa.png");
    if (imgOpcion.isNull()) {
        qWarning() << "[lab] No se pudo cargar DISCO.png para opciones";
        return;
    }

    QPointF base(250, 230);   // posición base
    qreal   separacion = 180;
    qreal   escala     = 0.5;

    QFont fOp;
    fOp.setPointSize(8);
    fOp.setBold(true);

    for (int i = 0; i < p.opciones.size(); ++i) {
        auto* op = new DiscoOpcionItem(i, imgOpcion);
        op->setScale(escala);
        op->setPos(base.x() + i * separacion, base.y());
        addItem(op);
        m_opcionesLab.append(op);

        connect(op, &DiscoOpcionItem::discoClickeado,
                this, &mapa_laboratorio::validarRespuestaLab);

        // Texto encima del disco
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

        m_uiLab << bgLbl << lbl;
    }
}

void mapa_laboratorio::validarRespuestaLab(int indiceElegido)
{
    if (m_procesandoRespuestaLab) return;
    m_procesandoRespuestaLab = true;

    bool correcto = Preguntas::esCorrecta(m_preguntaActual, indiceElegido);

    // Si se equivoca aunque sea una vez → marcamos error global del laboratorio
    if (!correcto) {
        m_huboErrorEnLaboratorio = true;
    }

    // Mensaje de feedback
     mostrarFeedbackLab(correcto);

    // Deshabilitar opciones para que no haga más clics
    for (auto* op : m_opcionesLab) {
        if (!op) continue;
        op->setAcceptedMouseButtons(Qt::NoButton);
        op->setEnabled(false);
    }

    // Limpiar UI (opciones + textos) de forma diferida
    QTimer::singleShot(0, this, [this]() {
        for (auto* op : m_opcionesLab) {
            if (!op) continue;
            if (op->scene()) op->scene()->removeItem(op);
            op->deleteLater();
        }
        m_opcionesLab.clear();

        for (auto* ui : m_uiLab) {
            if (!ui) continue;
            if (ui->scene()) ui->scene()->removeItem(ui);
            delete ui;
        }
        m_uiLab.clear();

        m_procesandoRespuestaLab = false;
    });

    // Quitar mensaje al rato


    // Contador de preguntas de laboratorio
    m_preguntasRespondidasLab++;
    qDebug() << "[lab] respondidas:" << m_preguntasRespondidasLab
             << "huboError=" << m_huboErrorEnLaboratorio;

    // Si llega a las 5 → se terminó el juego final
    if (m_preguntasRespondidasLab >= PREGUNTAS_LAB_RONDA) {
        bool sinErrores = !m_huboErrorEnLaboratorio;

        emit rondaLaboratorioTerminada(sinErrores);

        // Reiniciar por si quieres rejugar después
        m_preguntasRespondidasLab = 0;
        m_huboErrorEnLaboratorio  = false;
    }
}
