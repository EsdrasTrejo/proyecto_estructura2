#include "mapa_ciencia.h"
#include <QPen>
#include <QDebug>
#include <qgraphicsitem.h>
#include <qgraphicsview.h>
#include"npc.h"

mapa_ciencia::mapa_ciencia(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("ciencia");
    // 1. fondo base (cámbialo cuando tengas el definitivo)
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/puedeser.png");

    // 2. registra spawns
    // desde la ruleta, por ejemplo, que aparezca en el pasillo de abajo
    m_spawns.insert("desde_ruleta", QPointF(82, 520));
    m_spawns.insert("inicio",       QPointF(200, 520));

    const qreal W = sceneRect().width();
    const qreal H = sceneRect().height();

    // 3. límites básicos (para que no se salga)
    agregarColision(QRectF(0, 0, W, 40));          // arriba
    agregarColision(QRectF(0, H - 40, W, 40));     // abajo
    agregarColision(QRectF(0, 0, 40, H));          // izquierda
    agregarColision(QRectF(W - 40, 0, 40, H));     // derecha

    // 4. puerta de salida (para volver a la ruleta)
    QRectF puertaSalida(40, 500, 55, 50);
    agregarObjetoInteractivo(puertaSalida, "puerta_salida_ciencia");



    QRectF caldero(586, 512, 55, 50);
    agregarObjetoInteractivo(caldero,"caldero");
    for (int i = 1; i <= 13; ++i) {
        QPixmap px(QString("C:/Users/Usuario/Desktop/posibles escenarios/Explosion/explosion_%1.png").arg(i));
        if (!px.isNull())
            m_framesExplosion.append(px);
    }
    // Debug opcional:

    agregarColision(QRectF(40, 574, 1200, 55));
     agregarColision(QRectF(40, 458, 1200, 55));
    //Posicion actual -> x: 586  y: 512 x:82 y:502
     QPixmap caldera("C:/Users/Usuario/Desktop/posibles escenarios/CALDERO.png");
     if (caldera.isNull()) {
         qWarning() << " No se pudo cargar la imagen del caldero.";
     } else {
         m_calderoItem = addPixmap(caldera);     // ← ahora sí usamos el miembro
         m_calderoItem->setZValue(90);
         m_calderoItem->setPos(586, 512);
         m_calderoItem->setScale(0.5);
     }
    // 5. zona central donde luego pondremos mesas / aparatos / reactivos
    // (esto es solo para que veas algo en el mapa)


     auto* curador = new Npc(this);
     curador->setNombre("cientifico");
     curador->setPos(436, 512);      // posición inicial (ajústala a tu mapa)
     curador->setRadioInteraccion(80);

     // Frames idle (como Personaje): curador_abajo_1..4.png
     QVector<QPixmap> idleAbajo;
     for (int i = 1; i <= 7; ++i)
         idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/NpcCiencia/movmiento/Movimiento_%1.png").arg(i)));
     curador->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 140);
     curador->setAnimIdleActiva(true);

     // Diálogo “manual” que se verá cuando tú le hables con E
     curador->setDialogo({
         "Hola AJAJAJAJ",
         "Bienvenido a la sala de la ciencia",
         "Mi nombre es Cornelius",
         "esta es la prueba de la ciencia",
         "como puedes ver hay 1 caldera",
         "en ella hay frascos con ciertos..",
         "Elementos quimicos con etiquetas ",
         "Elegi ciertas preguntas ",
         "en las etiquetas estan las respuesta",
         "escoge las correctas y el compuesto ",
         "seguira estable, pero si te equivocas",
         "tendras 5 segundos para alejarte porque",
         "puede que explote no lo se ",
         "si fallas te hiras de aqui sin nada",
         "si logras estabilizarla te dare un corazon",
         "suerte y larga vida a la ciencia"
     });

     addItem(curador);
     QPixmap icono("C:/Users/Usuario/Desktop/posibles escenarios/Dungeon Door.png");
     if (!icono.isNull()) {
         auto* door = addPixmap(icono);
         door->setZValue(90);
         door->setPos(40, 510);
         door->setScale(0.5);
     }

}


void mapa_ciencia::mostrarFeedbackCiencia(bool correcto)
{
    // Borra feedback anterior si existía
    if (m_feedbackItemCiencia) {
        if (m_feedbackItemCiencia->scene())
            removeItem(m_feedbackItemCiencia);
        delete m_feedbackItemCiencia;
        m_feedbackItemCiencia = nullptr;
    }

    QString ruta = correcto
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/correctoxd.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/incorrectoxdd.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[ciencia] No se pudo cargar imagen de feedback:" << ruta;
        return;
    }

    auto* item = addPixmap(px);
    item->setZValue(1000);

    QRectF sr = sceneRect();
    item->setPos(sr.center().x() - px.width()  / 2,
                 sr.center().y() - px.height() / 2 - 80);  // un poco más arriba

    m_feedbackItemCiencia = item;

    // Que desaparezca solo después de 1.5 s
    QTimer::singleShot(1500, this, [this]() {
        if (m_feedbackItemCiencia) {
            if (m_feedbackItemCiencia->scene())
                removeItem(m_feedbackItemCiencia);
            delete m_feedbackItemCiencia;
            m_feedbackItemCiencia = nullptr;
        }
    });
}

void mapa_ciencia::mostrarResultadoCiencia(bool gano)
{
    // Borrar resultado anterior si lo hubiera
    if (m_resultadoItemCiencia) {
        if (m_resultadoItemCiencia->scene())
            removeItem(m_resultadoItemCiencia);
        delete m_resultadoItemCiencia;
        m_resultadoItemCiencia = nullptr;
    }

    QString ruta = gano
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/GANO.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/PERDIO.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[ciencia] No se pudo cargar imagen de resultado:" << ruta;
        return;
    }

    auto* item = addPixmap(px);
    item->setZValue(2000);

    QRectF sr = sceneRect();
    item->setPos(sr.center().x() - px.width()  / 2,
                 sr.center().y() - px.height() / 2);

    m_resultadoItemCiencia = item;

    // Si quieres que desaparezca después y/o cambie de mapa, puedes poner un QTimer aquí
}

void mapa_ciencia::mostrarPreguntaConFrascos(const Preguntas::Pregunta& p)
{

    if (m_procesandoRespuesta) return;
    preguntaActual = p;
    if (m_preguntasRespondidas >= PREGUNTAS_CIENCIA_RONDA) {
        qDebug() << "[mapa_ciencia] Ya se respondieron las 5 de esta ronda.";
        return;
    }
    QPixmap frascoImg("C:/Users/Usuario/Desktop/posibles escenarios/Frasco.png");
    if (frascoImg.isNull()) {
        qWarning() << "No se pudo cargar la imagen del frasco.";
        return;
    }

    // Coordenadas base
    QPointF base(300, 350);  // un poco arriba del caldero
    qreal separacion = 180;
    qreal escala = 0.4;

    // Fondo y texto de pregunta
    QFont f;
    f.setPointSize(10);
    f.setBold(true);

    auto* bg = addRect(QRectF(220, 250, 800, 60),
                       QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 160)));
    bg->setZValue(190);
    uiPreguntaItems << bg;

    auto* txt = addText(p.enunciado, f);
    txt->setDefaultTextColor(QColor(255, 255, 180));
    txt->setZValue(200);
    txt->setPos(240, 260);
    uiPreguntaItems << txt;

    // Crear frascos con opciones
    QFont fOpcion;
    fOpcion.setPointSize(8);
    fOpcion.setBold(true);

    for (int i = 0; i < p.opciones.size(); ++i) {
        auto* frasco = new DiscoOpcionItem(i, frascoImg);
        frasco->setScale(escala);
        frasco->setPos(base.x() + i * separacion, base.y());
        addItem(frasco);
        frascosActuales.append(frasco);

        connect(frasco, &DiscoOpcionItem::discoClickeado,
                this, &mapa_ciencia::validarRespuestaFrasco);

        auto* lbl = addText(p.opciones[i], fOpcion);
        lbl->setDefaultTextColor(Qt::white);
        lbl->setZValue(200);

        QRectF br = lbl->boundingRect();
        const qreal cx = frasco->sceneBoundingRect().center().x();
        const qreal y = base.y() - br.height() - 6;
        lbl->setPos(cx - br.width() / 2.0, y);

        auto* bgLbl = addRect(QRectF(lbl->pos(), br.size()),
                              QPen(Qt::NoPen),
                              QBrush(QColor(0, 0, 0, 160)));
        bgLbl->setZValue(195);

        uiPreguntaItems << bgLbl << lbl;
    }
}
void mapa_ciencia::validarRespuestaFrasco(int indiceElegido)
{
    if (m_procesandoRespuesta) return;
    m_procesandoRespuesta = true;

    const bool correcto = Preguntas::esCorrecta(preguntaActual, indiceElegido);

    // si se equivocó en alguna de las 5, lo marcamos
    if (!correcto) {
        m_huboErrorEnRonda = true;
    }

    // 🔹 Mostrar imagen de feedback (Correcto / Incorrecto)
    mostrarFeedbackCiencia(correcto);

    // Deshabilitar frascos mientras tanto
    for (auto* d : frascosActuales) {
        if (!d) continue;
        d->setAcceptedMouseButtons(Qt::NoButton);
        d->setEnabled(false);
    }

    // limpiar UI (frascos + textos) de forma diferida
    QTimer::singleShot(0, this, [this]() {
        for (auto* d : frascosActuales) {
            if (!d) continue;
            if (d->scene()) d->scene()->removeItem(d);
            d->deleteLater();
        }
        frascosActuales.clear();

        for (auto* ui : uiPreguntaItems) {
            if (!ui) continue;
            if (ui->scene()) ui->scene()->removeItem(ui);
            delete ui;
        }
        uiPreguntaItems.clear();

        m_procesandoRespuesta = false;
    });

    // ✅ importante: ya respondió 1 de las 5
    m_preguntasRespondidas++;
    qDebug() << "[ciencia] preguntas respondidas =" << m_preguntasRespondidas
             << "huboError=" << m_huboErrorEnRonda;

    // ⬇️ si todavía NO llegamos a las 5, aquí paramos.
    if (m_preguntasRespondidas < PREGUNTAS_CIENCIA_RONDA) {
        return;
    }

    // ⬇️ si LLEGAMOS a las 5, ahora sí decidimos qué pasa
    bool sinErrores = !m_huboErrorEnRonda;

    // Mostrar imagen de GANASTE / PERDISTE
    mostrarResultadoCiencia(sinErrores);

    if (sinErrores) {
        // 5/5 bien → avisar que ganó corazón
        emit rondaCienciaTerminada(true);
    } else {
        // hubo un error en alguna → explota
        QTimer::singleShot(5000, this, [this]() {
            if (m_calderoItem && !m_framesExplosion.isEmpty()) {
                QTimer* anim = new QTimer(this);
                int frame = 0;
                QPointF posOriginal = m_calderoItem->pos();

                connect(anim, &QTimer::timeout, this, [this, anim, frame, posOriginal]() mutable {
                    if (frame < m_framesExplosion.size() && m_calderoItem) {
                        m_calderoItem->setPixmap(m_framesExplosion[frame]);
                        m_calderoItem->setPos(posOriginal.x(), posOriginal.y() - 50);
                        ++frame;
                    } else {
                        anim->stop();
                        anim->deleteLater();

                        if (m_calderoItem)
                            m_calderoItem->setPos(posOriginal);

                        if (m_calderoItem && m_calderoItem->scene())
                            removeItem(m_calderoItem);
                        delete m_calderoItem;
                        m_calderoItem = nullptr;

                        qDebug() << " Caldero explotó y se elevó visualmente en Y.";
                    }
                });
                anim->start(200);
            }
        });
    }

    // ⚠️ IMPORTANTE: reiniciar la ronda para la próxima vez
    m_preguntasRespondidas = 0;
    m_huboErrorEnRonda     = false;
}



