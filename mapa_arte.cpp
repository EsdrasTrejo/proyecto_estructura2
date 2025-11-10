#include "mapa_arte.h"
#include <QPen>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QDebug>
#include "npcmovil.h"   // subclase que camina tras hablar
#include "npc.h"
#include <QPen>
#include "preguntas.h"
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>
#include <qgraphicsview.h>


mapa_arte::mapa_arte(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("entrada");
    // ⚠️ Cambia a .qrc si puedes: setFondo(":/fondos/arte.jpg");
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/prueba1.png");

    const qreal W = sceneRect().width();
    const qreal H = sceneRect().height();

    // Spawns (entrada/salida)
    definirSpawn("desde_ruleta", QPointF(96, 574));   // donde aparecerás al entrar desde la ruleta
    definirSpawn("inicio",       QPointF(680, 520));   // por si lo usas como inicio directo

    // Bordes rápidos (ajusta si tu fondo tiene paredes reales)
    agregarColision(QRectF(0, 0, W, 40));              // arriba
    agregarColision(QRectF(0, H-40, W, 40));          // abajo
    agregarColision(QRectF(0, 0, 40, H));             // izquierda
    agregarColision(QRectF(W-40, 0, 40, H));

    QPixmap icono("C:/Users/Usuario/Desktop/posibles escenarios/Dungeon Door.png");
    if (!icono.isNull()) {
        auto* door = addPixmap(icono);
        door->setZValue(90);
        door->setPos(50, 570);
        door->setScale(0.5);
    }

    QRectF puertaSalida(QRectF(50, 570, 50, 55));     // ajusta coords/tamaño
    agregarObjetoInteractivo(puertaSalida, "puerta_salida_arte");
    // Debug opcional para ver el área:

    //preguntas 1

    agregarColision(QRectF(60, 476, 1200, 95));
    agregarColision(QRectF(60, 656, 1200, 95));


    QPixmap rep1("C:/Users/Usuario/Desktop/posibles escenarios/rep_musica.png");
    if (rep1.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* repitem1 = addPixmap(rep1);
        repitem1->setZValue(90);  // encima del fondo
        repitem1->setPos(200, 579); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        repitem1->setScale(0.5);
    }
    QPixmap rep2("C:/Users/Usuario/Desktop/posibles escenarios/rep_musica.png");
    if (rep2.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* repitem2 = addPixmap(rep2);
        repitem2->setZValue(90);  // encima del fondo
        repitem2->setPos(400, 579); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        repitem2->setScale(0.5);
    }
    QPixmap rep3("C:/Users/Usuario/Desktop/posibles escenarios/rep_musica.png");
    if (rep3.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* repitem3 = addPixmap(rep3);
        repitem3->setZValue(90);  // encima del fondo
        repitem3->setPos(600, 579); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        repitem3->setScale(0.5);
    }
    QPixmap rep4("C:/Users/Usuario/Desktop/posibles escenarios/rep_musica.png");
    if (rep4.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* repitem4 = addPixmap(rep4);
        repitem4->setZValue(90);  // encima del fondo
        repitem4->setPos(800,579); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        repitem4->setScale(0.5);
    }
    QPixmap rep5("C:/Users/Usuario/Desktop/posibles escenarios/rep_musica.png");
    if (rep5.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* repitem5 = addPixmap(rep5);
        repitem5->setZValue(90);  // encima del fondo
        repitem5->setPos(1000, 579); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        repitem5->setScale(0.5);
    }
    struct Z { QString nombre; QRectF r; };
    const QVector<Z> zonas = {
        {"arte_slot_1", QRectF(200, 579, 50, 55)},
        {"arte_slot_2", QRectF(400, 579, 50, 55)},
        {"arte_slot_3", QRectF(600, 579, 50, 55)},
        {"arte_slot_4", QRectF(800, 579, 50, 55)},
        {"arte_slot_5", QRectF(1000, 579, 50, 55)}
    };

    for (const auto& z : zonas) {
        agregarObjetoInteractivo(z.r, z.nombre);
        zonasPorNombre.insert(z.nombre, z.r);
        // Debug opcional:
        // addRect(z.r, QPen(Qt::cyan));
    }



    auto* curador = new Npc(this);
    curador->setNombre("Artista");
    curador->setPos(130, 574);      // posición inicial (ajústala a tu mapa)
    curador->setRadioInteraccion(80);

    // Frames idle (como Personaje): curador_abajo_1..4.png
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i)
        idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/NpcArte/movimiento/movimiento_%0.png").arg(i)));
    curador->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 140);
    curador->setAnimIdleActiva(true);

    // Diálogo “manual” que se verá cuando tú le hables con E
    curador->setDialogo({
        "Hola",
        "Bienvenido a la cueva del arte",
        "Mi nombre es Sir Conejus Malus",
        "esta es la prueba del arte",
        "como puedes ver hay 5 reproductores",
        "en cada uno hay una pregunta, tambien",
        "hay discos con respuestas ",
        "tendras que eligir el disco correcto",
        "si aciertas las 5 preguntas",
        "tendras un corazon",
        "si fallas el reproductor sonara ",
        "lo cual significa que te equivocaste",
        "y no tendras ningun corazon de mi parte",
        "suerte y larga vida al arte"
    });

    addItem(curador);
    m_audio  = new QAudioOutput(this);
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audio);

    // volumen 0.0–1.0 (ajústalo a gusto)
    m_audio->setVolume(0.7);
    m_timerShake = new QTimer(this);
    m_timerShake->setInterval(16); // ≈ 60 fps
    connect(m_timerShake, &QTimer::timeout, this, [this]() {
        if (auto v = views().isEmpty() ? nullptr : views().first()) {
            // Pequeño desplazamiento aleatorio ±4 px
            const qreal dx = (rand() % 9 - 4);
            const qreal dy = (rand() % 9 - 4);
            v->centerOn(m_centroOriginal + QPointF(dx, dy));
        }
    });
}

void mapa_arte::mostrarResultadoArte(bool gano)
{
    // ⚠️ Cambia estas rutas a las tuyas reales
    QString ruta = gano
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/GANO.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/PERDIO.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[arte] No se pudo cargar imagen de resultado:" << ruta;
        return;
    }

    auto* item = addPixmap(px);
    item->setZValue(2000);   // por encima de todo

    QRectF sr = sceneRect();
    item->setPos(sr.center().x() - px.width()  / 2,
                 sr.center().y() - px.height() / 2);

    // Opcional: quitarla después de 3 segundos
    QTimer::singleShot(3000, this, [this, item]() {
        if (item->scene()) removeItem(item);
        delete item;
    });
}
void mapa_arte::mostrarFeedbackRespuesta(bool correcto)
{
    // ⚠️ pon tus propias imágenes de “correcto” y “incorrecto”
    QString ruta = correcto
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/correctoxd.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/incorrectoxdd.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[arte] No se pudo cargar imagen de feedback:" << ruta;
        return;
    }

    auto* item = addPixmap(px);
    item->setZValue(1500);

    // Lo colocamos un poco más arriba del centro
    QRectF sr = sceneRect();
    item->setPos(sr.center().x() - px.width()  / 2,
                 sr.center().y() - px.height() / 2 - 100);

    // quitar después de 1.5 s (igual que el texto que tenías)
    QTimer::singleShot(1500, this, [this, item]() {
        if (item->scene()) removeItem(item);
        delete item;
    });
}


void mapa_arte::mostrarImagenesObjeto(const QString& nombre, int cantidad, const QString& rutaImagen)
{

    // Si no quieres que se repita la misma acción al tocar varias veces:
    if (yaMostrado.contains(nombre)) {
        qDebug() << "[mapa_arte] Ya se mostraron imágenes para" << nombre;
        return;
    }

    if (!zonasPorNombre.contains(nombre)) {
        qWarning() << "[mapa_arte] Objeto no encontrado:" << nombre;
        return;
    }

    const QRectF zona = zonasPorNombre.value(nombre);
    const QString ruta = !rutaImagen.isEmpty()
                             ? rutaImagen
                             : "C:/Users/Usuario/Desktop/posibles escenarios/rep_musica.png"; // default

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "No se pudo cargar la imagen:" << ruta;
        return;
    }

    // Distribuir 4 copias en una cuadrícula 2x2 justo encima del rect
    // (puedes cambiar esta disposición a horizontal si prefieres)
    const int n = qMax(1, cantidad);
    const int cols = 2;
    const int rows = (n + cols - 1) / cols;

    const qreal margenX = 6;
    const qreal margenY = 6;
    const qreal escala = 0.4; // ajusta tamaño visual

    // Punto base: arriba-centro del rect del objeto
    const qreal baseX = zona.center().x();
    const qreal baseY = zona.top() - 10; // un poco encima

    for (int i = 0; i < n; ++i) {
        int fila = i / cols;
        int col  = i % cols;

        auto* it = addPixmap(px);
        it->setScale(escala);
        it->setZValue(95);

        // tamaño escalado (para espaciar)
        const qreal w = px.width()  * escala;
        const qreal h = px.height() * escala;

        // offset para cuadrícula 2x2 centrada
        const qreal totalW = cols * w + (cols - 1) * margenX;
        const qreal totalH = rows * h + (rows - 1) * margenY;

        const qreal x0 = baseX - totalW / 2.0;
        const qreal y0 = baseY - totalH;

        const qreal x = x0 + col * (w + margenX);
        const qreal y = y0 + fila * (h + margenY);

        it->setPos(x, y);
    }

    yaMostrado.insert(nombre); // marca como ya hecho (quita esta línea si quieres que se repita)
}
void mapa_arte::mostrarPreguntaConDiscos(const Preguntas::Pregunta& p)
{

    // 1) Guardar pregunta actual
    preguntaActual = p;

    // 2) Imagen del disco
    QPixmap discoImg("C:/Users/Usuario/Desktop/posibles escenarios/DISCO.png");
    if (discoImg.isNull()) {
        qWarning() << "No se pudo cargar la imagen del disco.";
        return;
    }

    // 3) Colocar todo MÁS ARRIBA
    //    - Banner de la pregunta más arriba
    //    - Discos un poco más arriba que antes
    const QPointF base(150, 290);  // antes 579 → lo subimos
    const qreal   separacion = 200;
    const qreal   escalaDisco = 0.5;

    // 4) Banner de pregunta (fondo + texto centrado)
    QFont fPregunta;
    fPregunta.setPointSize(12);
    fPregunta.setBold(true);

    // fondo semitransparente
    QRectF box(180, 430, 840, 56);   // x, y, w, h  (ajusta a gusto)
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0,0,0,180)));
    bg->setZValue(190);
    uiPreguntaItems << bg;

    // texto
    auto* txt = addText(p.enunciado, fPregunta);
    txt->setDefaultTextColor(QColor(255, 230, 140)); // doradito para resaltar
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);             // para que haga wrap bonito
    txt->setPos(box.left() + 10, box.top() + 10);
    uiPreguntaItems << txt;

    // 5) Crear discos y rótulos de opciones sobre cada disco
    QFont fOpcion;
    fOpcion.setPointSize(8);
    fOpcion.setBold(true);

    for (int i = 0; i < p.opciones.size(); ++i) {
        // disco
        auto* disco = new DiscoOpcionItem(i, discoImg);
        disco->setScale(escalaDisco);
        disco->setPos(base.x() + i * separacion, base.y());
        addItem(disco);
        discosActuales.append(disco);

        connect(disco, &DiscoOpcionItem::discoClickeado,
                this, &mapa_arte::validarRespuestaDisco);

        // rótulo (texto) encima del disco
        auto* lbl = addText(p.opciones[i], fOpcion);
        lbl->setDefaultTextColor(Qt::white);
        lbl->setZValue(200);

        // calcular tamaño y posicionar centrado respecto al disco
        QRectF br = lbl->boundingRect();
        const qreal cx = disco->sceneBoundingRect().center().x();
        const qreal y  = base.y() - br.height() - 8;      // 8px de margen sobre el disco
        lbl->setPos(cx - br.width() / 2.0, y);

        // fondito detrás del texto para que resalte
        auto* bgLbl = addRect(QRectF(lbl->pos(), br.size()),
                              QPen(Qt::NoPen),
                              QBrush(QColor(0, 0, 0, 160)));
        bgLbl->setZValue(195);   // debajo del texto, encima de todo lo demás

        // asegurar orden (fondo debajo del text)
        lbl->setZValue(200);

        // guardar para limpiar luego
        uiPreguntaItems << bgLbl << lbl;
    }
}

void mapa_arte::validarRespuestaDisco(int indiceElegido)
{
    if (m_procesandoRespuesta) return;
    m_procesandoRespuesta = true;

    // 🔹 Si es la PRIMERA pregunta de la ronda, limpiamos errores
    if (m_preguntasRespondidasArte == 0) {
        m_huboErrorEnRonda = false;
    }

    bool correcto = Preguntas::esCorrecta(preguntaActual, indiceElegido);

    if (!correcto) {
        m_huboErrorEnRonda = true;

        // tu sonido + shake aquí…
        const QUrl fuente = QUrl::fromLocalFile(
            "C:/Users/Usuario/Music/audiojuego.wav"
            );
        m_player->stop();
        m_player->setSource(fuente);
        m_player->play();

        if (!views().isEmpty()) {
            auto* v = views().first();
            m_centroOriginal = v->mapToScene(v->viewport()->rect().center());
            m_timerShake->start();
        }

        QTimer::singleShot(9500, this, [this]() {
            if (m_player)     m_player->stop();
            if (m_timerShake) m_timerShake->stop();
            if (!views().isEmpty())
                views().first()->centerOn(m_centroOriginal);
        });
    }

    // ⭐ Feedback imagen Correcto / Incorrecto
    mostrarFeedbackRespuesta(correcto);

    // 🔒 Deshabilitar discos
    for (auto* d : discosActuales) {
        if (!d) continue;
        d->setAcceptedMouseButtons(Qt::NoButton);
        d->setEnabled(false);
    }

    // 🧹 Limpieza diferida
    QTimer::singleShot(0, this, [this]() {
        for (auto* d : discosActuales) {
            if (!d) continue;
            if (d->scene()) d->scene()->removeItem(d);
            d->deleteLater();
        }
        discosActuales.clear();

        for (auto* it : uiPreguntaItems) {
            if (!it) continue;
            if (it->scene()) it->scene()->removeItem(it);
            delete it;
        }
        uiPreguntaItems.clear();

        m_procesandoRespuesta = false;
    });

    // 🔢 Aumentar contador de preguntas de la ronda
    m_preguntasRespondidasArte++;
    qDebug() << "[arte] respondidas:" << m_preguntasRespondidasArte
             << "huboErrorEnRonda =" << m_huboErrorEnRonda;

    // ✅ Si llegamos a las 5 preguntas de la ronda:
    if (m_preguntasRespondidasArte >= PREGUNTAS_PARA_CORAZON) {
        bool sinErrores = !m_huboErrorEnRonda;

        mostrarResultadoArte(sinErrores);
        emit rondaArteTerminada(sinErrores);

        // reiniciar para siguiente ronda
        m_preguntasRespondidasArte = 0;
        m_huboErrorEnRonda        = false;
    }
}










