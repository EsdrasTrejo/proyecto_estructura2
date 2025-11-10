#include "mapa_discurso.h"
#include "npc.h"
#include <QPen>
#include <QDebug>

mapa_discurso::mapa_discurso(QObject *parent)
    : Mapa(parent)
{
     setIdMapa("discurso");
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/mapa_discurso.png");

    // desde política, por ejemplo
    m_spawns.insert("desde_politica", QPointF(884, 534));
    m_spawns.insert("inicio", QPointF(200, 520));

    const qreal W = sceneRect().width();
    const qreal H = sceneRect().height();

    // bordes rápidos
    agregarColision(QRectF(0, 0, W, 40));
    agregarColision(QRectF(0, H-40, W, 40));
    agregarColision(QRectF(0, 0, 40, H));
    agregarColision(QRectF(W-40, 0, 40, H));

    // objeto interactivo: aquí se escuchan los aplausos / abucheos
    QRectF podio(824, 534, 50, 50);
    agregarObjetoInteractivo(podio, "podio_discurso");
    // addRect(podio, QPen(Qt::green)); // debug

    // puerta de salida (volver a ruleta)
    QRectF puertaSalida(912, 534, 50, 50);
    agregarObjetoInteractivo(puertaSalida, "puerta_salida_discurso");


    auto* cronista = new Npc(this);
    cronista->setNombre("Cronista");
    cronista->setPos(824, 534);
    cronista->setRadioInteraccion(80);

    // animación idle sencillita (si no tenés sprites, esto quedará vacío pero no rompe)
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 7; ++i) {
        idleAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/NpcPolitica/Movimiento/Movimiento_%1.png").arg(i)));
    }
    cronista->setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 160);
    cronista->setAnimIdleActiva(true);

    addItem(cronista);
}
