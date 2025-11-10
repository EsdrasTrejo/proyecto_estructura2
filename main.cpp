#include <QApplication>
#include "mainwindow.h"
#include "loginwindow.h"
#include "usuario.h"      // 👈 importante
#include "gestorusuarios.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 1) Mostrar pantalla de login
    LoginWindow login;
    if (login.exec() != QDialog::Accepted) {
        return 0;
    }

    // 2) Recuperar el nombre del usuario
    QString nombreUsuario = login.nombreUsuario().trimmed();
    if (nombreUsuario.isEmpty()) {
        // en teoría no debería pasar si LoginWindow valida bien,
        // pero por seguridad:
        nombreUsuario = "Invitado";
    }

    // 3) Crear un único Usuario que vivirá toda la app
    auto* usuario = new Usuario(&a);       // padre = QApplication
    auto* gestor  = new GestorUsuarios(&a);

    bool esNuevo = false;
    gestor->cargarUsuario(nombreUsuario, *usuario, &esNuevo);

    // 4) Pasar el puntero de Usuario y Gestor a la ventana principal
    MainWindow w(usuario, gestor);
    w.show();

    return a.exec();
}
