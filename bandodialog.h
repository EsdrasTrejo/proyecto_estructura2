#pragma once
#include <QDialog>

class QPushButton;

class BandoDialog : public QDialog
{
    Q_OBJECT
public:
    enum Resultado {
        Ninguno = 0,
        Bando1,
        Bando2
    };

    explicit BandoDialog(QWidget* parent = nullptr);

    Resultado resultadoBando() const { return m_resultado; }

private slots:
    void onElegirBando1();
    void onElegirBando2();

private:
    Resultado m_resultado = Ninguno;
    QPushButton* m_btnBando1 = nullptr;
    QPushButton* m_btnBando2 = nullptr;
};
