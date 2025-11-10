#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QKeyEvent>
#include <QTimer>
#include <QVector>
#include <QPixmap>
#include <QGraphicsTextItem>
#include "mapa.h"

class Npc;
class NpcEnemigo;

class Personaje : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT
public:
    explicit Personaje(Mapa *mapa, QObject *parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private slots:
    void actualizarAnimacion();

private:
    void moverPersonaje();
    void cargarAnimaciones();
    void actualizarPrompt(); // controla el texto "Presiona E"


signals:
    void interactuoCon(const QString& nombre);
    void posicionCambio(const QPointF& pos);
     void interactuoConEnemigo(NpcEnemigo* enemigo);
    void mapaSolicitado();
public:
    QRectF hitboxScene() const;
    void setMapa(Mapa* m); // para cambiar de escena

    QTimer *timerAnimacion;
    QVector<QPixmap> animArriba;
    QVector<QPixmap> animAbajo;
    QVector<QPixmap> animIzquierda;
    QVector<QPixmap> animDerecha;

    enum Direccion { Ninguna, Arriba, Abajo, Izquierda, Derecha };
    enum Apariencia {
        Normal,
        ConCubo,
        Bando1,
        Bando2,
        correcto,
        incorrecto
    };
QVector<QPixmap>& framesParaDireccion(Direccion dir);
    void setApariencia(Apariencia apar);
    QVector<QPixmap> animAbajoCubo;
    QVector<QPixmap> animArribaCubo;
    QVector<QPixmap> animIzquierdaCubo;
    QVector<QPixmap> animDerechaCubo;
    QVector<QPixmap> animAbajoBando1;
    QVector<QPixmap> animArribaBando1;
    QVector<QPixmap> animIzquierdaBando1;
    QVector<QPixmap> animDerechaBando1;
    QVector<QPixmap> animAbajoBando2;
    QVector<QPixmap> animArribaBando2;
    QVector<QPixmap> animIzquierdaBando2;
    QVector<QPixmap> animDerechaBando2;
    QVector<QPixmap> animAbajocorrecto;
    QVector<QPixmap> animArribacorrecto;
    QVector<QPixmap> animIzquierdacorrecto;
    QVector<QPixmap> animDerechacorrecto;
    QVector<QPixmap> animAbajoincorrecto;
    QVector<QPixmap> animArribaincorrecto;
    QVector<QPixmap> animIzquierdaincorrecto;
    QVector<QPixmap> animDerechaincorrecto;
    // 👇 NUEVO: apariencia actual
    Apariencia m_aparienciaActual = Normal;
    void setAtacando(bool v) { m_enAtaque = v; }
    bool estaAtacando() const { return m_enAtaque; }
public:
    int corazones() const { return m_corazonesLlenos; }

    Direccion direccionActual;

    int frameActual;
    bool moviendo;

    Mapa *mapa; // referencia al mapa actual

    // Para la interacción
    QGraphicsTextItem *promptText=nullptr; // texto que aparece en pantalla
    QString objetoActual=nullptr;          // nombre del objeto que tenemos enfrente ("" si ninguno)
signals:
    void corazonesActualizados(int llenos);  // avisa al HUD

public:
    void setSpritesCorazon(const QString& vacio, const QString& lleno);
    void resetCorazones();       // pone 0/4
    void ganarCorazon();         // +1 hasta 4
    int  corazonesLlenos() const { return m_corazonesLlenos; }
public:
    void pausarAnimacion();
    void reanudarAnimacion();
    void recibirDanio();

private:
    int m_corazonesLlenos = 0;
    static constexpr int m_corazonesMax = 4;
    QString m_imgCorazonVacio, m_imgCorazonLleno;
    bool m_enAtaque = false;
};

#endif // PERSONAJE_H
