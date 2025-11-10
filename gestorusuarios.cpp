#include "gestorusuarios.h"
#include "usuario.h"

#include <QDir>
#include <QCoreApplication>
#include <QFile>
#include <QDataStream>
#include <QDebug>
#include <algorithm>

GestorUsuarios::GestorUsuarios(QObject* parent)
    : QObject(parent)
{
}

QString GestorUsuarios::directorioUsuarios()
{
    // Carpeta junto al ejecutable
    QDir base(QCoreApplication::applicationDirPath());
    QString dirName = "usuarios";

    if (!base.exists(dirName)) {
        if (!base.mkpath(dirName)) {
            qWarning() << "[GestorUsuarios] No se pudo crear carpeta usuarios";
        }
    }
    return base.filePath(dirName);   // ruta completa a /usuarios
}

QString GestorUsuarios::nombreArchivoUsuario(const QString& nombre)
{
    QString limpio = nombre.trimmed();
    limpio.replace(' ', '_');
    return limpio + ".dat";
}



bool GestorUsuarios::guardarUsuario(const Usuario& usuario)
{
    QString dirPath = directorioUsuarios();
    QDir dir(dirPath);

    QString nombreLimpio = usuario.nombre().trimmed();
    if (nombreLimpio.isEmpty()) {
        qWarning() << "[GestorUsuarios] guardarUsuario con nombre vacío. Usando 'InvitadoGuardado'.";
        nombreLimpio = "InvitadoGuardado";
    }

    QString fileName = nombreArchivoUsuario(nombreLimpio);
    QString filePath = dir.filePath(fileName);

    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly)) {
        qWarning() << "[GestorUsuarios] No se pudo abrir para escribir:" << filePath;
        return false;
    }

    QDataStream out(&f);
    out.setVersion(QDataStream::Qt_6_5);

    out << usuario.nombre()
        << usuario.puntaje()
        << usuario.logros();

    qDebug() << "[GestorUsuarios] Usuario guardado en" << filePath;
    return true;
}


bool GestorUsuarios::cargarUsuario(const QString& nombre, Usuario& out, bool* esNuevo)
{
    QString nombreLimpio = nombre.trimmed();
    if (nombreLimpio.isEmpty()) {
        qWarning() << "[GestorUsuarios] cargarUsuario llamado con nombre vacío. Abortando.";
        return false;
    }

    QString dirPath = directorioUsuarios();
    QDir dir(dirPath);

    QString fileName = nombreArchivoUsuario(nombreLimpio);
    QString filePath = dir.filePath(fileName);

    QFile f(filePath);
    if (!f.exists()) {
        if (esNuevo) *esNuevo = true;

        out.setNombre(nombreLimpio);
        out.setPuntaje(0);
        out.setLogros(QStringList{});

        qDebug() << "[GestorUsuarios] Usuario nuevo:" << nombreLimpio;
        return true;
    }

    if (!f.open(QIODevice::ReadOnly)) {
        qWarning() << "[GestorUsuarios] No se pudo abrir para leer:" << filePath;
        return false;
    }

    QDataStream in(&f);
    in.setVersion(QDataStream::Qt_6_5);

    QString n;
    int puntaje;
    QStringList logros;

    in >> n >> puntaje >> logros;

    if (in.status() != QDataStream::Ok) {
        qWarning() << "[GestorUsuarios] Error al leer usuario en" << filePath;
        return false;
    }

    if (esNuevo) *esNuevo = false;

    out.setNombre(n);
    out.setPuntaje(puntaje);
    out.setLogros(logros);

    qDebug() << "[GestorUsuarios] Usuario cargado:" << n << "puntaje =" << puntaje;
    return true;
}



bool GestorUsuarios::generarRanking(QVector<InfoUsuario>& listaOrdenada)
{
    QString dirPath = directorioUsuarios();
    QDir dir(dirPath);

    QStringList archivos = dir.entryList(QStringList() << "*.dat", QDir::Files);
    if (archivos.isEmpty()) {
        qWarning() << "[GestorUsuarios] No hay usuarios guardados para ranking.";
        return false;
    }

    QVector<InfoUsuario> lista;

    for (const QString& fileName : archivos) {
        QFile f(dir.filePath(fileName));
        if (!f.open(QIODevice::ReadOnly)) {
            qWarning() << "[GestorUsuarios] No se pudo abrir" << fileName << "para leer.";
            continue;
        }

        QDataStream in(&f);
        in.setVersion(QDataStream::Qt_6_5);

        InfoUsuario info;
        in >> info.nombre
            >> info.puntaje
            >> info.logros;

        if (in.status() != QDataStream::Ok) {
            qWarning() << "[GestorUsuarios] Error leyendo" << fileName;
            continue;
        }

        lista.append(info);
    }

    if (lista.isEmpty()) {
        qWarning() << "[GestorUsuarios] No se pudo leer ningún usuario.";
        return false;
    }

    // 🔽 ORDENAR por puntaje DESC
    std::sort(lista.begin(), lista.end(),
              [](const InfoUsuario& a, const InfoUsuario& b) {
                  if (a.puntaje != b.puntaje)
                      return a.puntaje > b.puntaje;
                  return a.nombre.toLower() < b.nombre.toLower();
              });

    // Dejamos la lista ordenada disponible para el que llame:
    listaOrdenada = lista;

    // Además, si quieres seguir guardando ranking.dat:
    QString rankingPath = dir.filePath("ranking.dat");
    QFile rf(rankingPath);
    if (!rf.open(QIODevice::WriteOnly)) {
        qWarning() << "[GestorUsuarios] No se pudo crear ranking en" << rankingPath;
        return true; // ranking en memoria ya está, así que devolvemos true igual
    }

    QDataStream out(&rf);
    out.setVersion(QDataStream::Qt_6_5);

    out << static_cast<qint32>(lista.size());
    for (const InfoUsuario& info : lista) {
        out << info.nombre
            << info.puntaje
            << info.logros;
    }

    qDebug() << "[GestorUsuarios] Ranking generado en" << rankingPath
             << "con" << lista.size() << "usuarios.";
    return true;
}

