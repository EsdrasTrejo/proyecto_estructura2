#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QString>
#include "usuario.h"
class Usuario;
class QLineEdit;
class QLabel;
class QPushButton;

class LoginWindow : public QDialog
{
    Q_OBJECT
public:
    explicit LoginWindow(QWidget* parent = nullptr);

    const Usuario& usuarioActual() const { return m_usuario; }
      QString nombreUsuario() const { return m_nombre; }

signals:
    void usuarioListo(const Usuario& usuario);

private slots:
    void onAceptar();

private:
    QLineEdit*  m_nombreEdit;
    QLabel*     m_msgLabel;
    Usuario     m_usuario;
      QString m_nombre;
};

#endif // LOGINWINDOW_H
