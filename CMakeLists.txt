cmake_minimum_required(VERSION 3.16)

project(proyecto_Estructura_2 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS
    Widgets
    Multimedia
    MultimediaWidgets
)

find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS
    Widgets
    Multimedia
    MultimediaWidgets
)


set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(proyecto_Estructura_2
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        personaje.h personaje.cpp
        mapa.h mapa.cpp
        mapa.h mapa.cpp
        mapa_entrada.h mapa_entrada.cpp
        mapa_ruleta.h mapa_ruleta.cpp
        scenecontroller.h scenecontroller.cpp
        npc.h npc.cpp
        ruletawindow.h ruletawindow.cpp
        ruletaitem.h ruletaitem.cpp
        mapa_arte.h mapa_arte.cpp
        npcmovil.h npcmovil.cpp
        preguntas.h preguntas.cpp
        discoopcionitem.h discoopcionitem.cpp
        heartshud.h heartshud.cpp
        mapa_ciencia.h mapa_ciencia.cpp
        mapa_historia.h mapa_historia.cpp
        mapa_politica.h mapa_politica.cpp
        mapa_discurso.h mapa_discurso.cpp
        fuegoanimado.h fuegoanimado.cpp
        mapa_pelea.h mapa_pelea.cpp
        npc_enemigo.h npc_enemigo.cpp
        bandodialog.h bandodialog.cpp
        mapa_eleccion.h mapa_eleccion.cpp
        mapa_aula.h mapa_aula.cpp
        mapa_laboratorio.h mapa_laboratorio.cpp
        usuario.h usuario.cpp
        gestorusuarios.h gestorusuarios.cpp
        loginwindow.h loginwindow.cpp
        rankingdialog.h rankingdialog.cpp
        logrosdialog.h logrosdialog.cpp
        pausedialog.h pausedialog.cpp
        mapagrafo.h mapagrafo.cpp
        mapaoverlay.h mapaoverlay.cpp

    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET proyecto_Estructura_2 APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(proyecto_Estructura_2 SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(proyecto_Estructura_2
            ${PROJECT_SOURCES}
        )
    endif()
endif()


target_link_libraries(proyecto_Estructura_2
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::Multimedia
        Qt${QT_VERSION_MAJOR}::MultimediaWidgets
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.proyecto_Estructura_2)
endif()
set_target_properties(proyecto_Estructura_2 PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS proyecto_Estructura_2
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(proyecto_Estructura_2)
endif()
