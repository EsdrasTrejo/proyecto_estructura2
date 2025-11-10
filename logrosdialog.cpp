#include "logrosdialog.h"
#include "usuario.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QListWidget>

LogrosDialog::LogrosDialog(Usuario* usuario, QWidget* parent)
    : QDialog(parent),
    m_usuario(usuario)
{
    setWindowTitle("Logros del jugador");
    resize(400, 300);

    auto* layout = new QVBoxLayout(this);

    QString tituloTexto = "LOGROS";
    if (m_usuario) {
        tituloTexto += " - " + m_usuario->nombre();
    }

    auto* titulo = new QLabel(tituloTexto, this);
    QFont f = titulo->font();
    f.setPointSize(14);
    f.setBold(true);
    titulo->setFont(f);
    titulo->setAlignment(Qt::AlignCenter);
    layout->addWidget(titulo);

    m_lista = new QListWidget(this);
    layout->addWidget(m_lista);

    cargarLogros();
}

void LogrosDialog::cargarLogros()
{
    if (!m_usuario) return;

    QStringList logros = m_usuario->logros();

    if (logros.isEmpty()) {
        m_lista->addItem("No tienes logros aún. ¡Sigue jugando!");
        return;
    }

    for (const QString& l : logros) {
        m_lista->addItem(l);
    }
}
