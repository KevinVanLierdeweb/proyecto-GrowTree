QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    agenda.cpp \
    arbol_salud.cpp \
    comida.cpp \
    gimnasio.cpp \
    inicio.cpp \
    main.cpp \
    mainwin.cpp \
    objetivo.cpp \
    perfil.cpp \
    psicologia.cpp \
    registrarse.cpp \
    responsabilidad.cpp

HEADERS += \
    agenda.h \
    arbol_salud.h \
    comida.h \
    gimnasio.h \
    inicio.h \
    mainwin.h \
    objetivo.h \
    perfil.h \
    psicologia.h \
    registrarse.h \
    responsabilidad.h

FORMS += \
    agenda.ui \
    arbol_salud.ui \
    comida.ui \
    gimnasio.ui \
    inicio.ui \
    mainwin.ui \
    objetivo.ui \
    perfil.ui \
    psicologia.ui \
    registrarse.ui \
    responsabilidad.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    imagenes.qrc
