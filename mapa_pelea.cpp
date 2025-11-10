#include "mapa_pelea.h"
#include <QDebug>
#include <QPen>
#include <qaudiooutput.h>
#include "mapa.h"

mapa_pelea::mapa_pelea(Usuario* usuario,BandoDialog::Resultado bandoJugador, QObject *parent)
    : Mapa(parent),
    m_bandoJugador(bandoJugador)
{
    setIdMapa("pelea");
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/mapa_eleccion bando.png");

    //const qreal W = sceneRect().width();
    //const qreal H = sceneRect().height();
    QMap<QString, QPointF> spawns;
    spawns.insert("desde_ruleta", QPointF(58, 540));
    spawns.insert("inicio",       QPointF(200, 520));

    //agregarColision(QRectF(0, 0, W, 40));
    //agregarColision(QRectF(0, H - 40, W, 40));
    //agregarColision(QRectF(0, 0, 40, H));
    //agregarColision(QRectF(W - 40, 0, 40, H));

    // Puerta salida pelea (por si quieres volver a otro mapa)
    agregarObjetoInteractivo(QRectF(40, 500, 120, 80), "puerta_salida_pelea");
    agregarObjetoInteractivo(QRectF(1000,530,120,80),"entrar_clases");
    addRect(QRect(10,0,30,1000));
    agregarColision(QRect(10,0,30,1000));
    agregarColision(QRectF(40,482,1100,30));
    agregarColision(QRectF(1120,0,30,1000));
    agregarColision(QRectF(40,608,1000,10));
     addRect(QRectF(40,608,1000,10));

    // === Crear enemigo principal, configurado según el bando del jugador ===
    auto* enemigo = new NpcEnemigo(this);
    enemigo->setPos(652, 554);
    enemigo->setRadioInteraccion(120);

    enemigo->configurarContraBando(m_bandoJugador);   // 👈 AQUÍ LA MAGIA

    addItem(enemigo);
    enemigos.append(enemigo);
    m_enemigoPrincipal = enemigo;
    QPixmap vidajugador("C:/Users/Usuario/Desktop/posibles escenarios/vidajugador2.png");
    if (vidajugador.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(vidajugador);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(80,0); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    QPixmap vidaenemigo("C:/Users/Usuario/Desktop/posibles escenarios/vidaenemigo2.png");
    if (vidaenemigo.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(vidaenemigo);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(850,0); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }
    QPixmap ROTULO1("C:/Users/Usuario/Desktop/posibles escenarios/segun.png");
    if (ROTULO1.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* Item = addPixmap(ROTULO1);
        Item->setZValue(90);  // encima del fondo
        Item->setPos(940,410); // posición (x, y) en el mapa — ajústala a tu puerta
        Item->setScale(0.5);
    }



    qDebug() << "[mapa_pelea] creado. bandoJugador =" << m_bandoJugador;
    QRectF zonaEnemigo(620, 520, 120, 80);    // ajusta a tu gusto
    agregarObjetoInteractivo(zonaEnemigo, "enemigo_pelea_1");
    m_audioVictoria  = new QAudioOutput(this);
    m_playerVictoria = new QMediaPlayer(this);
    m_playerVictoria->setAudioOutput(m_audioVictoria);
    m_audioVictoria->setVolume(0.8);   // ajusta volumen 0.0–1.0

}
void mapa_pelea::mostrarFeedbackPelea(bool correcto)
{
    // Si ya había un cartel, lo quitamos primero
    if (m_feedbackItemPelea) {
        if (m_feedbackItemPelea->scene())
            removeItem(m_feedbackItemPelea);
        delete m_feedbackItemPelea;
        m_feedbackItemPelea = nullptr;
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
    m_feedbackItemPelea = addPixmap(px);
    m_feedbackItemPelea->setZValue(900);
    m_feedbackItemPelea->setScale(0.6);   // ajusta si es muy grande/pequeña

    // Posicionarlo (por ejemplo, arriba centrado)
    QRectF sr = sceneRect();
    QRectF br = m_feedbackItemPelea->boundingRect();
    qreal x = sr.center().x() - br.width()  * m_feedbackItemPelea->scale() / 2.0;
    qreal y = 40;   // un poco desde arriba
    m_feedbackItemPelea->setPos(x, y);

    // Hacer que desaparezca después de 1.5 segundos
    QTimer::singleShot(1500, this, [this]() {
        if (!m_feedbackItemPelea) return;
        if (m_feedbackItemPelea->scene())
            removeItem(m_feedbackItemPelea);
        delete m_feedbackItemPelea;
        m_feedbackItemPelea = nullptr;
    });
}


void mapa_pelea::iniciarPelea(NpcEnemigo* enemigo, Preguntas* banco)
{
    if (!enemigo || !banco) {
        qWarning() << "[mapa_pelea] iniciarPelea: puntero nulo (enemigo o banco)";
        return;
    }

    m_enemigoPrincipal = enemigo;
    m_banco            = banco;   // ✅ AHORA SÍ GUARDAMOS EL BANCO

    // reset de estado
    m_turnoActual  = 0;
    m_turnoJugador = true;

    limpiarUIBatalla();

    qDebug() << "[mapa_pelea] iniciarPelea -> mostrando turno jugador";
    mostrarTurnoJugador();
}

void mapa_pelea::mostrarTurnoJugador()
{
    if (!m_banco) return;

    // Obtener una pregunta de tipo PELEA
    if (!m_banco->tomarAleatoria(Preguntas::Pelea, m_preguntaActual, false)) {
        qWarning() << "[pelea] No hay más preguntas de tipo PELEA";
        return;
    }

    limpiarUIBatalla();
    m_turnoJugador = true;

    // --- Banner de pregunta ---
    QFont fPregunta;
    fPregunta.setPointSize(11);
    fPregunta.setBold(true);

    QRectF box(200, 100, 850, 70);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 180)));
    bg->setZValue(190);
    m_uiPregunta << bg;

    auto* txt = addText(m_preguntaActual.enunciado, fPregunta);
    txt->setDefaultTextColor(QColor(255, 230, 140));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiPregunta << txt;

    // --- Opciones (4 imágenes) ---
    QPixmap imgOpcion("C:/Users/Usuario/Desktop/posibles escenarios/ESPADA.png");
    if (imgOpcion.isNull()) {
        qWarning() << "[pelea] No se pudo cargar imagen para opciones";
        return;
    }

    QPointF base(250, 230);   // posición base (cambia a gusto)
    qreal   separacion = 180;
    qreal   escala     = 0.5;

    QFont fOp;
    fOp.setPointSize(8);
    fOp.setBold(true);

    for (int i = 0; i < m_preguntaActual.opciones.size(); ++i) {
        auto* op = new DiscoOpcionItem(i, imgOpcion);
        op->setScale(escala);
        op->setPos(base.x() + i * separacion, base.y());
        addItem(op);
        m_opciones.append(op);

        connect(op, &DiscoOpcionItem::discoClickeado,
                this, &mapa_pelea::onOpcionJugadorClickeada);

        // texto de la opción
        auto* lbl = addText(m_preguntaActual.opciones[i], fOp);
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

        m_uiPregunta << bgLbl << lbl;
    }
}

void mapa_pelea::animarDerrotaJugador()
{
    if (!m_pj) return;

    // ya no va a caminar más
    m_pj->pausarAnimacion();
    m_pj->setAtacando(true);

    QVector<QPixmap> frames;
    QString basePath;

    // ⚠️ Cambia estas rutas a tus sprites reales de MUERTE
    if (m_bandoJugador == BandoDialog::Bando1) {
        // jugador rojo
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/danorojo_%1.png";
    } else if (m_bandoJugador == BandoDialog::Bando2) {
        // jugador blanco
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/danoblaco_%1.png";
    } else {
        basePath = "C:/Users/Usuario/Desktop/Sprite/pelea/muerte_neutro_%1.png";
    }

    // número de frames de la animación de muerte
    const int numFrames = 10; // ajusta al número real
    for (int i = 1; i <= numFrames; ++i) {
        QPixmap px(basePath.arg(i));
        if (!px.isNull())
            frames.append(px);
    }

    if (frames.isEmpty()) {
        qWarning() << "[mapa_pelea] No se pudieron cargar frames de muerte del jugador";
        return;
    }

    auto* timer = new QTimer(this);
    int* index = new int(0);

    connect(timer, &QTimer::timeout, this, [this, timer, index, frames]() mutable {
        if (*index >= frames.size()) {
            timer->stop();
            timer->deleteLater();
            delete index;

            if (m_pj) {
                // se queda en el último frame (muerto)
                m_pj->setAtacando(false);
                // NO reanudamos animación normal
            }
            return;
        }

        if (m_pj)
            m_pj->setPixmap(frames[*index]);
        ++(*index);
    });

    timer->start(90); // velocidad de la animación
}
void mapa_pelea::animarDerrotaEnemigo()
{
    if (!m_enemigoPrincipal) return;

    m_enemigoPrincipal->setAnimIdleActiva(false);

    QVector<QPixmap> frames;
    QString basePath;

    // Si el jugador es Bando1, el enemigo es Bando2 y viceversa
    if (m_bandoJugador == BandoDialog::Bando1) {
        // enemigo blanco
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/danoblaco_%1.png";
    } else if (m_bandoJugador == BandoDialog::Bando2) {
        // enemigo rojo
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/danorojo_%1.png";
    } else {
        basePath = "C:/Users/Usuario/Desktop/Sprite/pelea/muerte_enemigo_neutro_%1.png";
    }

    const int numFrames = 10; // ajusta al número real
    for (int i = 1; i <= numFrames; ++i) {
        QPixmap px(basePath.arg(i));
        if (!px.isNull())
            frames.append(px);
    }

    if (frames.isEmpty()) {
        qWarning() << "[mapa_pelea] No se pudieron cargar frames de muerte del enemigo";
        m_enemigoPrincipal->setAnimIdleActiva(true);
        return;
    }

    auto* timer = new QTimer(this);
    int* index = new int(0);

    connect(timer, &QTimer::timeout, this, [this, timer, index, frames]() mutable {
        if (*index >= frames.size()) {
            timer->stop();
            timer->deleteLater();
            delete index;

            if (m_enemigoPrincipal) {
                // se queda en último frame (muerto)
                m_enemigoPrincipal->setAnimIdleActiva(false);
            }
            return;
        }

        if (m_enemigoPrincipal)
            m_enemigoPrincipal->setPixmap(frames[*index]);
        ++(*index);
    });

    timer->start(90);
}


void mapa_pelea::onOpcionJugadorClickeada(int indice)
{
    if (!m_turnoJugador) return;

    // deshabilitar opciones…
    for (auto* op : m_opciones) {
        if (!op) continue;
        op->setAcceptedMouseButtons(Qt::NoButton);
        op->setEnabled(false);
    }

    bool correcto = Preguntas::esCorrecta(m_preguntaActual, indice);

    if (correcto) {
        animarAtaqueJugador();
        if (m_enemigoPrincipal)
            m_enemigoPrincipal->recibirGolpe();
    }


     mostrarFeedbackPelea(correcto);

    // Aumentamos turno (cuenta tanto el jugador como el NPC)
    m_turnoActual++;

    // 👉 Primero, ver si ya se terminó por HP o por turnos
    bool finPorTurnos = (m_turnoActual >= TURNOS_TOTALES);
    if (evaluarEstadoPelea(finPorTurnos)) {
        // La pelea ya terminó, no seguir
        return;
    }

    // Si no terminó, sigue el turno del NPC
    QTimer::singleShot(1500, this, [this]() {
        ejecutarTurnoNpc();
    });
}

void mapa_pelea::ejecutarTurnoNpc()
{
    if (!m_banco) {
        qWarning() << "[pelea] ejecutarTurnoNpc: m_banco es nulo";
        return;
    }

    if (m_preguntaActual.opciones.isEmpty()) {
        qWarning() << "[pelea] ejecutarTurnoNpc: m_preguntaActual está vacío";
        return;
    }

    limpiarUIBatalla();
    m_turnoJugador = false;

    // --- Banner de pregunta (misma que el jugador) ---
    QFont fPregunta;
    fPregunta.setPointSize(11);
    fPregunta.setBold(true);

    QRectF box(200, 100, 850, 70);
    auto* bg = addRect(box, QPen(Qt::NoPen), QBrush(QColor(0, 0, 0, 180)));
    bg->setZValue(190);
    m_uiPregunta << bg;

    auto* txt = addText(m_preguntaActual.enunciado, fPregunta);
    txt->setDefaultTextColor(QColor(255, 230, 140));
    txt->setZValue(200);
    txt->setTextWidth(box.width() - 20);
    txt->setPos(box.left() + 10, box.top() + 10);
    m_uiPregunta << txt;

    // --- Opciones ---
    QPixmap imgOpcion("C:/Users/Usuario/Desktop/posibles escenarios/ESPADA.png");
    if (imgOpcion.isNull()) {
        qWarning() << "[pelea] No se pudo cargar imagen para opciones (NPC)";
        return;
    }

    QPointF base(250, 230);
    qreal   separacion = 180;
    qreal   escala     = 0.5;

    QFont fOp;
    fOp.setPointSize(8);
    fOp.setBold(true);

    m_opciones.clear();

    for (int i = 0; i < m_preguntaActual.opciones.size(); ++i) {
        auto* op = new DiscoOpcionItem(i, imgOpcion);
        op->setScale(escala);
        op->setPos(base.x() + i * separacion, base.y());
        op->setAcceptedMouseButtons(Qt::NoButton); // el jugador no puede clicar
        addItem(op);
        m_opciones.append(op);

        auto* lbl = addText(m_preguntaActual.opciones[i], fOp);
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

        m_uiPregunta << bgLbl << lbl;
    }

    // --- Elección del NPC con probabilidad ---
    int numOpciones = m_preguntaActual.opciones.size();
    int eleccionNpc = 0;

    double r = QRandomGenerator::global()->generateDouble();
    double probAcierto = 0.7;   // 70% de acierto

    if (r < probAcierto) {
        eleccionNpc = m_preguntaActual.correcta;
    } else {
        QVector<int> indicesIncorrectos;
        for (int i = 0; i < numOpciones; ++i) {
            if (i != m_preguntaActual.correcta)
                indicesIncorrectos.append(i);
        }
        if (!indicesIncorrectos.isEmpty()) {
            int idxRand = QRandomGenerator::global()->bounded(indicesIncorrectos.size());
            eleccionNpc = indicesIncorrectos[idxRand];
        } else {
            eleccionNpc = m_preguntaActual.correcta;
        }
    }

    // marco la opción elegida
    if (eleccionNpc >= 0 && eleccionNpc < m_opciones.size()) {
        QRectF r = m_opciones[eleccionNpc]->sceneBoundingRect().adjusted(-4, -4, 4, 4);
        m_resaltadoNpc = addRect(r, QPen(Qt::yellow, 3));
        m_resaltadoNpc->setZValue(250);
    }

    bool correcto = (eleccionNpc == m_preguntaActual.correcta);
    if (correcto) {
        animarAtaqueNpc();
        if (m_pj) m_pj->recibirDanio();
    }

    QGraphicsTextItem* msg = addText(correcto ? "✅ NPC ACERTÓ" : "❌ NPC FALLÓ");
    msg->setDefaultTextColor(correcto ? Qt::green : Qt::red);
    msg->setZValue(300);
    msg->setPos(520, 180);

    QTimer::singleShot(2000, this, [this, msg]() {
        if (msg->scene()) removeItem(msg);
        delete msg;

        if (m_resaltadoNpc) {
            removeItem(m_resaltadoNpc);
            delete m_resaltadoNpc;
            m_resaltadoNpc = nullptr;
        }

        m_turnoActual++;
        bool finPorTurnos = (m_turnoActual >= TURNOS_TOTALES);
        if (evaluarEstadoPelea(finPorTurnos)) {
            return;    // pelea ya terminó
        }

        mostrarTurnoJugador();   // siguiente ronda para el jugador
    });
}


void mapa_pelea::animarAtaqueJugador()
{
    if (!m_pj) return;

    // Marcar que está en ataque
    m_pj->setAtacando(true);
    m_pj->pausarAnimacion();   // pausa caminar

    QVector<QPixmap> frames;
    QString basePath;

    if (m_bandoJugador == BandoDialog::Bando1) {
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/AtaqueEmDerecha_%1.png";
    } else if (m_bandoJugador == BandoDialog::Bando2) {
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/AtaqueDerblanco_%1.png";
    } else {
        basePath = "C:/Users/Usuario/Desktop/Sprite/pelea/ataque_neutro_%1.png";
    }

    // 13 frames, como pusiste
    for (int i = 1; i <= 13; ++i) {
        QPixmap px(basePath.arg(i));
        if (!px.isNull())
            frames.append(px);
    }

    if (frames.isEmpty()) {
        qWarning() << "[mapa_pelea] No se pudieron cargar frames de ataque del jugador";
        m_pj->setAtacando(false);
        m_pj->reanudarAnimacion();
        return;
    }

    auto* timer = new QTimer(this);
    int* index = new int(0);

    connect(timer, &QTimer::timeout, this, [this, timer, index, frames]() mutable {
        if (*index >= frames.size()) {
            timer->stop();
            timer->deleteLater();
            delete index;

            if (m_pj) {
                m_pj->setAtacando(false);
                m_pj->reanudarAnimacion();
                // opcional: aquí podrías restaurar sprite idle según direcciónActual
            }
            return;
        }

        if (m_pj)
            m_pj->setPixmap(frames[*index]);
        ++(*index);
    });

    timer->start(80); // velocidad de la animación
}


void mapa_pelea::animarAtaqueNpc()
{
    if (!m_enemigoPrincipal) return;

    // Pausar idle del NPC
    m_enemigoPrincipal->setAnimIdleActiva(false);

    QVector<QPixmap> frames;
    QString basePath;

    if (m_bandoJugador == BandoDialog::Bando1) {
        // enemigo es bando 2
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/AtaqueIzqblanco_%1.png";
    } else if (m_bandoJugador == BandoDialog::Bando2) {
        // enemigo es bando 1
        basePath = "C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/AtaqueEmIzquierda_%1.png";
    } else {
        basePath = "C:/Users/Usuario/Desktop/Sprite/pelea/ataque_enemigo_neutro_%1.png";
    }

    for (int i = 1; i <= 13; ++i) {
        QPixmap px(basePath.arg(i));
        if (!px.isNull())
            frames.append(px);
    }

    if (frames.isEmpty()) {
        qWarning() << "[mapa_pelea] No se pudieron cargar frames de ataque del enemigo";
        m_enemigoPrincipal->setAnimIdleActiva(true);
        return;
    }

    auto* timer = new QTimer(this);
    int* index = new int(0);

    connect(timer, &QTimer::timeout, this, [this, timer, index, frames]() mutable {
        if (*index >= frames.size()) {
            timer->stop();
            timer->deleteLater();
            delete index;

            if (m_enemigoPrincipal)
                m_enemigoPrincipal->setAnimIdleActiva(true); // volver a idle
            return;
        }

        if (m_enemigoPrincipal)
            m_enemigoPrincipal->setPixmap(frames[*index]);
        ++(*index);
    });

    timer->start(80);
}
void mapa_pelea::reproducirMusicaFinal(bool ganoJugador)
{
    if (!m_playerVictoria) {
        qWarning() << "[pelea] m_playerVictoria es nullptr";
        return;
    }

    // 1) Decidimos de qué bando debe ser la música
    BandoDialog::Resultado bandoMusica = BandoDialog::Ninguno;

    if (ganoJugador) {
        // Si ganó el jugador, suena SU bando
        bandoMusica = m_bandoJugador;
    } else {
        // Si ganó el NPC, suena el bando del enemigo
        if (m_enemigoPrincipal) {
            bandoMusica = m_enemigoPrincipal->bandoEnemigo();
        } else {
            // fallback por si acaso
            if (m_bandoJugador == BandoDialog::Bando1)
                bandoMusica = BandoDialog::Bando2;
            else if (m_bandoJugador == BandoDialog::Bando2)
                bandoMusica = BandoDialog::Bando1;
        }
    }

    if (bandoMusica == BandoDialog::Ninguno) {
        qWarning() << "[pelea] bandoMusica == Ninguno. No se reproduce música.";
        return;
    }

    // 2) Elegir ruta según el bando que va a sonar
    QString rutaAudio;

    if (bandoMusica == BandoDialog::Bando1) {
        // Música asociada al bando 1
        rutaAudio = "C:/Users/Usuario/Music/bando1xd.mp3";
    } else if (bandoMusica == BandoDialog::Bando2) {
        // Música asociada al bando 2
        rutaAudio = "C:/Users/Usuario/Music/bando2xd.mp3";
    }

    qDebug() << "[pelea] Reproduciendo música final. ganoJugador=" << ganoJugador
             << "bandoMusica=" << bandoMusica
             << "ruta=" << rutaAudio;

    QUrl url = QUrl::fromLocalFile(rutaAudio);
    m_playerVictoria->stop();
    m_playerVictoria->setSource(url);
    m_playerVictoria->play();

    // Cortar a los 10 s
    QTimer::singleShot(10000, this, [this]() {
        if (m_playerVictoria) {
            qDebug() << "[pelea] Deteniendo música final tras 10 s";
            m_playerVictoria->stop();
        }
    });
}



bool mapa_pelea::evaluarEstadoPelea(bool finPorTurnos)
{
    int hpJugador = m_pj ? m_pj->corazones() : 0;
    int hpEnemigo = m_enemigoPrincipal ? m_enemigoPrincipal->m_vidas : 0;

    qDebug() << "[pelea] evaluarEstadoPelea -> HP jugador:" << hpJugador
             << "HP enemigo:" << hpEnemigo
             << "finPorTurnos:" << finPorTurnos;

    bool peleaTerminadaa = false;
    bool ganoJugador    = false;
    bool empate         = false;

    // 1) Fin inmediato si alguien llega a 0
    if (hpJugador <= 0 && hpEnemigo <= 0) {
        peleaTerminadaa = true;
        empate = true;
    } else if (hpEnemigo <= 0) {
        peleaTerminadaa = true;
        ganoJugador    = true;

    } else if (hpJugador <= 0) {
        peleaTerminadaa = true;
        ganoJugador    = false;
    }

    // 2) Si no terminó por HP, pero llegamos al tope de turnos:
    if (!peleaTerminadaa && finPorTurnos) {
        if (hpJugador > hpEnemigo) {
            peleaTerminadaa = true;
            ganoJugador    = true;
            if(m_usuario){
                m_usuario->agregarLogro("Un verdadero guerrero");
                m_usuario->sumarPuntos(100);
            }

        } else if (hpJugador < hpEnemigo) {
            peleaTerminadaa = true;
            ganoJugador    = false;
        } else {
            peleaTerminadaa = true;
            empate = true;
        }
    }

    if (!peleaTerminadaa)
        return false;  // seguimos peleando

    // Limpiar interfaz de batalla
    limpiarUIBatalla();

    if (empate) {
        // Si querés tratar el empate como derrota o como nada, lo decides aquí.
        // Por ahora solo mostramos un texto simple:
        QGraphicsTextItem* msg = addText("EMPATE");
        msg->setDefaultTextColor(Qt::yellow);
        msg->setZValue(1000);
        msg->setPos(sceneRect().center().x() - 50, sceneRect().center().y() - 20);
        // podrías emitir peleaTerminada(false) o no emitir nada
        emit peleaTerminada(false);
        return true;
    }
    if (ganoJugador) {
        animarDerrotaEnemigo();
    } else {
        animarDerrotaJugador();
    }


    // Mostrar imagen de GANASTE / PERDISTE
    reproducirMusicaFinal(ganoJugador);
    mostrarResultadoPelea(ganoJugador);
    emit peleaTerminada(ganoJugador);

    return true;
}
void mapa_pelea::mostrarResultadoPelea(bool ganoJugador)
{
    QString ruta = ganoJugador
                       ? "C:/Users/Usuario/Desktop/posibles escenarios/GANO.png"
                       : "C:/Users/Usuario/Desktop/posibles escenarios/PERDIO.png";

    QPixmap px(ruta);
    if (px.isNull()) {
        qWarning() << "[pelea] No se pudo cargar imagen de resultado:" << ruta;
        return;
    }

    auto* item = addPixmap(px);
    item->setZValue(2000);

    QRectF sr = sceneRect();
    item->setPos(sr.center().x() - px.width() / 2,
                 sr.center().y() - px.height() / 2);

    // Opcional: quitarla o cambiar de mapa después de 3 segundos
    // QTimer::singleShot(3000, this, [this, item]() {
    //     if (item->scene()) removeItem(item);
    //     delete item;
    //     // aquí podrías emitir una señal o cambiar de mapa
    // });
}




void mapa_pelea::limpiarUIBatalla()
{
    // opciones
    for (auto* op : m_opciones) {
        if (!op) continue;
        if (op->scene()) op->scene()->removeItem(op);
        op->deleteLater();
    }
    m_opciones.clear();

    // textos / fondos
    for (auto* it : m_uiPregunta) {
        if (!it) continue;
        if (it->scene()) it->scene()->removeItem(it);
        delete it;
    }
    m_uiPregunta.clear();

    if (m_resaltadoNpc) {
        if (m_resaltadoNpc->scene()) removeItem(m_resaltadoNpc);
        delete m_resaltadoNpc;
        m_resaltadoNpc = nullptr;
    }
}




//enemigo->setPos(652, 534);
//spawns.insert("desde_ruleta", QPointF(58, 540));

