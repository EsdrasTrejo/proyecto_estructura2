#include "rankingdialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QDebug>

RankingDialog::RankingDialog(GestorUsuarios* gestor, QWidget* parent)
    : QDialog(parent),
    m_gestor(gestor)
{
    setWindowTitle("Ranking de jugadores");
    resize(400, 300);

    auto* layout = new QVBoxLayout(this);

    auto* titulo = new QLabel("RANKING", this);
    QFont f = titulo->font();
    f.setPointSize(16);
    f.setBold(true);
    titulo->setFont(f);
    titulo->setAlignment(Qt::AlignCenter);

    layout->addWidget(titulo);

    m_tabla = new QTableWidget(this);
    m_tabla->setColumnCount(2);
    QStringList headers;
    headers << "Jugador" << "Puntaje";
    m_tabla->setHorizontalHeaderLabels(headers);
    m_tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tabla->setSelectionMode(QAbstractItemView::NoSelection);

    layout->addWidget(m_tabla);

    cargarRanking();
}

void RankingDialog::cargarRanking()
{
    if (!m_gestor) {
        qWarning() << "[RankingDialog] GestorUsuarios nulo.";
        return;
    }

    QVector<GestorUsuarios::InfoUsuario> lista;

    if (!m_gestor->generarRanking(lista)) {
        qWarning() << "[RankingDialog] No se pudo generar ranking.";
        return;
    }

    m_tabla->setRowCount(lista.size());

    for (int i = 0; i < lista.size(); ++i) {
        const auto& info = lista[i];

        auto* itemNombre  = new QTableWidgetItem(info.nombre);
        auto* itemPuntaje = new QTableWidgetItem(QString::number(info.puntaje));

        m_tabla->setItem(i, 0, itemNombre);
        m_tabla->setItem(i, 1, itemPuntaje);
    }
}
