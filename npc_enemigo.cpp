#include "npc_enemigo.h"
#include <QDebug>

NpcEnemigo::NpcEnemigo(QObject* parent)
    : Npc(parent)
{
     emit corazonesActualizados(m_corazones);
}

void NpcEnemigo::configurarContraBando(BandoDialog::Resultado bandoJugador)
{
    if (bandoJugador == BandoDialog::Bando1) {
        m_bandoEnemigo = BandoDialog::Bando2;
        cargarSpritesBando2();
    } else if (bandoJugador == BandoDialog::Bando2) {
        m_bandoEnemigo = BandoDialog::Bando1;
        cargarSpritesBando1();
    } else {
        m_bandoEnemigo = BandoDialog::Bando1;
        cargarSpritesBando1();
    }

    // 🩸 vidas completas al iniciar pelea
    resetVidas();
}

void NpcEnemigo::resetVidas()
{
    m_vidas = m_vidasMax;
    emit vidasActualizadas(m_vidas);
}

void NpcEnemigo::perderCorazon(int n)
{
    m_vidas = std::max(0, m_vidas - n);
    emit vidasActualizadas(m_vidas);

}
void NpcEnemigo::recibirGolpe()
{
    if (m_vidas <= 0) return;

    --m_vidas;
    emit vidasActualizadas(m_vidas);

    if (m_vidas == 0) {
        emit enemigoDerrotado();
        qDebug() << "[NpcEnemigo] enemigo derrotado";
    }
}


void NpcEnemigo::cargarSpritesBando1()
{
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i) {
        idleAbajo.append(QPixmap(
            QString("C:/Users/Usuario/Desktop/posibles escenarios/Empiristas/Movimientos/combatIZQrojo_%1.png").arg(i)
            ));
    }
    setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 150);
    setAnimIdleActiva(true);

    // aquí después podrás cargar también animación de ataque, caminar, etc.
}

void NpcEnemigo::cargarSpritesBando2()
{
    QVector<QPixmap> idleAbajo;
    for (int i = 1; i <= 2; ++i) {
        idleAbajo.append(QPixmap(
            QString("C:/Users/Usuario/Desktop/posibles escenarios/Racionalista/Movimiento/combatIzqblanco_%1.png").arg(i)
            ));
    }
    setAnimacionIdle(Npc::Orientacion::Abajo, idleAbajo, 150);
    setAnimIdleActiva(true);
}
