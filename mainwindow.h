#pragma once
#include "gestorusuarios.h"
#include "usuario.h"
#include <QMainWindow>
#include "pausedialog.h"
#include "rankingdialog.h"
#include "logrosdialog.h"
namespace Ui { class MainWindow; }

class Mapa;
class mapa_entrada;
class Personaje;
class SceneController;
class Preguntas;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
     explicit MainWindow(Usuario* usuario,GestorUsuarios* gestor, QWidget *parent = nullptr);
    ~MainWindow();

 protected:
     void keyPressEvent(QKeyEvent* event) override;   // 👈 para ESC

 private slots:
     void abrirMenuPausa();
     void mostrarRanking();
     void mostrarLogros();
        void guardarPartida();

private:
    Ui::MainWindow *ui;
    QString m_nombreUsuario;
    // --- Miembros para que no se destruyan al salir del constructor ---
    mapa_entrada*   m_mapaEntrada = nullptr;
    Personaje*      m_pj          = nullptr;
    SceneController* m_controller = nullptr;
    Preguntas*      m_banco = nullptr;
    Usuario*        m_usuario=nullptr;
    GestorUsuarios* m_gestor  = nullptr;
};
