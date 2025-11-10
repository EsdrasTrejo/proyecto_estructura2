#pragma once

#include <QDialog>
#include "gestorusuarios.h"   // por InfoUsuario y GestorUsuarios

class QTableWidget;

class RankingDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RankingDialog(GestorUsuarios* gestor, QWidget* parent = nullptr);

private:
    QTableWidget* m_tabla = nullptr;
    GestorUsuarios* m_gestor = nullptr;

    void cargarRanking();
};
