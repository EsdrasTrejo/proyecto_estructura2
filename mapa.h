#ifndef MAPA_H
#define MAPA_H

#include <QGraphicsScene>
#include <QPixmap>
#include <QRectF>
#include <QVector>
#include <QHash>

class Mapa : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Mapa(QObject *parent = nullptr);

    void setIdMapa(const QString& id) { m_idMapa = id; }
    QString idMapa() const { return m_idMapa; }
    void setFondo(const QString &rutaImagen);
    void definirSpawn(const QString& clave, const QPointF& punto);
    QPointF spawn(const QString& clave, const QPointF& fallback = QPointF()) const;
    void agregarColision(const QRectF &zona);
    void agregarObjetoInteractivo(const QRectF &zona, const QString &nombre);
    void eliminarObjetoInteractivo(const QString& nombre);
    bool puedeCaminar(const QRectF &rectDestino) const;
    QString detectarObjeto(const QRectF &rectPersonaje) const;

private:
    QPixmap fondo;
    QVector<QRectF> zonasColision;
    QVector<QPair<QRectF, QString>> objetos;

private:
QGraphicsPixmapItem* fondoItem = nullptr;
struct Objeto { QRectF zona; QString nombre; };
QString m_idMapa;

// NUEVO:
QHash<QString, QPointF> puntosSpawn;
};

#endif // MAPA_H
