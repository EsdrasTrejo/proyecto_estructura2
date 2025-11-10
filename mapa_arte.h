#pragma once
#include "mapa.h"
#include <QMap>
#include <QSet>
#include "preguntas.h"
#include "discoopcionitem.h"
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>
#include "personaje.h"


class mapa_arte : public Mapa {
    Q_OBJECT
public:
    explicit mapa_arte(QObject* parent = nullptr);
    void mostrarResultadoArte(bool gano);
    void mostrarFeedbackRespuesta(bool correcto);

public slots:
    void mostrarImagenesObjeto(const QString& nombre, int cantidad = 4, const QString& rutaImagen = QString());

private:
    QMap<QString, QRectF> zonasPorNombre;  // nombre → rect del objeto
    QSet<QString> yaMostrado;


public slots:
    void mostrarPreguntaConDiscos(const Preguntas::Pregunta& p);

private slots:
    void validarRespuestaDisco(int indiceElegido);
signals:
    void rondaArteTerminada(bool sinErrores);  // emite al terminar una pregunta

private:
    bool m_huboErrorEnRonda = false;
    int  m_preguntasCorrectasSeguidas = 0;  // cuántas lleva sin fallos
    static constexpr int PREGUNTAS_PARA_CORAZON = 5;
     int  m_preguntasRespondidasArte = 0;

private:
    QList<QGraphicsItem*> uiPreguntaItems;
    QList<DiscoOpcionItem*> discosActuales;
    Preguntas::Pregunta preguntaActual;
    bool m_procesandoRespuesta = false;
    QMediaPlayer*  m_player = nullptr;
    QAudioOutput*  m_audio  = nullptr;
    QTimer* m_timerShake = nullptr;
    QPointF m_centroOriginal;
    Personaje* gPersonaje;
};
