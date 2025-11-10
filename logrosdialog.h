#pragma once

#include <QDialog>

class Usuario;
class QListWidget;

class LogrosDialog : public QDialog
{
    Q_OBJECT
public:
    explicit LogrosDialog(Usuario* usuario, QWidget* parent = nullptr);

private:
    Usuario* m_usuario = nullptr;
    QListWidget* m_lista = nullptr;

    void cargarLogros();
};
