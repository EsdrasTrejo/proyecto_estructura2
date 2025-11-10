#include "mapa_ruleta.h"
#include <QPen>
#include "npc.h"
#include <QGraphicsPixmapItem>
#include <QDebug>
#include "ruletaitem.h"

mapa_ruleta::mapa_ruleta(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("ruleta");
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/cuarto puertas_n.png");

    // Spawn al entrar desde la iglesia
    definirSpawn("desde_puerta_iglesia", QPointF(46, 508));

    // === Límites de movimiento deseados ===
    const qreal LIM_X_MIN = 46.0;
    const qreal LIM_X_MAX = 1144.0;
    const qreal LIM_Y_MIN = 508.0; // no puede subir más arriba de 508

    const qreal W = sceneRect().width();
    const qreal H = sceneRect().height();

    // Bloquea todo lo que esté por encima de y=508
    agregarColision(QRectF(0, 0, W, LIM_Y_MIN));

    // Bloquea todo lo que esté a la izquierda de x=46
    agregarColision(QRectF(0, 0, LIM_X_MIN, H));

    // Bloquea todo lo que esté a la derecha de x=1144
    agregarColision(QRectF(LIM_X_MAX, 0, W - LIM_X_MAX, H));

    // (Opcional) pequeña banda inferior para que no salga del fondo:
     agregarColision(QRectF(0, H - 195, W, 40));

    // Objeto interactivo (puerta de salida) en la ruleta
    agregarObjetoInteractivo(QRectF(60, 600, 120, 80), "puerta_salida");
     agregarObjetoInteractivo(QRectF(305, 508, 60, 50), "ruleta_ui");
    // addRect(QRectF(305, 508, 60, 50), QPen(Qt::green));

    // Debug visual (zona de interacción visible en verde)
   // addRect(QRectF(305, 508, 60, 50), QPen(Qt::green));
    // Línea superior de límite (en rojo, opcional para ver el “508”)
    //addLine(0, LIM_Y_MIN, W, LIM_Y_MIN, QPen(Qt::red));

    // === Crear un NPC ===
    Npc* npc1 = new Npc;
    npc1->setNombre("Guardia del castillo");

    // Posición del NPC dentro del mapa (ajústala)
    npc1->setPos(150, 508); // y=508 para que esté sobre el camino

    // Diálogo del NPCd
    npc1->setDialogo({
        "Alto ahí, viajero.",
        "Bienvenido al origen del saber.",
        "Mi nombre es maximus el guardian de la ruleta",
        "Mi mision es guiarte en el inicio de tu batalla",
        "Aqui conseguiras tus puntos de vida",
        "le daras a la ruleta y entraras a la puerta indicada",
        "segun el resultado de la ruleta la puerta se abrira",
        "una vez alli jugaras por conseguir vida para tu batalla",
        "como vez son 4 puertas por en de 4 vidas",
        "suerte guerrero la necesitaras",
        "ahora dale a la ruleta"

    });

    //"C:/Users/Usuario/Desktop/posibles escenarios/CANDADO.png"
    //509,669,838,988

    QPixmap candadoPx("C:/Users/Usuario/Desktop/posibles escenarios/CANDADO.png");
    if (candadoPx.isNull()) {
        qWarning() << "No se pudo cargar la imagen del candado.";
    }
    const QPointF posCandados[4] = {
        {509, 460},  // candado1 (Ciencia)
        {669, 470},  // candado2 (Arte)
        {838, 470},  // candado3 (Politica)
        {988, 470}   // candado4 (Historia)
    };

    for (int i = 0; i < 4; ++i) {
        if (!candadoPx.isNull()) {
            m_candados[i] = addPixmap(candadoPx);
            m_candados[i]->setZValue(50);
            m_candados[i]->setPos(posCandados[i]);
        }
    }

    // (Opcional) radio de interacción (distancia desde la que se puede hablar)
    npc1->setRadioInteraccion(80);

    // (Opcional) animación simple "idle"
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i)
        idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/npcRuleta_%1.png").arg(i)));
    npc1->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 150);
    npc1->setAnimIdleActiva(true);

    // Finalmente, añadirlo a la escena (mapa)
    addItem(npc1);
    m_ruleta = new RuletaItem();
    // Carga frames: ruleta_1..4 (cambia a :/sprites/ruleta_%1.png si usas .qrc)
    m_ruleta->setFrames("C:/Users/Usuario/Desktop/posibles escenarios/RULETAAA_%1.png", 4, 120);
    // Posición (centro de la ruleta) — ajústala donde quieras verla en el mapa
    m_ruleta->setPos(612, 260);
    addItem(m_ruleta);
    m_ruleta->setZValue(40);
    m_ruleta->setVisible(false); // opcional: que aparezca solo cuando se active

    // Conectar ganador → ocultar candado
    connect(m_ruleta, &RuletaItem::winnerDecided, this,
            [this](int frameIndex, const QString& categoria){
                ocultarCandado(frameIndex);
                activarPuerta(frameIndex);
                qDebug() << "Ganador:" << categoria << "(frame" << frameIndex+1 << ")";
                // opcional: esconder la ruleta tras decidir
                m_ruleta->setVisible(false);
            });
   /*
    QGraphicsTextItem* textoPuerta1 = addText("Puerta Ciencia");
    QFont font;
    font.setPointSize(10);
    font.setBold(true);
    textoPuerta1->setFont(font);
    textoPuerta1->setDefaultTextColor(Qt::white);
    textoPuerta1->setZValue(100); // encima de todo
    textoPuerta1->setPos(500, 400);
    QGraphicsTextItem* textoPuerta2 = addText("Puerta Arte");
    textoPuerta2->setFont(font);
    textoPuerta2->setDefaultTextColor(Qt::white);
    textoPuerta2->setZValue(100);
    textoPuerta2->setPos(667, 400);
    QGraphicsTextItem* textoPuerta3 = addText("Puerta Politica");
    textoPuerta3->setFont(font);
    textoPuerta3->setDefaultTextColor(Qt::white);
    textoPuerta3->setZValue(100);
    textoPuerta3->setPos(830, 400);
    QGraphicsTextItem* textoPuerta4 = addText("Puerta Historia");
    textoPuerta4->setFont(font);
    textoPuerta4->setDefaultTextColor(Qt::white);
    textoPuerta4->setZValue(100);
    textoPuerta4->setPos(975, 400);
*/
    QPixmap cartel("C:/Users/Usuario/Desktop/posibles escenarios/Puerta Arte.png");
    if (cartel.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* cartelItem = addPixmap(cartel);
        cartelItem->setZValue(90);  // encima del fondo
        cartelItem->setPos(654, 410); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        cartelItem->setScale(0.5);
    }
    QPixmap cartel2("C:/Users/Usuario/Desktop/posibles escenarios/componentes juegos/Puerta Ciencia.png");
    if (cartel2.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* cartelItem2 = addPixmap(cartel2);
        cartelItem2->setZValue(90);  // encima del fondo
        cartelItem2->setPos(494, 410); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        cartelItem2->setScale(0.5);
    }
    QPixmap cartel3("C:/Users/Usuario/Desktop/posibles escenarios/Puerta Historia.png");
    if (cartel3.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* cartelItem3 = addPixmap(cartel3);
        cartelItem3->setZValue(90);  // encima del fondo
        cartelItem3->setPos(974, 410); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        cartelItem3->setScale(0.5);
    }
    QPixmap cartel4("C:/Users/Usuario/Desktop/posibles escenarios/Puerta Politica.png");
    if (cartel4.isNull()) {
        qWarning() << " No se pudo cargar cartel_puerta.png";
    } else {
        QGraphicsPixmapItem* cartelItem4 = addPixmap(cartel4);
        cartelItem4->setZValue(90);  // encima del fondo
        cartelItem4->setPos(828, 410); // posición (x, y) en el mapa — ajústala a tu puerta

        // Si querés escalar la imagen (por ejemplo, hacerla más chica)
        cartelItem4->setScale(0.5);
    }
    definirSpawn("desde_arte", QPointF(664, 508));
    definirSpawn("desde_ciencia", QPointF(500, 508));
    definirSpawn("desde_politica",QPointF(800,508));
    definirSpawn("desde_historia",QPointF(950,508));
     QRectF zonaSalida(1118, 508, 50, 50);
     agregarObjetoInteractivo(zonaSalida, "salida_mapa_ruleta");
}

void mapa_ruleta::ocultarCandado(int idx0based)
{
    if (idx0based < 0 || idx0based >= 4) return;
    if (m_candados[idx0based]) {
        removeItem(m_candados[idx0based]);
        delete m_candados[idx0based];
        m_candados[idx0based] = nullptr;
    }
}
void mapa_ruleta::activarPuerta(int idx0based)
{
    // Evita duplicar si ya se activó
    if (m_puertasActivas.contains(idx0based)) return;

    switch (idx0based) {
    case 1: { // ARTE (índice 1). Coordenadas dadas: (654, 410)
        // Ajusta el tamaño según tu puerta; puedes empezar con 120x80 como en otros
        QRectF zonaArte(654, 500, 110, 80);

        agregarObjetoInteractivo(zonaArte, "puerta_arte");
        // Debug (opcional)
        // addRect(zonaArte, QPen(Qt::cyan));
        m_puertasActivas.insert(1);
        break;
    }case 0: { // ARTE (índice 1). Coordenadas dadas: (654, 410)
        // Ajusta el tamaño según tu puerta; puedes empezar con 120x80 como en otros
        QRectF zonaCiencia(494, 500, 110, 80);
        agregarObjetoInteractivo(zonaCiencia, "puerta_ciencia");
        // Debug (opcional)
        // addRect(zonaArte, QPen(Qt::cyan));
        m_puertasActivas.insert(0);
        break;
    }case 2: { // ARTE (índice 1). Coordenadas dadas: (654, 410)
        // Ajusta el tamaño según tu puerta; puedes empezar con 120x80 como en otros
        QRectF zonaPolitica(828, 500, 110, 80);
        agregarObjetoInteractivo(zonaPolitica, "puerta_politica");
        // Debug (opcional)
        // addRect(zonaArte, QPen(Qt::cyan));
        m_puertasActivas.insert(2);
        break;
    }case 3: { // ARTE (índice 1). Coordenadas dadas: (654, 410)
        // Ajusta el tamaño según tu puerta; puedes empezar con 120x80 como en otros
        QRectF zonaHistoria(974, 500, 110, 80);
        agregarObjetoInteractivo(zonaHistoria, "puerta_historia");
        // Debug (opcional)
        // addRect(zonaArte, QPen(Qt::cyan));
        m_puertasActivas.insert(3);
        break;
    }
    }
}

void mapa_ruleta::toggleRuleta()
{
    if (!m_ruleta) return;
    if (!m_ruleta->isVisible()) m_ruleta->setVisible(true);

    // Ejecuta una ronda automática de ~1.8 a 2.5 segundos y decide ganador al terminar
    m_ruleta->playAutoRound(1800, 2500);
}

void mapa_ruleta::activarSalidaFinal()
{
    if (m_salidaActiva)
        return;

    m_salidaActiva = true;

    // Coordenadas de la salida (ajústalas a donde tengas la puerta o el portal)
    QRectF zonaSalida(1118, 508, 50, 50);
   agregarObjetoInteractivo(zonaSalida, "salida_mapa_ruleta");
    // debug opcional:
     addRect(zonaSalida, QPen(Qt::yellow));

    qDebug() << "[ruleta] Salida final activada";
}

