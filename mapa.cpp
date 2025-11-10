#include "mapa.h"
#include <QGraphicsPixmapItem>

Mapa::Mapa(QObject *parent)
    : QGraphicsScene(parent)
{

}

void Mapa::setFondo(const QString &rutaImagen)
{
    fondo = QPixmap(rutaImagen);
    addPixmap(fondo);
    setSceneRect(fondo.rect());
}

void Mapa::agregarColision(const QRectF &zona)
{
    zonasColision.append(zona);
}

void Mapa::agregarObjetoInteractivo(const QRectF &zona, const QString &nombre)
{
    objetos.append(qMakePair(zona, nombre));
    qDebug() << "Llegaste a agregarObjetoInteractivo. Zona:" << zona << "Nombre:" << nombre;
}

bool Mapa::puedeCaminar(const QRectF &rectDestino) const
{
    for (const QRectF &col : zonasColision)
        if (col.intersects(rectDestino))
            return false;
    return true;
}

QString Mapa::detectarObjeto(const QRectF &rectPersonaje) const
{
    for (auto &obj : objetos)
        if (obj.first.intersects(rectPersonaje))
            return obj.second;
    return "";
}
void Mapa::definirSpawn(const QString& clave, const QPointF& punto) {
    puntosSpawn.insert(clave, punto);
}

QPointF Mapa::spawn(const QString& clave, const QPointF& fallback) const {
    return puntosSpawn.value(clave, fallback);
}
void Mapa::eliminarObjetoInteractivo(const QString &nombre)
{
    for (int i = objetos.size() - 1; i >= 0; --i) {
        if ( objetos[i].second == nombre ) {
            objetos.remove(i);
        }
    }
}

