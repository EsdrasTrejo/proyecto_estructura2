#include "loginwindow.h"
#include "gestorusuarios.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QFont>
#include <QDebug>

LoginWindow::LoginWindow(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("GAMIFICACION - Inicio de sesión");
    setFixedSize(600, 400);

    // 💡 Fondo (cámbialo por la ruta que quieras)
    setStyleSheet(
        "QDialog {"
        "  background-image: url(C:/Users/Usuario/Desktop/posibles escenarios/fae7e5db8202972df1f3bcc904e452af.jpg);"
        "  background-repeat: no-repeat;"
        "  background-position: center;"
        "}"
        "QLabel { color: white; }"
        "QLineEdit { background: rgba(0,0,0,150); color: white; }"
        "QPushButton { background: rgba(0,0,0,180); color: white; padding: 6px 18px; }"
        "QPushButton:hover { background: rgba(255,255,255,100); color: black; }"
        );

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(40, 40, 40, 40);
    mainLayout->setSpacing(20);

    // Título grande
    auto* titulo = new QLabel("GAMIFICACION");
    QFont fTitulo;
    fTitulo.setPointSize(26);
    fTitulo.setBold(true);
    titulo->setFont(fTitulo);
    titulo->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titulo);

    // Subtítulo
    auto* subtitulo = new QLabel("Ingresa tu nombre de usuario");
    QFont fSub;
    fSub.setPointSize(12);
    subtitulo->setFont(fSub);
    subtitulo->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(subtitulo);

    // Campo de texto
    auto* hNombre = new QHBoxLayout;
    auto* lblNombre = new QLabel("Usuario:");
    m_nombreEdit = new QLineEdit;
    m_nombreEdit->setPlaceholderText("Escribe tu nombre...");
    hNombre->addWidget(lblNombre);
    hNombre->addWidget(m_nombreEdit);
    mainLayout->addLayout(hNombre);

    // Mensaje inferior (errores / info)
    m_msgLabel = new QLabel;
    QFont fMsg;
    fMsg.setPointSize(10);
    m_msgLabel->setFont(fMsg);
    m_msgLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_msgLabel);

    // Botón Aceptar
    auto* btnAceptar = new QPushButton("Entrar");
    btnAceptar->setDefault(true);
    mainLayout->addWidget(btnAceptar, 0, Qt::AlignCenter);

    connect(btnAceptar, &QPushButton::clicked,
            this, &LoginWindow::onAceptar);
}

void LoginWindow::onAceptar()
{
    const QString nombre = m_nombreEdit->text().trimmed();

    if (nombre.isEmpty()) {
        m_msgLabel->setText("Por favor, escribe un nombre de usuario.");
        return;
    }
    m_nombre=nombre;
    qDebug() << "[LoginWindow] guardando m_nombre =" << m_nombre;
    accept();

}


