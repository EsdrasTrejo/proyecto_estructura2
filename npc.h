#pragma once
#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QTimer>

class Npc : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    enum class Orientacion { Abajo, Arriba, Izquierda, Derecha };


    void mostrarPromptE(bool visible);

    explicit Npc(QObject* parent=nullptr);
    ~Npc() override = default;

    // --- Identidad / presentación ---
    void setNombre(const QString& nombre);
    QString nombre() const { return m_nombre; }

    // --- Diálogo ---
    void setDialogo(const QStringList& lineas); // reemplaza todo el diálogo
    void appendDialogo(const QString& linea);   // añade una línea
    bool enConversacion() const { return m_enConversacion; }

    // Iniciar/avanzar/cerrar diálogo
    Q_INVOKABLE void iniciarDialogo();
    Q_INVOKABLE void avanzarDialogo();
    Q_INVOKABLE void cerrarDialogo();

    // --- Interacción ---
    void setRadioInteraccion(qreal r);          // círculo alrededor del NPC
    qreal radioInteraccion() const { return m_radioInteraccion; }
    bool puedeInteractuarCon(const QRectF& hitboxJugador) const;

    // --- Orientación / animación ---
    void setOrientacion(Orientacion o);
    Orientacion orientacion() const { return m_orientacion; }

    // Carga simple de animación "idle" por orientación (arrays de frames)
    void setAnimacionIdle(Orientacion o, const QVector<QPixmap>& frames, int msPorFrame = 120);

    // Habilita/Deshabilita animación idle
    void setAnimIdleActiva(bool on);

signals:
    // Señales útiles para el “controller” del juego
    void dialogoEmpezado(Npc* quien);
    void dialogoLineaCambio(Npc* quien, const QString& linea, int indice, int total);
    void dialogoTerminado(Npc* quien);

protected:
    // --- Hooks para subclases ---
    virtual void onDialogoInicia() {}           // p.ej. cambiar animación a "talk"
    virtual void onDialogoLineaCambia(int /*indice*/) {}
    virtual void onDialogoTermina() {}          // volver a idle, etc.

    // Recoloca la burbuja de texto encima del NPC
    virtual void actualizarBurbuja();

    // Opcional: colisión sólida del NPC (si quieres que bloquee paso, override y usa en tu lógica de mapa)
    virtual QRectF hitboxColisionScene() const; // por defecto: boundingRect() mapeado a escena

private slots:
    void tickAnimIdle();

private:
    // Estado
    QString         m_nombre;
    QGraphicsTextItem* m_promptE = nullptr;
    QStringList     m_dialogo;
    int             m_idxDialogo = -1;
    bool            m_enConversacion = false;

    // Orientación / animación
    Orientacion     m_orientacion = Orientacion::Abajo;
    struct Anim {
        QVector<QPixmap> frames;
        int msPorFrame = 120;
        int frame = 0;
    };
    QHash<int, Anim> m_idlePorOrientacion; // key = (int)Orientacion
    QTimer           m_timerIdle;

    // Interacción
    qreal            m_radioInteraccion = 64.0; // por defecto

    // UI diálogo
    QGraphicsTextItem* m_burbuja = nullptr;

    // util
    static int keyOrient(Orientacion o) { return static_cast<int>(o); }
    void mostrarLineaActual();
    void aplicarFrameIdle();
};
