#include "personaje.h"
#include <QDebug>
#include <QFont>
#include "npc.h"
#include "npc_enemigo.h"

Personaje::Personaje(Mapa *mapa, QObject *parent)
    : QObject(parent),
    mapa(mapa),
    timerAnimacion(new QTimer(this)),
    direccionActual(Ninguna),
    frameActual(0),
    moviendo(false),
    promptText(nullptr),
    objetoActual("")
{
    cargarAnimaciones();

    setPixmap(animAbajo[0]);

    connect(timerAnimacion, &QTimer::timeout, this, &Personaje::actualizarAnimacion);
    timerAnimacion->start(90);

    setFlag(QGraphicsItem::ItemIsFocusable);
    setFocus();

    // Crear prompt pero no visible inicialmente. Lo añadimos a la escena del mapa.
    promptText = new QGraphicsTextItem("Presiona E para interactuar");
    QFont f;
    f.setPointSize(10);
    f.setBold(true);
    promptText->setFont(f);
    promptText->setDefaultTextColor(Qt::white);
    promptText->setZValue(1000); // por encima de todo
    promptText->setVisible(false);
    if (mapa)
        mapa->addItem(promptText);
    setZValue(1000);

}
QRectF Personaje::hitboxScene() const {
    // Ajusta a tu sprite: laterales más chicos y franja inferior
    QRectF r = mapRectToScene(boundingRect());
    return r.adjusted(10, r.height() - 18, -10, 0);
}
void Personaje::cargarAnimaciones()
{
    // Cargar 9 frames por dirección
    for (int i = 1; i <= 9; ++i) {
        animAbajo.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/abajo_%1.png").arg(i)));
        animArriba.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/arriba_%1.png").arg(i)));
        animIzquierda.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/izquierda_%1.png").arg(i)));
        animDerecha.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/derecha_%1.png").arg(i)));
    }

    for (int i = 1; i <= 9; ++i) {
        animAbajoCubo.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/cubo/abajoconcubo_%1.png").arg(i)));
        animArribaCubo.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/cubo/arribaconcubo_%1.png").arg(i)));
        animIzquierdaCubo.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/cubo/izquierdaconcubo_1.png").arg(i)));
        animDerechaCubo.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/cubo/derechaconcubo_%1.png").arg(i)));
    }
    for (int i = 1; i <= 9; ++i) {
        animAbajoBando1.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/abajorojo_%1.png").arg(i)));
        animArribaBando1.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/arribarojo_%1.png").arg(i)));
        animIzquierdaBando1.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/izquierdarojo_%1.png").arg(i)));
        animDerechaBando1.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/derecharojo_%1.png").arg(i)));
    }

    for (int i = 1; i <= 9; ++i) {
        animAbajoBando2.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/abajoblanco_%1.png").arg(i)));
        animArribaBando2.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/arribablanco_%1.png").arg(i)));
        animIzquierdaBando2.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/izquierdablanco_%1.png").arg(i)));
        animDerechaBando2.append(QPixmap(QString("C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/derechablanco_%1.png").arg(i)));
    }
    for (int i = 1; i <= 9; ++i) {
        animAbajocorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/correcto/abajocorrecto_%1.png").arg(i)));
        animArribacorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/correcto/arribacorrecto_%1.png").arg(i)));
        animIzquierdacorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/correcto/izquierdacorrecto_%1.png").arg(i)));
        animDerechacorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/correcto/derechacorrecto_%1.png").arg(i)));
    }
    for (int i = 1; i <= 9; ++i) {
        animAbajoincorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/incorrecto/abajoincorrecto_%1.png").arg(i)));
        animArribaincorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/incorrecto/arribaincorrecto_%1.png").arg(i)));
        animIzquierdaincorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/incorrecto/izquierdaincorrecto_%1.png").arg(i)));
        animDerechaincorrecto.append(QPixmap(QString("C:/Users/Usuario/Desktop/Sprite/img/incorrecto/derechaincorrecto_%1.png").arg(i)));
    }
}

void Personaje::keyPressEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat()) return;
    if (m_enAtaque && event->key() != Qt::Key_E)
        return;

    moviendo = true;

    switch (event->key()) {
    case Qt::Key_W: direccionActual = Arriba; break;
    case Qt::Key_S: direccionActual = Abajo; break;
    case Qt::Key_A: direccionActual = Izquierda; break;
    case Qt::Key_D: direccionActual = Derecha; break;
    case Qt::Key_M:        // 👈 NUEVO
        emit mapaSolicitado();
        break;
    case Qt::Key_E: {
        if (!objetoActual.isEmpty()) {
            qDebug() << "[E] interactuoCon:" << objetoActual;
            emit interactuoCon(objetoActual);
        } else {
            QRectF zona = mapRectToScene(boundingRect()).adjusted(-24, -24, 24, 24);
            const QList<QGraphicsItem*> cerca = scene()->items(zona);

            for (QGraphicsItem* item : cerca) {
                if (item == this) continue;

                // 1) ¿Es NpcEnemigo? -> inicia pelea
                if (auto* enemigo = dynamic_cast<NpcEnemigo*>(item)) {
                    if (enemigo->puedeInteractuarCon(hitboxScene())) {
                        emit interactuoConEnemigo(enemigo);
                        break;
                    }
                }
                // 2) Si no, ¿es Npc normal? -> diálogo
                else if (auto* npc = dynamic_cast<Npc*>(item)) {
                    if (npc->puedeInteractuarCon(hitboxScene())) {
                        if (!npc->enConversacion())
                            npc->iniciarDialogo();
                        else
                            npc->avanzarDialogo();
                        break;
                    }
                }
            }
        }
        break;
    }
    default: break;
    }
}
void Personaje::pausarAnimacion()
{
    if (timerAnimacion->isActive())
        timerAnimacion->stop();
}

void Personaje::reanudarAnimacion()
{
    if (!timerAnimacion->isActive())
        timerAnimacion->start(90);  // el mismo intervalo que usas en el ctor
}

void Personaje::recibirDanio()
{
    if (m_corazonesLlenos > 0) {
        --m_corazonesLlenos;
        emit corazonesActualizados(m_corazonesLlenos);
    }
}


void Personaje::keyReleaseEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat()) return;
    if (m_enAtaque)
        return;
    moviendo = false;
    direccionActual = Ninguna;
    frameActual = 0;

    switch (event->key()) {
    case Qt::Key_W: {
        auto& v = framesParaDireccion(Arriba);
        if (!v.isEmpty()) setPixmap(v[0]);
        break;
    }
    case Qt::Key_S: {
        auto& v = framesParaDireccion(Abajo);
        if (!v.isEmpty()) setPixmap(v[0]);
        break;
    }
    case Qt::Key_A: {
        auto& v = framesParaDireccion(Izquierda);
        if (!v.isEmpty()) setPixmap(v[0]);
        break;
    }
    case Qt::Key_D: {
        auto& v = framesParaDireccion(Derecha);
        if (!v.isEmpty()) setPixmap(v[0]);
        break;
    }
    default: break;
    }
    //switch (event->key()) {
    //case Qt::Key_W: setPixmap(animArriba[0]); break;
    //case Qt::Key_S: setPixmap(animAbajo[0]); break;
    //case Qt::Key_A: setPixmap(animIzquierda[0]); break;
    //case Qt::Key_D: setPixmap(animDerecha[0]); break;
    //default: break;
    //}
}

QVector<QPixmap>& Personaje::framesParaDireccion(Direccion dir)
{
    switch (m_aparienciaActual) {
    case Normal:
        switch (dir) {
        case Arriba:    return animArriba;
        case Abajo:     return animAbajo;
        case Izquierda: return animIzquierda;
        case Derecha:   return animDerecha;
        default:        return animAbajo; // fallback
        }
    case ConCubo:
        switch (dir) {
        case Arriba:    return animArribaCubo;
        case Abajo:     return animAbajoCubo;
        case Izquierda: return animIzquierdaCubo;
        case Derecha:   return animDerechaCubo;
        default:        return animAbajoCubo;
        }
    case Bando1:
        switch(dir){
        case Arriba:    return animArribaBando1;
        case Abajo:     return animAbajoBando1;
        case Izquierda: return animIzquierdaBando1;
        case Derecha:   return animDerechaBando1;
        default:        return animAbajoBando1;
        }

    case Bando2:
        switch(dir){
        case Arriba:    return animArribaBando2;
        case Abajo:     return animAbajoBando2;
        case Izquierda: return animIzquierdaBando2;
        case Derecha:   return animDerechaBando2;
        default:        return animAbajoBando2;
        }
    case correcto:
        switch(dir){
        case Arriba:    return animArribacorrecto;
        case Abajo:     return animAbajocorrecto;
        case Izquierda: return animIzquierdacorrecto;
        case Derecha:   return animDerechacorrecto;
        default:        return animAbajocorrecto;
        }
    case incorrecto:
        switch(dir){
        case Arriba:    return animArribaincorrecto;
        case Abajo:     return animAbajoincorrecto;
        case Izquierda: return animIzquierdaincorrecto;
        case Derecha:   return animDerechaincorrecto;
        default:        return animAbajoincorrecto;
        }
        break;
    }

    // Por si acaso
    return animAbajo;
}

void Personaje::actualizarAnimacion()
{
    if (m_enAtaque)  // ⛔ no tocar sprite mientras estamos en ataque
        return;

    if (!moviendo)
        return;

    moverPersonaje();
    frameActual = (frameActual + 1) % 9;


    if (direccionActual != Ninguna) {
        auto& frames = framesParaDireccion(direccionActual);
        if (!frames.isEmpty())
            setPixmap(frames[frameActual % frames.size()]);
    }

    //switch (direccionActual) {
    //case Arriba: setPixmap(animArriba[frameActual]); break;
    //case Abajo: setPixmap(animAbajo[frameActual]); break;
    //case Izquierda: setPixmap(animIzquierda[frameActual]); break;
    //case Derecha: setPixmap(animDerecha[frameActual]); break;
    //default: break;
    //}

    // actualizar posición del prompt para que siga al personaje
    actualizarPrompt();
    const QList<QGraphicsItem*> cerca = scene()->items(mapRectToScene(boundingRect()).adjusted(-40, -40, 40, 40));
    for (QGraphicsItem* item : cerca) {
        Npc* npc = dynamic_cast<Npc*>(item);
        if (npc) {
            bool visible = npc->puedeInteractuarCon(hitboxScene());
            npc->mostrarPromptE(visible);
        }
    }
}

void Personaje::moverPersonaje()
{
    const int step = 6;
    QRectF nextRect = sceneBoundingRect();
    QPointF oldPos = pos(); // posición antes de moverse

    switch (direccionActual) {
    case Arriba:    nextRect.translate(0, -step); break;
    case Abajo:     nextRect.translate(0, step);  break;
    case Izquierda: nextRect.translate(-step, 0); break;
    case Derecha:   nextRect.translate(step, 0);  break;
    default: break;
    }

    if (mapa->puedeCaminar(nextRect)) {
        setPos(nextRect.topLeft());

        // 🔹 Mostrar la posición si cambió
        if (pos() != oldPos) {
            qDebug() << "Posicion actual -> x:" << x() << " y:" << y();
        }
    }

    // 🔹 Detección de objetos (igual que antes)
    QString encontrado = mapa->detectarObjeto(sceneBoundingRect());
    if (!encontrado.isEmpty()) {
        if (objetoActual != encontrado) {
            objetoActual = encontrado;
            qDebug() << "Llegaste al objeto:" << objetoActual;
        }
        if (promptText) {
            QFont font = promptText->font();
            font.setPointSize(8); // O el tamaño de punto que desees (ej: 8, 9, 10)
            promptText->setFont(font);
            promptText->setPlainText("Presiona E para interactuar");
            promptText->setVisible(true);
            QPointF p = pos();
            QRectF b = boundingRect();
            qreal px = p.x() + b.width()/2 - promptText->boundingRect().width()/2;
            qreal py = p.y() - 20;
            promptText->setPos(px, py);
        }
    } else {
        if (!objetoActual.isEmpty()) {
            objetoActual.clear();
            qDebug() << "Saliste del área del objeto";
        }
        if (promptText)
            promptText->setVisible(false);
    }

}
void Personaje::setApariencia(Apariencia apar)
{
    if (m_aparienciaActual == apar)
        return;

    m_aparienciaActual = apar;

    // actualizar sprite actual según la dirección
    Direccion dirParaIdle = (direccionActual == Ninguna ? Abajo : direccionActual);
    auto& v = framesParaDireccion(dirParaIdle);
    if (!v.isEmpty())
        setPixmap(v[0]);
}


void Personaje::actualizarPrompt()
{
    if (!promptText) return;

    if (promptText->isVisible()) {
        QPointF p = pos();
        QRectF b = boundingRect();
        qreal px = p.x() + b.width()/2 - promptText->boundingRect().width()/2;
        qreal py = p.y() - 20;
        promptText->setPos(px, py);
    }
}
void Personaje::setSpritesCorazon(const QString& vacio, const QString& lleno) {
    m_imgCorazonVacio = vacio;
    m_imgCorazonLleno = lleno;
    emit corazonesActualizados(m_corazonesLlenos);
}

void Personaje::resetCorazones() {
    m_corazonesLlenos = 0;
    emit corazonesActualizados(m_corazonesLlenos);
}

void Personaje::ganarCorazon() {
    if (m_corazonesLlenos < m_corazonesMax) {
        ++m_corazonesLlenos;
        emit corazonesActualizados(m_corazonesLlenos);
    }
}
void Personaje::setMapa(Mapa* m)
{
    if (mapa == m) return;
    mapa = m;

    // Reanclar el prompt a la nueva escena
    if (promptText) {
        if (promptText->scene())
            promptText->scene()->removeItem(promptText);
        if (mapa)
            mapa->addItem(promptText);
        promptText->setVisible(false);   // lo ocultamos hasta estar cerca de algo
        actualizarPrompt();
    }
}
