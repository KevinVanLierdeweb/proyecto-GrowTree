#include "mainwin.h"
#include "ui_mainwin.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QGuiApplication>
#include <QScreen>
#include <QMessageBox>
#include <QMdiSubWindow>
#include <QDate>
#include "registrarse.h"
#include "agenda.h"
#include "psicologia.h"
#include "perfil.h"
#include "objetivo.h"
#include "responsabilidad.h"
#include "arbol_salud.h"
#include "inicio.h"
#include <QPixmap>
#include <QTimer>
#include <QDebug>
mainwin::mainwin(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::mainwin)
{
    ui->setupUi(this);

    //limito tamaño de pantalla
    resize(261, 280);
    setFixedSize(261, 280);
    // deshabilito el botón de maximizar en la ventana de login
    setWindowFlags(windowFlags() & ~Qt::WindowMaximizeButtonHint);
    //oculto lo innecesario
    ui->botones->setVisible(false);
    //centro la ventana
    QTimer::singleShot(0, this, [this]() {
        centrarVentana();
    });
}

mainwin::~mainwin()
{
    delete ui;
}

//FUNCION PARA CENTRAR LA VENTANA-----------------------------
void mainwin::centrarVentana()
{
    QScreen *screen = QGuiApplication::screenAt(this->geometry().center());
    if (!screen)
        screen = QGuiApplication::primaryScreen();

    QRect screenGeometry = screen->availableGeometry();
    int x = screenGeometry.left() + (screenGeometry.width() - width()) / 2;
    int y = screenGeometry.top() + (screenGeometry.height() - height()) / 2;
    move(x, y);
}

//REGISTRARSE (VENTANA)---------------------------------------
void mainwin::on_pushButton_3_clicked()
{
    //oculto el mainwindow
    this->hide();
    //abro la ventana registrarse y que cuando se cierre se cierre definitivamente
    registrarse *ventanaRegistro = new registrarse();
    ventanaRegistro->setAttribute(Qt::WA_DeleteOnClose);
    //se crea como ventana independiente
    ventanaRegistro->setWindowFlag(Qt::Window, true);
    //bloqueo interaccion con otras ventanas que no sean esta
    ventanaRegistro->setWindowModality(Qt::ApplicationModal);
    //muestro la ventana
    ventanaRegistro->show();
    //cuando recibo la señal de cerrarse
    connect(ventanaRegistro, &registrarse::ventanaCerrada, this, [=]() {
        //muestro el mainwindow
        this->show();
        this->raise();
        this->activateWindow();
    });
}
//FUNCION PARA ABRIR VENTANAS EN EL MDIAREA-----------------------------
void mainwin::loadSubWindow(QWidget *ventana)
{
    //recorre todas las ventanas ABIERTAS, y si alguna es igual a la que queremos abrir, avisa con un error
    for (QMdiSubWindow *sub : ui->mdiArea->subWindowList()) {
        if (sub->widget()->metaObject()->className() == ventana->metaObject()->className()) {
            // Ya existe una ventana del mismo tipo
            ui->mdiArea->setActiveSubWindow(sub); // la enfoca
            ventana->deleteLater(); // borra la nueva que ibas a abrir
            QMessageBox::information(this, "Atención", "Ya hay una ventana de este tipo abierta.");
            return;
        }
    }
    //cargo y muestro la ventana en el mdiArea
    auto window = ui->mdiArea->addSubWindow(ventana);
    window->setWindowTitle(ventana->windowTitle());
    window->setWindowIcon(ventana->windowIcon());
    window->show();
    //ajusto su tamaño segun el contenido que posea
    ventana->adjustSize();
    window->adjustSize();
    //aseguro que se pueda redimensionar al tamaño sugerido
    if (ventana->sizeHint().isValid())
        window->resize(ventana->sizeHint());
    else
        window->resize(ventana->size());
    //me aseguro que se muestre
    window->setVisible(true);
    //fijo el tamaño de la ventana para que no pueda cambiar de tamaño
    window->setFixedSize(window->size());

}

//INICIAR SESION--------------------------------------
void mainwin::on_pushButton_clicked()
{
    bool bandera=false;
    QSqlDatabase db = QSqlDatabase::database();
    //tomo los datos ingresados
    QString user= ui->lineEdit_3->text();
    QString contra= ui->lineEdit_4->text();
    //obtengo todos los usuarios actuales
    QSqlQuery consulta("SELECT * FROM registro",db);
    //recorro todos los usuarios
    while(consulta.next()){
        //tomo el usuario y contraseña de cada usuario
        QString legit_user = consulta.value(1).toString();
        QString legit_contra = consulta.value(2).toString();
        //comparo el usuario y contraseña ingresado con la de usuarios ya creados
        if(user == legit_user && contra == legit_contra){
            //guardo el id del usuario
            bandera=true;
            id_usuario=consulta.value(0).toInt();
        }

    }
    if(bandera){
        verif=true;

        QMessageBox::information(this,"¡Exito!","Se inicio sesion correctamente");
        //muestro y oculto lo necesario
        ui->widget->setVisible(false);
        ui->botones->setVisible(true);

        //libero todas las restricciones completamente
        setMinimumSize(0, 0);
        setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        //cambio el tamaño
        resize(1600, 900);

        // uso QTimer para aplicar restricciones luego
        QTimer::singleShot(50, this, [this]() {
            // fijo el nuevo tamaño
            setMinimumSize(1600, 900);
            setMaximumSize(1600, 900);

            //proceso procesos pendientes
            QApplication::processEvents();

            //centro en la pantalla
            centrarVentana();

            //aseguro que la ventana esté al frente
            raise();
            activateWindow();
            ui->mdiArea->setBackground(Qt::NoBrush);
            ui->mdiArea->setStyleSheet(R"(
            QMdiArea {
                background-image: url(:/imagenes/fondo_ventanas.jpeg);
                background-position: center;
                background-repeat: no-repeat;
                border-radius: 15px;
            }
            )");
            inicio *ventana = new inicio(id_usuario,this);
            loadSubWindow(ventana);
            //hago una rapida verificacion para guardar en "subventana" la nueva ventana que cree
            QMdiSubWindow *subVentana = nullptr;
            for (QMdiSubWindow *sub : ui->mdiArea->subWindowList()) {
                if (sub->widget() == ventana) {
                    subVentana = sub;
                    break;
                }
            }
            //y llamo a la funcion "centrar"
            if (subVentana) {
                centrar_ventana(ui->mdiArea, subVentana);
            }
        });
    }
    else{
        QMessageBox::warning(this,"ERROR","datos incorrectos, vuelva a ingresarlos nuevamente");
    }
}




//CAMBIO TAMAÑO---------------------------------------------
void mainwin::ocultarMdiArea() {
    setMinimumSize(261, 280);
    setMaximumSize(261, 280);
    resize(261, 280);
    ui->widget->setVisible(true);

}
//ABRO VENTANA-------------------------------------------------
void mainwin::on_pushButton_7_clicked()
{
    if(!band_ini)
        cerrar_ventana_inicio();
    agenda *ventana = new agenda(id_usuario,this);
    loadSubWindow(ventana);
}

//ABRO ARBOL PSICOLOGIA-------------------------------------------------
void mainwin::on_pushButton_6_clicked()
{
    if(!band_ini)
        cerrar_ventana_inicio();
    psicologia *ventana = new psicologia(id_usuario,this);
    loadSubWindow(ventana);
}

//ABRO PERFIL-------------------------------------------------
void mainwin::on_pushButton_4_clicked()
{
    if(!band_ini)
        cerrar_ventana_inicio();
    perfil *ventana = new perfil(id_usuario,this);
    loadSubWindow(ventana);
}

//ABRO OBJETIVOS-------------------------------------------------
void mainwin::on_pushButton_8_clicked()
{
    if(!band_ini)
        cerrar_ventana_inicio();
    objetivo *ventana = new objetivo(id_usuario,this);
    loadSubWindow(ventana);
}

//ABRO ARBOL SALUD-------------------------------------------------
void mainwin::on_pushButton_5_clicked()
{
    if(!band_ini)
        cerrar_ventana_inicio();
    arbol_salud *ventana = new arbol_salud(id_usuario,this);
    loadSubWindow(ventana);
}

//ABRO ARBOL RESPONSABILIDAD-------------------------------------------------
void mainwin::on_pushButton_2_clicked()
{
    if(!band_ini)
        cerrar_ventana_inicio();
    responsabilidad *ventana = new responsabilidad(id_usuario,this);
    loadSubWindow(ventana);
}
//CENTRAR LA VENTANA "INICIO" AL ABRIRLA------------------------------
void mainwin::centrar_ventana(QMdiArea *mdi, QMdiSubWindow *sub)
{
    //identifico el centro del mdiarea, y muevo la ventana alli
    QPoint center = mdi->rect().center() - sub->rect().center();
    sub->move(center);
}

void mainwin::cerrar_ventana_inicio()
{

    for (QMdiSubWindow *sub : ui->mdiArea->subWindowList()) {
        if (sub->widget()->metaObject()->className() == QString("inicio")) {
            sub->close(); // cierra la ventana "inicio"
            break;
        }
    }
}


