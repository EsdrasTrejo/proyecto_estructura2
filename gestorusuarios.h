
#ifndef GESTORUSUARIOS_H
#define GESTORUSUARIOS_H

#include <QObject>
#include <QString>
#include <QVector>

class Usuario;

class GestorUsuarios : public QObject
{
    Q_OBJECT
public:
    explicit GestorUsuarios(QObject* parent = nullptr);

    // Crea (si no existe) la carpeta usuarios y devuelve la ruta completa
    static QString directorioUsuarios();

    // Guarda un usuario en binario: usuarios/<nombreSanitizado>.dat
    static bool guardarUsuario(const Usuario& usuario);

    // Genera archivo de ranking binario a partir de todos los .dat
    // Devuelve true si todo fue bien.

    static bool cargarUsuario(const QString& nombre, Usuario& out, bool* esNuevo = nullptr);

public:
    struct InfoUsuario {
        QString nombre;
        int     puntaje;
        QStringList logros;
    };

    static QString nombreArchivoUsuario(const QString& nombre);
    bool generarRanking(QVector<InfoUsuario>& listaOrdenada);
};

#endif // GESTORUSUARIOS_H
