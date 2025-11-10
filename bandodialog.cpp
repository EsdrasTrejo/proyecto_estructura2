#include "bandodialog.h"
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QFont>

BandoDialog::BandoDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Elige tu bando");
    setModal(true);
    setFixedSize(700, 450);
    setWindowFlag(Qt::FramelessWindowHint, true);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Fuente para los títulos
    QFont tituloFont;
    tituloFont.setPointSize(16);
    tituloFont.setBold(true);

    // --- PANEL IZQUIERDO (BANDO ROJO) ---
    m_btnBando1 = new QPushButton(this);
    m_btnBando1->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_btnBando1->setStyleSheet(
        "QPushButton { background-color: rgb(180, 40, 40); border: none; }"
        "QPushButton:hover { background-color: rgb(220, 70, 70); }"
        );

    {
        auto* contenedor = new QWidget(m_btnBando1);
        auto* lay = new QVBoxLayout(contenedor);
        lay->setContentsMargins(0, 0, 0, 0);
        lay->setSpacing(10);

        // Título rojo
        QLabel* titulo = new QLabel("Empiristas", contenedor);
        titulo->setFont(tituloFont);
        titulo->setAlignment(Qt::AlignCenter);
        titulo->setStyleSheet("color: white;");

        // Imagen
        QLabel* lblImg = new QLabel(contenedor);
        lblImg->setAlignment(Qt::AlignCenter);
        QPixmap px("C:/Users/Usuario/Desktop/posibles escenarios/banderasrojo.png");
        if (!px.isNull()) {
            lblImg->setPixmap(px.scaled(240, 240, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            lblImg->setText("Bando 1");
            lblImg->setStyleSheet("color: white; font-size: 18px;");
        }

        lay->addStretch();
        lay->addWidget(titulo);
        lay->addWidget(lblImg);
        lay->addStretch();

        auto* mainLay = new QVBoxLayout(m_btnBando1);
        mainLay->addWidget(contenedor);
    }

    // --- PANEL DERECHO (BANDO BLANCO) ---
    m_btnBando2 = new QPushButton(this);
    m_btnBando2->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_btnBando2->setStyleSheet(
        "QPushButton { background-color: rgb(245, 245, 245); border: none; }"
        "QPushButton:hover { background-color: rgb(255, 255, 255); }"
        );

    {
        auto* contenedor = new QWidget(m_btnBando2);
        auto* lay = new QVBoxLayout(contenedor);
        lay->setContentsMargins(0, 0, 0, 0);
        lay->setSpacing(10);

        // Título blanco
        QLabel* titulo = new QLabel("Racionalista", contenedor);
        titulo->setFont(tituloFont);
        titulo->setAlignment(Qt::AlignCenter);
        titulo->setStyleSheet("color: black;");

        // Imagen
        QLabel* lblImg = new QLabel(contenedor);
        lblImg->setAlignment(Qt::AlignCenter);
        QPixmap px("C:/Users/Usuario/Desktop/posibles escenarios/banderasBlanca.png");
        if (!px.isNull()) {
            lblImg->setPixmap(px.scaled(240, 240, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            lblImg->setText("Bando 2");
            lblImg->setStyleSheet("color: black; font-size: 18px;");
        }

        lay->addStretch();
        lay->addWidget(titulo);
        lay->addWidget(lblImg);
        lay->addStretch();

        auto* mainLay = new QVBoxLayout(m_btnBando2);
        mainLay->addWidget(contenedor);
    }

    layout->addWidget(m_btnBando1);
    layout->addWidget(m_btnBando2);

    connect(m_btnBando1, &QPushButton::clicked, this, &BandoDialog::onElegirBando1);
    connect(m_btnBando2, &QPushButton::clicked, this, &BandoDialog::onElegirBando2);
}

void BandoDialog::onElegirBando1()
{
    m_resultado = Bando1;
    accept();
}

void BandoDialog::onElegirBando2()
{
    m_resultado = Bando2;
    accept();
}
