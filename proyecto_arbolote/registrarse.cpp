#include "registrarse.h"
#include "ui_registrarse.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QMdiArea>
#include <QCloseEvent>
#include <QMdiSubWindow>
registrarse::registrarse(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::registrarse)
{
    ui->setupUi(this);
    //oculto lo innecesario
    ui->sueno->setVisible(false);
    ui->pushButton_2->setVisible(false);
    //elimino por completo la ventana cuando se cierre
    setAttribute(Qt::WA_DeleteOnClose);
    avance=0;
}

registrarse::~registrarse()
{
    delete ui;

}
//USUARIO Y CONTRASEÑA---------------------------------------------------------------
void registrarse::on_pushButton_clicked()
{

    QSqlDatabase db = QSqlDatabase::database();
    //asigno a variables los datos ingresados
    QString contraseña= ui->lineEdit_2->text();
    QString contraseña_verif=ui->lineEdit_3->text();
    QString usuario_tem=ui->lineEdit->text();
    QSqlQuery consulta(db);

    consulta.prepare("SELECT * FROM registro WHERE username=:dato1");
    consulta.bindValue(":dato1", usuario_tem);
    consulta.exec();
    //verifico que no exista otro usuario con el mismo nombre
    if(!consulta.next()){
        //verifico que no esten vacios los datos ingresados
        if(ui->lineEdit->text()!="" || ui->lineEdit_2->text()!=""|| ui->lineEdit_3->text()!=""){
            //verifico que la contraseña sea igual a su verificacion
            if(contraseña==contraseña_verif){
                contrareal=contraseña;
                usuario=usuario_tem;
                //oculto y muestro lo necesario
                ui->lineEdit_3->setVisible(false);
                ui->lineEdit->setVisible(false);
                ui->lineEdit_2->setVisible(false);
                ui->pushButton->setVisible(false);
                ui->lineEdit_3->clear();
                ui->lineEdit_2->clear();
                ui->lineEdit->clear();
                ui->label_4->setVisible(false);
                ui->widget->setVisible(false);
                ui->sueno->setVisible(true);


            }else{
                QMessageBox::information(this,"AVISO","Ingrese correctamente la contraseña");
            }
        }else{
            QMessageBox::information(this,"AVISO","Ingrese un nombre de usuario");
        }
    }else{
        QMessageBox::information(this,"AVISO","Nombre de usuario ya existente");
    }



}


//ALTURA Y PESO-----------------------------------------------------------------------
void registrarse::on_pushButton_2_clicked()
{
    alturat=ui->lineEdit->text();
    pesot=ui->lineEdit_2->text();
    bool ok=false;
    bool oki=false;

    int altura= alturat.toInt(&ok);
    int peso= pesot.toFloat(&oki);
    //verifico que lo ingresado sea del tipo que debe ser
    if (!ok || !oki) {
        QMessageBox::information(this, "¡Error!", "Ingrese valores validos");
    }else{
        //verifico que no esten vacios
        if(alturat.isEmpty() || pesot.isEmpty()){
            QMessageBox::information(this, "¡Error!", "No pueden estar vacios");
        }else{
            QSqlDatabase db = QSqlDatabase::database();
            QSqlQuery consulta(db);
            //ingreso al nuevo usuario
            consulta.prepare("INSERT INTO registro (username,password,estatura,peso,puntos_salud,puntos_responsabilidad,puntos_psicologia,acceso) VALUES (:dato1,:dato2,:dato3,:dato4,:dato5,:dato6,:dato7,:dato8)");
            consulta.bindValue(":dato1", usuario);
            consulta.bindValue(":dato2", contrareal);
            consulta.bindValue(":dato3", altura);
            consulta.bindValue(":dato4", peso);
            consulta.bindValue(":dato5", 0);
            consulta.bindValue(":dato6", 0);
            consulta.bindValue(":dato7", 0);
            consulta.bindValue(":dato8",0);
            if(!consulta.exec()){
                QMessageBox::critical(this,"¡Error!",consulta.lastError().text());
            }else{
                ui->widget->setVisible(false);
                int id=consulta.lastInsertId().toInt();
                QSqlQuery hora(db);
                //ingreso sus horarios
                hora.prepare("INSERT INTO horario (idregistro,rango_ini,rango_fin,dia,descripcion) VALUES (:id,:ini,:fin,:dia,'Dormision')");
                hora.bindValue(":id", id);
                hora.bindValue(":ini",entre_ini);
                hora.bindValue(":fin",entre_fin);
                hora.bindValue(":dia", "entre");
                QSqlQuery hora2(db);
                hora2.prepare("INSERT INTO horario (idregistro,rango_ini,rango_fin,dia,descripcion) VALUES (:id,:ini,:fin,:dia,'Dormision')");
                hora2.bindValue(":id", id);
                hora2.bindValue(":ini",fin_ini);
                hora2.bindValue(":fin",fin_fin);
                hora2.bindValue(":dia", "fin");

                if(!hora.exec() || !hora2.exec()){
                    QMessageBox::critical(this,"¡Error!","No se cargo correctamente los horarios de sueño:");
                }
                QMessageBox::information(this,"¡Exito!","Se registro correctamente");

                emit ventanaCerrada();
                this->close();
            }
        }
    }
}

//ENVIO SEÑAL AL MAINWINDOW CUANDO SE CIERRA----------------------------
void registrarse::closeEvent(QCloseEvent *event)
{
    emit ventanaCerrada();
    QWidget::closeEvent(event);
    //event->accept();
}
//INGRESA SUS HORARIOS ENTRE SEMANA Y FIN DE SEMANA--------------------------------------------
void registrarse::on_pushButton_3_clicked()
{
    QString ini=ui->timeEdit->time().toString();
    QString fin=ui->timeEdit_2->time().toString();
    if(avance==0){  //datos de sueño entre semana
        entre_ini= QTime::fromString(ini,"HH:mm:ss");
        entre_fin= QTime::fromString(fin,"HH:mm:ss");
        if (verificar_horario(entre_ini, entre_fin)){
            avance=1;
            ui->label_6->setText("FIN DE\nSEMANA");
        }
    }
    else{ //datos de sueño fin de semana
        fin_ini= QTime::fromString(ini,"HH:mm:ss");
        fin_fin=QTime::fromString(fin,"HH:mm:ss");
        if (verificar_horario(fin_ini, fin_fin)){
            ui->pushButton_2->setVisible(true);
            ui->widget->setVisible(true);
            ui->sueno->setVisible(false);
            //cambio para que ponga su altura y peso
            ui->label_2->setText("altura (cm)");
            ui->label_3->setText("peso (kg)");
            ui->lineEdit->setVisible(true);
            ui->lineEdit_2->setVisible(true);
        }
    }
}

bool registrarse::verificar_horario(QTime ini, QTime fin)
{
    //variable en la que guardare la cantidad de horas que duerme
    int horas;
    //si fin es menor que ini, significa que pasa de medianoche
    if (fin < ini)
        horas = (24 * 3600 * 1000 - ini.msecsSinceStartOfDay() + fin.msecsSinceStartOfDay()) / 3600000;
    else
        horas = ini.msecsTo(fin) / 3600000;

    if (horas < 5 || horas > 14) {
        QMessageBox::warning(this, "ERROR", "El horario ingresado no es realista. Ingrese un horario valido");
        return false;
    }

    return true;
}

