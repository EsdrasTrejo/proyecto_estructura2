#include "scenecontroller.h"
#include "mapa_aula.h"
#include "mapa_discurso.h"
#include "mapa_eleccion.h"
#include "mapa_laboratorio.h"
#include "mapa_ruleta.h"                // ← USAS mapa_ruleta
#include <QGraphicsView>                // ← usas m_view->setScene(...)
#include <QGraphicsOpacityEffect>       // ← QGraphicsOpacityEffect
#include <QPropertyAnimation>           // ← QPropertyAnimation
#include <QEvent>
#include <QPalette>
#include "mapa_arte.h"
#include "mapa_ciencia.h"
#include "mapa_historia.h"
#include "mapa_politica.h"
#include "mapa_pelea.h"
#include <QDialog>
#include <QVBoxLayout>
#include <QVideoWidget>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>
#include "scenecontroller.h"
#include "mapa_entrada.h"
#include "mapa_ruleta.h"
#include "mapa_pelea.h"
#include "mapa_eleccion.h"
#include "mapa_aula.h"
#include "mapa_laboratorio.h"


class mapa_pelea;


SceneController::SceneController(QGraphicsView* view, Mapa* mapaInicial,
                                 Personaje* pj, Preguntas* bancoPreguntas,Usuario* usuario,
                                 QObject* parent)
    : QObject(parent), m_view(view), m_mapaActual(mapaInicial), m_pj(pj),
    m_preguntas(bancoPreguntas),m_usuario(usuario)
{
    connect(m_pj, &Personaje::interactuoCon, this, &SceneController::onInteractuoCon);
    connect(m_pj, &Personaje::mapaSolicitado,
            this, &SceneController::onMapaSolicitado);
     m_grafoMapa = new MapaGrafo(this);
    m_grafoMapa->agregarNodo("entrada",
                             "Sala de Entrada",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa.png");

    m_grafoMapa->agregarNodo("ruleta",
                             "Sala de la Ruleta",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_ruleta.png");

    m_grafoMapa->agregarNodo("arte",
                             "Sala de Arte",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_arte.png");

    m_grafoMapa->agregarNodo("ciencia",
                             "Sala de Ciencia",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_ciencia.png");

    m_grafoMapa->agregarNodo("historia",
                             "Sala de Historia",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_historia.png");

    m_grafoMapa->agregarNodo("politica",
                             "Sala de Política",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_politica.png");

    m_grafoMapa->agregarNodo("pelea",
                             "Sala de Pelea",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_pelea.png");

    m_grafoMapa->agregarNodo("aula",
                             "Aula de Kant",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_aula.png");

    m_grafoMapa->agregarNodo("laboratorio",
                             "Laboratorio Final",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_laboratorio.png");
    m_grafoMapa->agregarNodo("eleccion",
                             "eleccion",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa_eleccion.png");
    m_grafoMapa->agregarNodo("discurso",
                             "sala de discurso",
                             "C:/Users/Usuario/Desktop/posibles escenarios/mapa/mapa.png");

    // 🔹 Aristas (conexiones lógicas entre cuartos)
    m_grafoMapa->conectar("entrada", "ruleta");
    m_grafoMapa->conectar("ruleta", "arte");
    m_grafoMapa->conectar("ruleta", "ciencia");
    m_grafoMapa->conectar("ruleta", "historia");
    m_grafoMapa->conectar("ruleta", "politica");
    m_grafoMapa->conectar("politica","discurso");
    m_grafoMapa->conectar("ruleta", "pelea");
    m_grafoMapa->conectar("pelea","eleccion");
    m_grafoMapa->conectar("eleccion", "aula");
    m_grafoMapa->conectar("eleccion", "laboratorio");



    // 👇 overlay del mapa (se crea perezoso)
    m_overlayMapa = nullptr;
    m_mapaVisible = false;

    // Overlay negro como hijo del viewport
    m_overlay = new QWidget(m_view->viewport());
    m_overlay->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_overlay->setAutoFillBackground(true);
    QPalette pal = m_overlay->palette();
    pal.setColor(QPalette::Window, Qt::black);
    m_overlay->setPalette(pal);
    m_overlay->hide();

    m_eff = new QGraphicsOpacityEffect(m_overlay);
    m_overlay->setGraphicsEffect(m_eff);

    m_anim = new QPropertyAnimation(m_eff, "opacity", this);
    m_anim->setDuration(350);
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(1.0);

    // Tamaño inicial y escuchar futuros resize del viewport
    m_overlay->setGeometry(m_view->viewport()->rect());
    m_view->viewport()->installEventFilter(this);   // ← AÑADIDO
    // HUD de corazones sobre el viewport
    // HUD jugador
    m_hudJugador = new HeartsHud(m_view->viewport());
    m_hudJugador->hide();

    connect(m_pj, &Personaje::corazonesActualizados,
            m_hudJugador, &HeartsHud::setCount);

    QPixmap vacio("C:/Users/Usuario/Desktop/posibles escenarios/Corazon_Vacio1.png");
    QPixmap lleno("C:/Users/Usuario/Desktop/posibles escenarios/Corazon_lleno.png");
    if (!vacio.isNull() && !lleno.isNull()) {
        m_hudJugador->setSprites(vacio, lleno);
        m_hudJugador->show();
    }
    m_hudJugador->move(120, 70);

    // HUD enemigo (mismas imágenes, otra posición)
    m_hudEnemigo = new HeartsHud(m_view->viewport());
    m_hudEnemigo->setSprites(vacio, lleno);
    m_hudEnemigo->move(890, 70);   // esquina superior izquierda, por ejemplo
    m_hudEnemigo->hide();

    m_audioFx = new QAudioOutput(this);
    m_audioFx->setVolume(0.8);
    m_playerFx = new QMediaPlayer(this);
    m_playerFx->setAudioOutput(m_audioFx);


    // Si quieres que "ruleta" esté disponible desde el inicio,
    // puedes desbloquearla aquí:


}

bool SceneController::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_view->viewport() && event->type() == QEvent::Resize) {
        m_overlay->setGeometry(m_view->viewport()->rect());
        if (m_hudJugador)  m_hudJugador->move(120, 70);
        if (m_hudEnemigo)  m_hudEnemigo->move(890, 70);
    }
    return QObject::eventFilter(watched, event);
}
void SceneController::onInteractuoCon(const QString& nombre)
{
    if (nombre == "puerta_iglesia") {
        if(m_usuario){
            m_usuario->agregarLogro("el comienzo de una aventura");
        }

        auto* nuevo = new mapa_ruleta(this);
        QPointF spawn = nuevo->spawn("desde_puerta_iglesia", QPointF(46, 508));
        fadeTo(nuevo, spawn);
    }
    else if (nombre == "ruleta_ui") {
        // Abrir ruleta
        if (auto* mapR = qobject_cast<mapa_ruleta*>(m_mapaActual)) {

            mapR->toggleRuleta();
        }// modal; si prefieres no modal, usa show()

    }   else if (nombre == "puerta_arte") {
        if (m_arteJugado) {
            qDebug() << "[SC] Arte ya jugado. Puerta deshabilitada.";
            if (auto* mr = qobject_cast<mapa_ruleta*>(m_mapaActual)) {
                mr->eliminarObjetoInteractivo("puerta_arte");
            }
            return;
        }
        qDebug() << "Entrando a mapa_arte...";

        auto* nuevo1 = new mapa_arte(this);
        connect(nuevo1, &mapa_arte::rondaArteTerminada, this, [this](bool sinErrores){
            qDebug() << "hola";
            if (sinErrores && m_pj) {
                m_pj->ganarCorazon();
                if(m_usuario){
                    m_usuario->agregarLogro("Artista de epoca");
                    m_usuario->sumarPuntos(100);
                }

            }

        });
        m_arteJugado = true;
        actualizarSalidaRuleta();
        QPointF spawn = nuevo1->spawn("desde_ruleta", QPointF(680, 520));
        fadeTo(nuevo1, spawn);
    }else if (nombre.startsWith("arte_slot_")) {
        lanzarPreguntaArte();
    }else if (nombre == "puerta_salida_arte") {
        auto* nuevo = new mapa_ruleta(this);
        // usa spawn nombrado si lo tienes, o la coordenada por defecto:
        QPointF spawn = nuevo->spawn("desde_arte", QPointF(654, 508));
        fadeTo(nuevo, spawn);
    }else if (nombre == "puerta_ciencia") {
        if (m_cienciaJugado) {
            qDebug() << "[SC] Ciencia ya jugada. Puerta deshabilitada.";
            if (auto* mr = qobject_cast<mapa_ruleta*>(m_mapaActual)) {
                mr->eliminarObjetoInteractivo("puerta_ciencia");
            }
            return;
        }

        auto* nuevo = new mapa_ciencia(this);
        connect(nuevo, &mapa_ciencia::rondaCienciaTerminada, this, [this](bool sinErrores){
            if (sinErrores && m_pj) {
                m_pj->ganarCorazon();
                if(m_usuario){
                    m_usuario->agregarLogro("el cientifico");
                    m_usuario->sumarPuntos(100);
                }
            }

        });
        m_cienciaJugado = true;
        actualizarSalidaRuleta();
        QPointF spawn = nuevo->spawn("desde_ruleta", QPointF(80, 570));
        fadeTo(nuevo, spawn);
    }else if (nombre == "caldero") {
        if (auto* mc = qobject_cast<mapa_ciencia*>(m_mapaActual)) {

            if (!m_preguntas) {
                qWarning() << "[SceneController] No hay banco de preguntas.";
                return;
            }

            Preguntas::Pregunta p;
            if (!m_preguntas->tomarAleatoria(Preguntas::Ciencia, p, /*noQuitar*/false)) {
                qWarning() << "[SceneController] No quedan preguntas de CIENCIA.";
                return;
            }

            mc->mostrarPreguntaConFrascos(p);
        }
    }else if (nombre == "puerta_salida_ciencia") {
        auto* nuevo = new mapa_ruleta(this);
        QPointF spawn = nuevo->spawn("desde_ciencia", QPointF(494, 508)); // puerta de ciencia en la ruleta
        fadeTo(nuevo, spawn);
    }else if (nombre == "puerta_historia") {     // ← esta es la de la ruleta
        if (m_historiaJugado) {
            qDebug() << "[SC] Historia ya jugada. Puerta deshabilitada.";
            if (auto* mr = qobject_cast<mapa_ruleta*>(m_mapaActual)) {
                mr->eliminarObjetoInteractivo("puerta_historia");
            }
            return;
        }
        auto* nuevo = new mapa_historia(this);
        connect(nuevo, &mapa_historia::rondaHistoriaTerminada,
                this, [this](bool sinErrores){
                    if (sinErrores && m_pj) {
                        m_pj->ganarCorazon();
                        m_usuario->agregarLogro("Historiador profesional");
                        m_usuario->sumarPuntos(100);
                    }

                });
        m_historiaJugado = true;
        actualizarSalidaRuleta();

        // aparecer un poco adentro
        QPointF spawn = nuevo->spawn("desde_ruleta", QPointF(90, 540));
        fadeTo(nuevo, spawn);
    }else if(nombre=="puerta_politica"){
        if (m_politicaJugado) {
            qDebug() << "[SC] Política ya jugada. Puerta deshabilitada.";
            if (auto* mr = qobject_cast<mapa_ruleta*>(m_mapaActual)) {
                mr->eliminarObjetoInteractivo("puerta_politica");
            }
            return;
        }

        auto nuevo = new mapa_politica(this);
        connect(nuevo, &mapa_politica::rondaPoliticaTerminada,
                this, [this](bool sinErrores){
                    m_politicaPerfecta = sinErrores;   // true → aplausos, false → abucheos
                    // si quieres dar corazón aquí también:
                    if (sinErrores && m_pj) {
                        m_pj->ganarCorazon();
                        m_usuario->agregarLogro("Un orador experto");
                        m_usuario->sumarPuntos(100);
                    }

                });
        m_politicaJugado = true;
        actualizarSalidaRuleta();
        QPointF spawn = nuevo->spawn("desde_ruleta",QPointF(100,500));
        fadeTo(nuevo,spawn);
    }else if (nombre == "mesa_discurso") {
        // estamos en el mapa de política y el jugador le dio E a la mesa
        if (auto* mp = qobject_cast<mapa_politica*>(m_mapaActual)) {

            if (!m_preguntas) {
                qWarning() << "[SC] No hay banco de preguntas.";
                return;
            }

            Preguntas::Pregunta p;
            // sacamos una pregunta de POLÍTICA
            if (!m_preguntas->tomarAleatoria(Preguntas::Politica, p, /*noQuitar*/false)) {
                qWarning() << "[SC] No quedan preguntas de política.";
                return;
            }

            mp->mostrarPreguntaConPodios(p);
        }
    }else if (nombre == "puerta_discurso") {
        // si desde política quieres mandar al jugador a este mapa
        auto* nuevo = new mapa_discurso(this);
        // le pasamos el spawn
        QPointF spawn = nuevo->spawn("desde_politica", QPointF(120, 540));
        fadeTo(nuevo, spawn);
    }
    else if (nombre == "podio_discurso") {
        // aquí decidimos qué sonido reproducir
        if (!m_playerFx) return;

        // reiniciar por si hay algo sonando
        m_playerFx->stop();

        if (m_politicaPerfecta) {
            // ✅ 5 de 5 → aplausos
            m_playerFx->setSource(QUrl::fromLocalFile(
                "C:/Users/Usuario/Music/APLAUSOS1.mp3"));
            qDebug() << "[SC] Política perfecta → aplausos";

        } else {
            // ❌ hubo error → abucheos
            m_playerFx->setSource(QUrl::fromLocalFile(
                "C:/Users/Usuario/Music/Abucheos1.mp3"));
            qDebug() << "[SC] Política con errores → abucheos";
        }

        m_playerFx->play();
    }else if (nombre == "puerta_salida_discurso") {
        auto* nuevo = new mapa_politica(this);
        QPointF spawn = nuevo->spawn("desde_discurso", QPointF(80, 534)); // donde está tu puerta política
        fadeTo(nuevo, spawn);
    }else if (nombre == "Poso_Agua") {
        if(m_pj){
            m_pj->setApariencia(Personaje::ConCubo);

        }
        if (auto* mh = qobject_cast<mapa_historia*>(m_mapaActual)) {

            if (!m_preguntas) {
                qWarning() << "[SC] No hay banco de preguntas.";
                return;
            }

            Preguntas::Pregunta p;
            if (!m_preguntas->tomarAleatoria(Preguntas::Historia, p, /*noQuitar*/false)) {
                qWarning() << "[SC] No quedan preguntas de HISTORIA.";
                return;
            }

            mh->mostrarPreguntaConPergaminos(p);
        }
    }else if (nombre.startsWith("fuego_")) {
        qDebug() << "[SC] intento apagar" << nombre;
        if (auto* mh = qobject_cast<mapa_historia*>(m_mapaActual)) {
            mh->intentarApagarFuego(nombre);
            if(m_pj){
                m_pj->setApariencia(Personaje::Normal);
                if(m_usuario){
                    m_usuario->agregarLogro("llamen al bombero");
                }
            }
        }
    }else if(nombre=="Salida_Historia"){
        auto* nuevo= new mapa_ruleta(this);
        QPointF spawn = nuevo->spawn("desde_historia",QPoint(950,508));
        fadeTo(nuevo,spawn);
    }else if(nombre=="salida_politica"){
        auto*nuevo= new mapa_ruleta(this);
        QPointF spawn = nuevo->spawn("desde_politica",QPoint(800,508));
        fadeTo(nuevo,spawn);
    }else if (nombre == "salida_mapa_ruleta") {

        qDebug() << "[SC] Interactuó con salida_mapa_ruleta";

        // Si ya tiene bando elegido, puedes pasar directo a la siguiente fase
        if (m_bandoJugador == BandoDialog::Ninguno) {
            // Mostramos la pantalla de elección de bando
            BandoDialog dlg(m_view);   // parent = la QGraphicsView (para centrar en ventana)
            if (dlg.exec() == QDialog::Accepted) {
                m_bandoJugador = dlg.resultadoBando();
                qDebug() << "[SC] Bando elegido =" << m_bandoJugador;
                if(m_bandoJugador==1){
                    m_pj->setApariencia(Personaje::Bando1);
                    if(m_usuario){
                        m_usuario->agregarLogro("Amante de la experiencia");
                    }
                }else if(m_bandoJugador==2){
                    m_pj->setApariencia(Personaje::Bando2);
                    if(m_usuario){
                        m_usuario->agregarLogro("Amante de la razon");
                    }
                }
            } else {
                // Canceló la selección: no hacemos nada más
                return;
            }
        }

        // A partir de aquí YA hay bando elegido (1 o 2).
        // Podés guardar esto en el Personaje, en enemigos, etc.
        // Por ahora, como ejemplo, volvemos a mapa_entrada o a un mapa final:

        auto* nuevo = new mapa_pelea(m_usuario,m_bandoJugador, this);
        nuevo->setPersonaje(m_pj);
        QPointF spawn(58, 540);
        fadeTo(nuevo, spawn);
    }else if (nombre == "enemigo_pelea_1") {
        // Estamos en mapa_pelea y el jugador pulsó E cerca del enemigo
        if (auto* mp = qobject_cast<mapa_pelea*>(m_mapaActual)) {
            qDebug() << "[SC] Iniciando pelea con enemigo principal";
            mp->iniciarPelea(mp->enemigoPrincipal(), m_preguntas);

        }
    }else if(nombre=="entrar_clases"){
        m_pj->setApariencia(Personaje::Normal);
        auto*nuevo = new mapa_eleccion(this);
        QPointF spawn(194,576);
        fadeTo(nuevo,spawn);
    }else if(nombre=="mapa_aula"){
        auto*nuevo = new mapa_aula(m_usuario,this);
        nuevo->setBancoPreguntas(m_preguntas);   // 👈 aquí

        connect(nuevo, &mapa_aula::rondaAulaTerminada,
                this,       &SceneController::onRondaAulaTerminada);
        // FALTA conectar preguntaAulaRespondida (ahora te lo pongo)
        connect(nuevo, &mapa_aula::preguntaAulaRespondida,
                this,       &SceneController::onPreguntaAulaRespondida);

        QPointF spawn(68,558);
        fadeTo(nuevo,spawn);
    }else if (nombre == "npc_a_pregunta") {
        auto* aula = qobject_cast<mapa_aula*>(m_mapaActual);
        if (!aula || !m_preguntas) return;        // 👈 aquí

        if (!m_aulaTienePregunta) {
            Preguntas::Pregunta p;
            if (!m_preguntas->tomarAleatoria(Preguntas::Aula, p, false)) {  // 👈 aquí
                qWarning() << "[aula] No quedan preguntas de aula.";
                return;
            }

            m_preguntaAula      = p;
            m_aulaTienePregunta = true;

            aula->mostrarPreguntaIntro(m_preguntaAula);
        } else {
            aula->mostrarOpcionesInteractivo(m_preguntaAula);
        }
    }
    else if (nombre == "mesa_pista") {
        auto* aula = qobject_cast<mapa_aula*>(m_mapaActual);
        if (!aula || !m_aulaTienePregunta) return;
        aula->mostrarPistaObjeto(m_preguntaAula);

    }
    else if (nombre == "sistema_solar"
             || nombre == "mapa"
             || nombre == "planta"
             || nombre == "libros"
             || nombre == "mesa"
             || nombre == "pizarra") {
        auto* aula = qobject_cast<mapa_aula*>(m_mapaActual);
        if (!aula || !m_aulaTienePregunta) return;
        aula->mostrarPistaRespuesta(m_preguntaAula, nombre);
    }else if (nombre == "a") {
        auto* aula = qobject_cast<mapa_aula*>(m_mapaActual);
        if (!aula || !m_preguntas) return;        // 👈 aquí

        if (!m_aulaTienePregunta) {
            Preguntas::Pregunta p;
            if (!m_preguntas->tomarAleatoria(Preguntas::Aula, p, false)) {  // 👈 aquí
                qWarning() << "[aula] No quedan preguntas de aula.";
                return;
            }
            m_preguntaAula      = p;
            m_aulaTienePregunta = true;
        }
        aula->mostrarPreguntaIntro(m_preguntaAula);
    }else if(nombre=="puerta_salida_aula"){
        auto* nuevo= new mapa_eleccion(this);
        QPointF spawn(510,564);
        fadeTo(nuevo,spawn);

    }else if(nombre=="mapa_Lab"){
        if(m_usuario){
            m_usuario->agregarLogro("Otra vez en la escuela");
        }
        auto*nuevo =new mapa_laboratorio(this);
        if(m_usuario){
            m_usuario->agregarLogro("La quimica es lo mio");
        }
        if (m_pj) {
            // ⚠️ Define estos enums en Personaje si aún no existen
            // por ejemplo: Personaje::FinalCorrecto, Personaje::FinalIncorrecto
            m_pj->setApariencia(Personaje::correcto);
        }
        connect(nuevo, &mapa_laboratorio::rondaLaboratorioTerminada,
                this, [this](bool sinErrores){
                    if (!m_pj) return;

                    if (sinErrores) {
                        // Nunca se equivocó → mantiene apariencia correcta
                        m_pj->setApariencia(Personaje::correcto);

                    } else {
                        // Se equivocó al menos una → apariencia incorrecta
                        m_pj->setApariencia(Personaje::incorrecto);
                    }
                });

        QPointF spawn(48,654);
        fadeTo(nuevo,spawn);
    }else if (nombre == "maquina1"
               || nombre == "maquina2"
               || nombre == "maquina3"
               || nombre == "maquina4"
               || nombre == "maquina5") {

        auto* ml = qobject_cast<mapa_laboratorio*>(m_mapaActual);
        if (!ml || !m_preguntas) return;

        Preguntas::Pregunta p;
        if (!m_preguntas->tomarAleatoria(Preguntas::Lab, p, /*noQuitar*/false)) {
            qWarning() << "[SceneController] No quedan preguntas de LAB.";
            return;
        }

        ml->mostrarPreguntaLab(p);
    }else if(nombre=="puerta_salida_laboratorio"){
        auto*nuevo=new mapa_eleccion(this);
        m_pj->setApariencia(Personaje::Normal);
        QPointF spawn(940,564);
        fadeTo(nuevo,spawn);
    }else if (nombre == "videointro") {

        if(m_usuario){
            m_usuario->agregarLogro("Una historia que contar");
        }
        // Ventana emergente para el video
        QDialog dlg(m_view);   // padre = la QGraphicsView
        dlg.setWindowTitle("Introducción");
        dlg.resize(800, 450);  // ajusta el tamaño a tu gusto

        QVBoxLayout* layout = new QVBoxLayout(&dlg);

        // Widget de video
        QVideoWidget* videoWidget = new QVideoWidget(&dlg);
        layout->addWidget(videoWidget);

        // Audio + player
        QAudioOutput* audio = new QAudioOutput(&dlg);
        QMediaPlayer* player = new QMediaPlayer(&dlg);

        player->setAudioOutput(audio);
        player->setVideoOutput(videoWidget);

        // Ruta del video
        player->setSource(QUrl::fromLocalFile(
            "C:/Users/Usuario/Videos/video juego.mp4"   // 🔁 CAMBIA ESTA RUTA
            ));

        audio->setVolume(0.8);

        // Cuando se cierre el diálogo, paramos el video
        QObject::connect(&dlg, &QDialog::finished, &dlg, [player]() {
            player->stop();
        });

        player->play();

        // Modal: el jugador no puede moverse mientras ve el video
        dlg.exec();

    }


}
void SceneController::onPreguntaAulaTerminada()
{
    // La ronda de esa pregunta terminó → la siguiente vez que hable con el NPC,
    // se tomará otra pregunta del banco.
    m_aulaTienePregunta = false;
}


void SceneController::onInteractuoConEnemigo(NpcEnemigo* enemigo)
{
    // Solo tiene sentido en mapa_pelea
    auto* mp = qobject_cast<mapa_pelea*>(m_mapaActual);
    if (!mp || !m_preguntas) {
        qWarning() << "[SC] onInteractuoConEnemigo llamado fuera de mapa_pelea o sin banco de preguntas.";
        return;
    }

    mp->iniciarPelea(enemigo, m_preguntas);
}

void SceneController::fadeTo(Mapa* nuevoMapa, const QPointF& spawn)
{
    if (!nuevoMapa || !m_view || !m_pj) return;

    // Preparar overlay y animación (fade-out)
    m_overlay->raise();
    m_overlay->show();
    m_anim->stop();
    m_anim->setDirection(QAbstractAnimation::Forward);

    // Evitar conectar múltiples veces el mismo finished
    QObject::disconnect(m_anim, nullptr, nullptr, nullptr);

    connect(m_anim, &QPropertyAnimation::finished, this, [=]() {
        // Cambiar de escena cuando termina el fade-out
        m_view->setScene(nuevoMapa);
        m_mapaActual = nuevoMapa;

        // Reanclar personaje a la nueva escena
        if (m_pj->scene()) m_pj->scene()->removeItem(m_pj);
        nuevoMapa->addItem(m_pj);
        m_pj->setPos(spawn);
        m_pj->setMapa(nuevoMapa);
        m_view->centerOn(m_pj);

        // Fade-in
        QObject::disconnect(m_anim, nullptr, nullptr, nullptr);
        m_anim->setDirection(QAbstractAnimation::Backward);
        connect(m_anim, &QPropertyAnimation::finished, this, [=]() {
            m_overlay->hide();
        });
        m_anim->start();
        if (auto* mp = qobject_cast<mapa_pelea*>(nuevoMapa)) {
            // tenemos mapa de pelea
            m_enemigoActual = mp->enemigoPrincipal();

            if (m_hudEnemigo && m_enemigoActual) {
                m_hudEnemigo->show();

                // desconectar señales viejas por si acaso
                disconnect(m_enemigoActual, nullptr, m_hudEnemigo, nullptr);

                connect(m_enemigoActual, &NpcEnemigo::vidasActualizadas,
                        m_hudEnemigo, &HeartsHud::setCount);

                // inicializar HUD con las vidas actuales (deberían ser 4)
                m_hudEnemigo->setCount(m_enemigoActual->vidas());
            }
        } else {
            // en cualquier otro mapa, ocultamos el HUD del enemigo
            m_enemigoActual = nullptr;
            if (m_hudEnemigo) m_hudEnemigo->hide();
        }
    });

    m_anim->start();
}
void SceneController::lanzarPreguntaArte()
{
    if (!m_preguntas) {
        qWarning() << "[SceneController] No hay banco de preguntas.";
        return;
    }
    Preguntas::Pregunta p;
    // Usa aleatoria y quítala del banco (noQuitar=false)
    if (!m_preguntas->tomarAleatoria(Preguntas::Arte, p, /*noQuitar*/false)) {
        qWarning() << "[SceneController] No quedan preguntas de ARTE.";
        return;
    }

    if (auto* ma = qobject_cast<mapa_arte*>(m_mapaActual)) {
        // Mostrará 1 pregunta y N discos como opciones;
        // el propio mapa valida el click, muestra correcto/incorrecto y quita los discos.
        ma->mostrarPreguntaConDiscos(p);
    }
}
void SceneController::actualizarSalidaRuleta()
{
    // ¿ya están los 4 jugados?
    if (!(m_arteJugado && m_cienciaJugado && m_politicaJugado && m_historiaJugado))
        return;

    // solo tiene sentido si estamos actualmente en mapa_ruleta
    if (auto* mr = qobject_cast<mapa_ruleta*>(m_mapaActual)) {
        mr->activarSalidaFinal();
    }
}
void SceneController::onRondaAulaTerminada(bool sinErrores)
{
    // Permitir que se pida una nueva pregunta la próxima vez
    m_aulaTienePregunta = false;

    qDebug() << "[SC] rondaAulaTerminada sinErrores =" << sinErrores;

    // Si quieres dar corazón por acertar todas:

}
void SceneController::onPreguntaAulaRespondida(bool /*correcta*/)
{
    // La próxima vez que hable con el NPC, sacamos una NUEVA pregunta del banco
    m_aulaTienePregunta = false;
}
void SceneController::onMapaSolicitado()
{
    if (!m_grafoMapa || !m_mapaActual) return;

    // Obtenemos el id del mapa actual
    QString id;
    if (auto* m = qobject_cast<Mapa*>(m_mapaActual)) {
        id = m->idMapa();
    }

    if (id.isEmpty() || !m_grafoMapa->tieneNodo(id)) {
        qWarning() << "[SC] onMapaSolicitado: mapa actual sin id valido";
        return;
    }

    NodoMapa n = m_grafoMapa->nodo(id);

    // Crear overlay si no existe
    if (!m_overlayMapa) {
        m_overlayMapa = new MapaOverlay(m_view); // parent = la ventana del juego
        m_overlayMapa->setWindowFlag(Qt::WindowStaysOnTopHint);
    }

    // Toggle: si ya está visible, lo ocultamos
    if (m_overlayMapa->isVisible()) {
        m_overlayMapa->hide();
        m_mapaVisible = false;
        return;
    }

    // Si no está visible, lo actualizamos y lo mostramos
    m_overlayMapa->mostrarCuarto(n.nombre, n.imagen);
    m_overlayMapa->show();
    m_overlayMapa->raise();
    m_mapaVisible = true;
}








//   if (auto* ma = qobject_cast<mapa_arte*>(m_mapaActual)) {
//     ma->mostrarImagenesObjeto(nombre, /*cantidad*/4,
//                             "C:/Users/Usuario/Desktop/posibles escenarios/DISCO.png");
//  }
//return;
