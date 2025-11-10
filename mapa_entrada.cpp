#include "mapa_entrada.h"
#include <qgraphicsitem.h>
#include "npc.h"


mapa_entrada::mapa_entrada(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("entrada");
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/5c8287bd74ce09d9ae4d0fa28933a7d1.png");

    // Zonas de colisión (ajústalas tú a ojo
    agregarColision(QRectF(0, 0, 1200, 600)); // parte superior del fondo
    agregarColision(QRectF(0, 680, 1200, 50)); // parte inferior (fuera del camino)
    agregarColision(QRectF(0, 0, 50, 700)); // borde izquierdo
    agregarColision(QRectF(1150, 0, 50, 700)); // borde derecho
    agregarObjetoInteractivo(QRectF(1100, 580, 100, 120), "puerta_iglesia");
    QPixmap icono("C:/Users/Usuario/Desktop/posibles escenarios/ayudante/movimiento/0.png");
    if (!icono.isNull()) {
        auto* door = addPixmap(icono);
        door->setZValue(90);
        door->setPos(610, 600);
        door->setScale(0.5);
    }

    agregarObjetoInteractivo(QRectF(610,600,50,50),"videointro");
    Npc* npc1 = new Npc;
    npc1->setNombre("Guardia del castillo");

    // Posición del NPC dentro del mapa (ajústala)
    npc1->setPos(610, 600); // y=508 para que esté sobre el camino

    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i)
        idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/npcRuleta_%1.png").arg(i)));
    npc1->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 150);
    npc1->setAnimIdleActiva(true);
    addItem(npc1);
    // (Opcional para debug visual: dibuja el área verde)
   // addRect(QRectF(1100, 580, 100, 120), QPen(Qt::green));
}
