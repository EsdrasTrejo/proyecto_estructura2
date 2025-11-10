#ifndef MAPAGRAFO_H
#define MAPAGRAFO_H

#include <QObject>
#include <QString>
#include <QMap>
#include <QVector>

struct NodoMapa
{
    QString id;                  // p.ej. "entrada"
    QString nombre;              // p.ej. "Sala de Entrada"
    QString imagen;              // ruta a la imagen del cuarto
    QVector<QString> vecinos;    // ids de cuartos conectados
};

class MapaGrafo : public QObject
{
    Q_OBJECT
public:
    explicit MapaGrafo(QObject* parent = nullptr);

    void agregarNodo(const QString& id,
                     const QString& nombre,
                     const QString& rutaImagen);

    void conectar(const QString& id1, const QString& id2);  // arista no dirigida

    bool tieneNodo(const QString& id) const;
    NodoMapa nodo(const QString& id) const;

private:
    QMap<QString, NodoMapa> m_nodos;
};

#endif // MAPAGRAFO_H
