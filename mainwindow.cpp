#include "mainwindow.h"
#include "ui_mainwindow.h"

// Tus clases
#include "mapa_entrada.h"
#include "personaje.h"
#include "scenecontroller.h"
#include "preguntas.h"// el controlador con fade que te pasé
#include "gestorusuarios.h"
#include <QPainter>
#include "qmessagebox.h"

MainWindow::MainWindow(Usuario* usuario,GestorUsuarios* gestor, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_usuario(usuario)
    , m_gestor(gestor)              // 👈 guardamos el puntero
{
    ui->setupUi(this);

    // --- Crear mapa inicial ---
    m_mapaEntrada = new mapa_entrada(this);
    ui->graphicsView->setScene(m_mapaEntrada);

    // --- Ajustes de la vista ---
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    ui->graphicsView->setRenderHint(QPainter::SmoothPixmapTransform);
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setFrameShape(QFrame::NoFrame);
    // Si el fondo es 1200x700, fija la vista a ese tamaño (ajusta si tu imagen cambia)
    ui->graphicsView->setFixedSize(1200, 700);

    // --- Crear personaje y añadirlo a la escena ---
    m_pj = new Personaje(m_mapaEntrada);
    m_mapaEntrada->addItem(m_pj);
    m_pj->setPos(364, 600);
    m_pj->setFocus();
    m_pj->resetCorazones();
    m_pj->setSpritesCorazon("C:/Users/Usuario/Desktop/posibles escenarios/Corazon_Vacio1.png","C:/Users/Usuario/Desktop/posibles escenarios/Corazon_lleno.png");
    ui->graphicsView->centerOn(m_pj);
    m_banco = new Preguntas(this);
    m_banco->agregarPreguntaMultiple(Preguntas::Arte,"Uno de los siguientes personajes fue el encargado de pintar la capilla Sixtina:",{"Miguel Angel","Donatello","Leonardo Da vinci","Francis Dabon"},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Arte,"Genio del renacimiento que esculpió el Moisés, el David y la Pietá:",{"Miguel Angel Buonarroti","Leonardo Da vinci","Rafael Sanzio","Galileo Galilei"},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Arte,"Durante el renacimiento el estilo artístico que impregnó el arte, la filosofía, la pintura escritura fue el:",{"El Gotico","El barroco","El clascismo","Romanticismo"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Arte,"Durante el renacimiento surge una nueva visión del hombre, que se vio reflejada en el arte, en la política y en las ciencias sociales y humanas, a lo que se denomina:",{"Antropocentrismo","Humanismo","Aradigma antropológico","Teocentrismo"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Arte,"Cuatro genios del renacimiento (Leonardo, Donatello, Rafael y Michelangelo) han sido llevados a la pantalla en los comics de:", {"Las tortugas ninjas.","Los caballeros del Zodiaco","Los cuatro fantásticos.","os antagonistas de Attack Titan"},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Ciencia," Entre los siguientes renacentistas seleccione, uno de los precursores filósofo-científico del heliocentrismo\n(teoría que afirma que el sol es el centro del universo):",{"Tomas Moro.","Galileo.","Platón.","Arquimedes"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Ciencia,"El método científico se introduce por el interés de tres filósofos.\n Entre los siguientes uno de los mencionados no es precursor del método científico:",{"Francis Bacon.","Galileo Galilei.","Nicolas Maquiavelo.","René Descartes"},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Ciencia,"Es uno de los precursores del pensamiento Moderno:",{"Isaac Newton.", "René Descartes","Erasmo de Roterdam.","Francis Bacon"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Ciencia,"De los siguientes filósofos niega el geocentrismo (teoría que afirma que el centro de nuestro sistema solar es la tierra):",{"Aristóteles", "Nicolás Copérnico","Tomás de Aquino",".Isaac Newton"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Ciencia,"Uno de los inventos que suscitó un conocimiento ilimitado, fue el de Gutenberg:",{"El astrolabio.","La imprenta", "La Nao y la Carabela.","El Telescopio"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Politica,"Durante el renacimiento, el modelo de gobierno es uno de los siguientes:",{"Monarquía absoluta.", "Tiranía republicana.","Democracia participativa","Liberalismo político."},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Politica,"De los siguientes acontecimientos, selecciones el que inicia el período moderno:",{"Toma de Constantinopla.","Tratado de paz de westfalia","Toma de la Bastilla.","La ruta de la seda."},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Politica,"Durante el siglo XV, la sociedad se estratifica en tres estamentos definidos:",{"Clase media, baja y alta.","nobleza, clero y estado llano.","Artesanos, guardianes y gobernantes","Todas las anteriores"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Politica,"Aparece el realismo político, que se basaba en un orden establecido, explicación de un sistema y recomendaciones de como gobernar:",{"Tomás Moro.","Jean Bodín.","Nicolas Maquiavelo.","Erasmo de Rotterdam."},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Politica,"Terminada la edad media, en el contexto de la política resulta que:",{"La Iglesia resalta\n su poder.","La Iglesia pierde el\n papel rector en la política.","La Iglesia evangélica se \n posiciona en la política.","La política desaparece."},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Historia,"Después del feudalismo medieval acudimos al surgimiento de una nueva clase social conocida como la:",{"La monarquía.","El mercantilismo.","La burguesía.","El proletariado"},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Historia,"El renacimiento supone una época de absolutismo y nacionalismos, como el nacimiento\n de fuertes monarquías europeas centralizadas como:",{"Grecia.","Inglaterra.","Yugoslavia.","Egipto"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Historia,"Antes de la consolidación del estado moderno, Italia estuvo divida en pequeñas \n ciudades-estado normalmente enfrentadas entre si, como es el caso de:",{"Florencia-Napoli.","Ámsterdam-Cracovia.","Reims-Colonia.","Milán-Lourdes"},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Historia,"La toma de Constantinopla supone un bloqueo comercial entre Europa y Asia (la ruta de la seda)\n y ocurrió en lo que hoy es actualmente:",{"Eslovaquia.","Estambul en Turquía.","Mesopotamia.","Jerusalén."},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Historia,"Resurge el interés por Grecia y Roma, junto al declive del sistema feudal, el crecimiento del comercio e innovaciones entre las que mencionamos:",{"La imprenta y la brújula.","La rueda y la escritura.","Las máquinas de vapor y la\n producción en masa","La pólvora y La rueda"},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"Para algunos de los siguientes filósofos, el criterio de verdad es la evidencia sensible:",{"Empiristas.","Criticistas.","Racionalistas.","Dogmáticos"},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"De las siguientes, una de ellas es la corriente filosófica que en general tiende a negar la \n posibilidad de la metafísica y a sostener que hay conocimiento únicamente de los fenómenos",{"Racionalistas.","Empiristas.","Escolásticos.","Escépticos"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"Para unos de los siguientes filósofos, la experiencia como única fuente del conocimiento",{"Epistemólogos.","Racionalistas.","Empiristas.","Escépticos"},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"Filósofos para quienes la única fuente del conocimiento es la razón.",{"Epistemólogos.","Racionalistas.","Empiristas.","Escépticos"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"Filósofos que postulan las ideas innatas en el sujeto.",{"Empiristas.","Idealistas.","Racionalistas.","Innatistas"},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"De los siguientes filósofos selecciones el que no se considera Racionalista:",{"David Hume.","John Locke.","Nicolas Malebranch.","Francis Bacon."},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"Es la doctrina que establece que todos nuestros conocimientos provienen de la razón.",{"Empirismo.","Criticismo.","Racionalismo.","Epistemología"},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Pelea,"Uno de los siguientes filósofos, postula las ideas innatas en el sujeto:",{"George Berkeley.","David Hume.","Leibniz.","Hipatía"},2);
    m_banco->agregarPreguntaConPistas(Preguntas::Aula,"Seleccione el mandato cuya obligación viene del miedo al castigo o la búsqueda de un premio:",{"Imperativo Hipotético.","Imperativo categórico.","Ambos.","Ninguno"},0,"Muestra la sabiduria y se plasma en ella tambien","Si quieres escapar del castigo o ganar la recompensa…\n entonces debes actuar de esta manera.\nEsta es la ley que se basa en la consecuencia, no en el deber.","pizarra");
    m_banco->agregarPreguntaConPistas(Preguntas::Aula,"Para Emanuel Kant, es posible conocer lo que las cosas\n nos permiten (como lo superficial) através de nuestros sentidos:",{"Conocimiento Noumenico.","Conocimiento fenoménico.","conocimiento Empírico.","Conocimiento Raciona"},1,"Crezco con el sol, y color alegra el planeta","Mira las hojas, el color y la textura.Tus ojos y tu tacto  \nsolo te muestran la apariencia de esta cosa, cómo se manifiesta ante ti.\nLa esencia real de la planta (su cosa-en-sí) permanece oculta.\n La palabra griega para lo que se muestra es la pista correcta.","planta");
    m_banco->agregarPreguntaConPistas(Preguntas::Aula,"Kant decía que el lema de la ilustración era “Sapere aude”, que significa:",{"Sopesa tus acciones.","Atrévete a saber por ti mismo.","Saber a la fuerza.","Someterse al conocimiento"},1,"Transporto el conocimiento y los sabios adoran mi compañia","La Ilustración es la liberación de la dependencia.No te contentes\n con lo que estos libros te dictan.La clave es tener el coraje de usar tu propia cabeza y gritar:\n ¡Yo voy a aprender lo que necesito! Busca la traducción que refleje esta osadía personal.","libros");
    m_banco->agregarPreguntaConPistas(Preguntas::Aula,"Kant (igual que Copérnico cambió el centro del universo de la tierra al sol),\n cambia el centro del conocimiento del objeto al sujeto, a esto se le llama:",{"Subjetivismo.","Prejuicio.","giro copernicano.","Suerte"},2,"Soy las estrellas que miras en las noches, y en mi estan tus grandes vecinos","Mira al Sol en el centro. Copérnico giró el universo. El filósofo hizo\n un movimiento idéntico en el conocimiento: en lugar de centrarte en lo que ves afuera (el objeto),\n céntrate en lo que te permite ver (el sujeto).\n La palabra clave es la transformación del centro.","sistema_solar");
    m_banco->agregarPreguntaConPistas(Preguntas::Aula,"La postura conciliadora de Kant respecto a los empiristas y racionalistas define que los datos\n experimentales son la fuente del conocimiento racional del sujeto:",{"Racionalismo.","Empirismo.","Criticismo.","Escepticismo"},2,"En mi se forja el conocimiento, y se indaga en el","Hay dos manos en el proceso del saber: la que toca\n y la que ordena (razón).Tu tarea es encontrar el nombre del sistema que fusiona lo que te llega\n por los sentidos (la experiencia) con la forma en que lo procesas\n en tu mente (la razón).Esta postura juzga y concilia ambas fuentes.","mesa");
    m_banco->agregarPreguntaConPistas(Preguntas::Aula,"De las siguientes obras de Emanuel Kant, seleccione aquella que define su epistemología:",{"Critica de la razón práctica.","Critica de la razón pura.","Critica del juicio.","Critica fenomenológica"},1,"Soy la guia que te llevas donde deseas, y te muestro lo desconocido","Mira los límites de este mapa.Esta obra filosófica es como el mapa: traza las fronteras\n de la razón para que sepas dónde puedes y no puedes navegar con el conocimiento\n humano.Busca el título de la revisión que se centra en el saber.","mapa");
    m_banco->agregarPreguntaMultiple(Preguntas::Lab,"Son los pasos o razones de la duda metódica:",{"Los sentidos nos engañan","la existencia \ndel genio maligno","imposibilidad para diferenciar\n la vigilia del sueño.","Todas son correctas"},3);
    m_banco->agregarPreguntaMultiple(Preguntas::Lab,"Una de las siguientes es considerada de las cuatro reglas del método en Descartes",{"Hipótesis.","Deducción.","Evidencia.","Inducción."},2);
    m_banco->agregarPreguntaMultiple(Preguntas::Lab,"En relación con los datos experimentales que otorgan los sentidos en el conocimiento, Descartes define como",{"Los sentidos son una fuente\n confiable para conocer.","Desconfianza de lo que los\n sentidosnos proporcionan.","Los sentidos son complementarios.","Los sentidos son determinantes"},1);
    m_banco->agregarPreguntaMultiple(Preguntas::Lab,"Solo debemos aceptar como verdadero aquel conocimiento que sea EVIDENTE, CLARO Y DISTINTO:",{"René Descartes.","David Hume.","George Berkeley.","Aristóteles"},0);
    m_banco->agregarPreguntaMultiple(Preguntas::Lab,"En cuanto a la certeza del conocimiento, René Descartes afirma lo siguiente:",{"A) Es preciso dudar.","Debemos confiar ciegamente.","Nada es importante."," Todo es posible"},0);



    // --- Controlador de escenas con fade ---
    // Se encargará de escuchar la señal de interacción y hacer:
    // fade-out -> cambiar a mapa_ruleta -> fade-in
 m_controller = new SceneController(ui->graphicsView, m_mapaEntrada, m_pj, m_banco,m_usuario, this);

    // (Opcional) que la cámara siga al personaje al moverse
    connect(m_pj, &Personaje::posicionCambio, this, [this](const QPointF& p){
        ui->graphicsView->centerOn(p);
    });
}
void MainWindow::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        abrirMenuPausa();
        return;
    }
    QMainWindow::keyPressEvent(event);
}

void MainWindow::abrirMenuPausa()
{
    PauseDialog dlg(this);

    connect(&dlg, &PauseDialog::verRanking,
            this, &MainWindow::mostrarRanking);

    connect(&dlg, &PauseDialog::verLogros,
            this, &MainWindow::mostrarLogros);
    connect(&dlg, &PauseDialog::guardarPartida,
            this, &MainWindow::guardarPartida);

    // reanudar no necesita hacer nada especial por ahora
    dlg.exec();
}

void MainWindow::mostrarRanking()
{
    if (!m_gestor) return;
    RankingDialog dlg(m_gestor, this);
    dlg.exec();
}

void MainWindow::mostrarLogros()
{
    if (!m_usuario) return;
    LogrosDialog dlg(m_usuario, this);
    dlg.exec();
}
void MainWindow::guardarPartida()
{
    if (!m_gestor || !m_usuario) {
        QMessageBox::warning(this, "Guardar partida",
                             "No se puede guardar: usuario o gestor nulo.");
        return;
    }

    if (m_gestor->guardarUsuario(*m_usuario)) {
        QMessageBox::information(this, "Guardar partida",
                                 "Partida guardada correctamente.");
    } else {
        QMessageBox::warning(this, "Guardar partida",
                             "Ocurrió un problema al guardar la partida.");
    }
}

MainWindow::~MainWindow()
{
    if (m_usuario && m_gestor) {
        m_gestor->guardarUsuario(*m_usuario);
    }
    delete ui;
}
