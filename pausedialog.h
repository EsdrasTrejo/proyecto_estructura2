#pragma once

#include <QDialog>

class QPushButton;

class PauseDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PauseDialog(QWidget* parent = nullptr);

signals:
    void verRanking();
    void verLogros();
    void reanudar();
    void guardarPartida();

private:
    QPushButton* m_btnVolver   = nullptr;
    QPushButton* m_btnRanking  = nullptr;
    QPushButton* m_btnLogros   = nullptr;
    QPushButton* m_btnGuardar  = nullptr;
};
