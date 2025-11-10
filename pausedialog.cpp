#include "pausedialog.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>

PauseDialog::PauseDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Pausa");
    setModal(true);
    resize(300, 200);

    auto* layout = new QVBoxLayout(this);

    auto* lbl = new QLabel("JUEGO EN PAUSA", this);
    QFont f = lbl->font();
    f.setPointSize(14);
    f.setBold(true);
    lbl->setFont(f);
    lbl->setAlignment(Qt::AlignCenter);

    layout->addWidget(lbl);

    m_btnVolver  = new QPushButton("Volver al juego", this);
    m_btnRanking = new QPushButton("Ranking", this);
    m_btnLogros  = new QPushButton("Logros", this);
    m_btnGuardar = new QPushButton("Guardar partida", this);

    layout->addWidget(m_btnVolver);
    layout->addWidget(m_btnRanking);
    layout->addWidget(m_btnLogros);
    layout->addWidget(m_btnGuardar);

    connect(m_btnVolver, &QPushButton::clicked, this, [this]() {
        emit reanudar();
        accept();           // cierra el diálogo
    });

    connect(m_btnRanking, &QPushButton::clicked, this, [this]() {
        emit verRanking();
    });

    connect(m_btnLogros, &QPushButton::clicked, this, [this]() {
        emit verLogros();
    });
    connect(m_btnGuardar, &QPushButton::clicked, this, [this]() {
        emit guardarPartida();
    });
}
