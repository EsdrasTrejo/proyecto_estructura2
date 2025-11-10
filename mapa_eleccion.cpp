#include "mapa_eleccion.h"
#include <QDebug>

mapa_eleccion::mapa_eleccion(QObject *parent)
    : Mapa(parent)
{
    setIdMapa("eleccion");
    setFondo("C:/Users/Usuario/Desktop/posibles escenarios/puertaslabaula.png");

    // 📍 defines las posiciones de spawn
     QMap<QString, QPointF> spawns;
    spawns.insert("desde_lobby", QPointF(60, 540));
    spawns.insert("inicio", QPointF(200, 520));
    addRect(QRectF(100, 0, 60, 1000), QPen(Qt::green));
    agregarColision(QRectF(100, 0, 60, 1000));
    agregarColision(QRectF(100,530,1000,30));


    // 🚪 ejemplo de salida o entrada
    agregarObjetoInteractivo(QRectF(510, 564, 60, 50), "mapa_aula");
    agregarObjetoInteractivo(QRectF(940, 564, 60, 50), "mapa_Lab");



    // 🔹 inicializar elementos visuales


    qDebug() << "[mapa_eleccion] Mapa cargado correctamente.";
}

