#include "mapaoverlay.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QDebug>

MapaOverlay::MapaOverlay(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Mapa del nivel");
    setModal(false);               // que no bloquee el juego
    resize(600, 400);

    auto* layout = new QVBoxLayout(this);

    m_lblTitulo = new QLabel("Cuarto actual", this);
    QFont f = m_lblTitulo->font();
    f.setPointSize(14);
    f.setBold(true);
    m_lblTitulo->setFont(f);
    m_lblTitulo->setAlignment(Qt::AlignCenter);

    m_lblImagen = new QLabel(this);
    m_lblImagen->setAlignment(Qt::AlignCenter);
    m_lblImagen->setMinimumSize(600, 600);

    layout->addWidget(m_lblTitulo);
    layout->addWidget(m_lblImagen);
}

void MapaOverlay::mostrarCuarto(const QString& nombre,
                                const QString& rutaImagen)
{
    m_lblTitulo->setText(nombre);

    QPixmap px(rutaImagen);
    if (px.isNull()) {
        qWarning() << "[MapaOverlay] No se pudo cargar imagen:" << rutaImagen;
        m_lblImagen->setText("No se pudo cargar la imagen del cuarto.");
        return;
    }

    // Escalar para que quepa en el label
    QSize targetSize = m_lblImagen->size();
    QPixmap scaled = px.scaled(targetSize, Qt::KeepAspectRatio,
                               Qt::SmoothTransformation);
    m_lblImagen->setPixmap(scaled);
}
