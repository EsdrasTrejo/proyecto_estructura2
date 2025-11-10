#ifndef USUARIO_H
#define USUARIO_H

#include <QObject>
#include <QString>
#include <QStringList>

class Usuario : public QObject
{
    Q_OBJECT
public:
    explicit Usuario(QObject* parent = nullptr);

    const QString& nombre() const  { return m_nombre; }
    int puntaje() const            { return m_puntaje; }
    const QStringList& logros() const { return m_logros; }

    void setPuntaje(int p)         { m_puntaje = p; }
    void setLogros(const QStringList& l) { m_logros = l; }

    // nombre
    void setNombre(const QString& nombre);

    // puntaje

    void sumarPuntos(int puntos);

    // logros

    void agregarLogro(const QString& logro);

signals:
    void puntajeActualizado(int nuevoPuntaje);
    void logrosActualizados(const QStringList& nuevosLogros);

private:
    QString     m_nombre;
    int         m_puntaje = 0;
    QStringList m_logros;
};

#endif // USUARIO_H
