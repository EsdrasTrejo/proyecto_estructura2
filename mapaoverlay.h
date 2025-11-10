#ifndef MAPAOVERLAY_H
#define MAPAOVERLAY_H

#include <QDialog>

class QLabel;

class MapaOverlay : public QDialog
{
    Q_OBJECT
public:
    explicit MapaOverlay(QWidget* parent = nullptr);

    void mostrarCuarto(const QString& nombre,
                       const QString& rutaImagen);

private:
    QLabel* m_lblTitulo = nullptr;
    QLabel* m_lblImagen = nullptr;
};

#endif // MAPAOVERLAY_H
