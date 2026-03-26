#include "perfil.h"
#include "ui_perfil.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QMdiArea>
#include <QCloseEvent>
#include <QTimeEdit>
#include <QPixmap>
perfil::perfil(int id_usuario,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::perfil)
    , id_usuario(id_usuario)
{
    ui->setupUi(this);
    this->setMinimumSize(425, 181);    //defino tamaño minimo de la ventana para no hacerse mas pequeño de lo debido
    QPixmap map= QPixmap (":/imagenes/fondo_mdi.jpeg");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    ui->modif_hora->setVisible(false);  //oculto cosas irrelevantes en un inicio
    ui->modif_contra->setVisible(false);
    ui->pushButton_3->setVisible(false);
    ui->editar_2->setVisible(false);
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery carga(db);
    //obtengo el username,altura y peso para cargarlos en los label y lineEdit
    carga.prepare("SELECT username,estatura,peso FROM registro WHERE idregistro = :dato1");
    carga.bindValue(":dato1", id_usuario);
    carga.exec();
    carga.next();
    user= carga.value(0).toString();
    altura= carga.value(1).toInt();
    peso= carga.value(2).toDouble();
    ui->lineEdit->setText(user);
    ui->lineEdit_2->setText(QString::number(altura));
    ui->lineEdit_3->setText(QString::number(peso));

    ui->label_5->setText(user);
    ui->label_4->setText(QString::number(altura) + "cm");
    ui->label_6->setText(QString::number(peso) + "kg");
    texto_porc = "";
    obtener_porc_completacion(1,"arbol salud");
    obtener_porc_completacion(2,"arbol psico");
    obtener_porc_completacion(3,"arbol respo");
    ui->label_14->setText(texto_porc.trimmed());
}


perfil::~perfil()
{
    delete ui;
}
//MUESTRO LOS LINEEDIT PARA MODIFICAR DATOS DEL USUARIO--------
void perfil::on_pushButton_2_clicked()
{
    ui->editar_2->setVisible(true);
    ui->datos_2->setVisible(false);
    ui->pushButton_2->setVisible(false);
    ui->pushButton_3->setVisible(true);

}

//MODIFICO LOS DATOS DEL USUARIO----------------------------
void perfil::on_pushButton_3_clicked()
{
    QSqlDatabase db = QSqlDatabase::database();
    QString alturat=ui->lineEdit_2->text();
    QString pesot=ui->lineEdit_3->text();
    //verifico que no exista otro usuario con el mismo nombre
    QSqlQuery consulta1(db);
    consulta1.prepare("SELECT * FROM registro WHERE username=:dato1 AND idregistro!=:id");
    consulta1.bindValue(":dato1", ui->lineEdit->text());
    consulta1.bindValue(":id", id_usuario);
    consulta1.exec();
    bool ok=false;
    bool oki=false;
    int altura= alturat.toInt(&ok);
    int peso= pesot.toFloat(&oki);
    //verifico que ingrese valores validos (vacio o negativo)
    if (!ok || !oki || altura<=0 || peso<=0) {
        QMessageBox::information(this, "¡Error!", "Ingrese valores validos");
    }else{
        if(alturat.isEmpty() || pesot.isEmpty()){
            QMessageBox::information(this, "¡Error!", "No pueden estar vacios");
        }else{

            if(ui->lineEdit->text() != "" && ui->lineEdit_2->text() != "" && ui->lineEdit_3->text() != ""){
                if(!consulta1.next()){
                    //modifico los datos
                    QSqlQuery consulta(db);
                    consulta.prepare("UPDATE registro SET username= :user, estatura= :altura, peso= :peso WHERE idregistro = :id");
                    consulta.bindValue(":id", id_usuario);
                    consulta.bindValue(":user", ui->lineEdit->text());
                    consulta.bindValue(":altura", altura);
                    consulta.bindValue(":peso",peso);
                    if(!consulta.exec()){
                        QMessageBox::critical(this,"¡Error!","No se logro modificar los datos");
                    }else{
                        QMessageBox::information(this,"¡Exito!","Se modificaron sus datos");
                        //vuelvo a mostrar todo como estaba
                        ui->editar_2->setVisible(false);
                        ui->datos_2->setVisible(true);
                        ui->pushButton_3->setVisible(false);
                        ui->pushButton_2->setVisible(true);
                        //actualizo los label donde se ven sus datos
                        ui->label_5->setText(ui->lineEdit->text());
                        ui->label_4->setText(ui->lineEdit_2->text() + "cm");
                        ui->label_6->setText(ui->lineEdit_3->text() + "kg");
                    }
                }else{
                    QMessageBox::critical(this,"¡Error!","Existe un usuario con el mismo nombre");
                }
            }else{
                QMessageBox::critical(this,"¡Error!","Debe ingresar todos los datos");
            }
        }

    }
}


//MUESTRO LOS LINEEDIT Y LABELS PARA CAMBIAR CONTRASEÑA------------------
void perfil::on_pushButton_clicked()
{
    ui->widget->setVisible(false);
    ui->modif_contra->setVisible(true);
}

//CAMBIO SU CONTRASEÑA--------------------------------------------------
void perfil::on_pushButton_4_clicked()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery info(db);
    //obtengo la contraseña del usuario actual o vieja
    info.prepare("SELECT password FROM registro WHERE idregistro = :id");
    info.bindValue(":id", id_usuario);
    info.exec();
    info.next();
    QString oldpass= info.value(0).toString();
    //si la contraseña vieja es la misma que la que ingresa el ususario
    if(oldpass==ui->lineEdit_4->text()){
        //si la nueva contraseña es igual a la verificacion de la contraseña nueva
        if(ui->lineEdit_5->text()==ui->lineEdit_6->text()){
            QSqlQuery modif(db);
            //modifico la contraseña
            modif.prepare("UPDATE registro SET password = :contra WHERE idregistro = :id");
            modif.bindValue(":id", id_usuario);
            modif.bindValue(":contra", ui->lineEdit_6->text());
            if(modif.exec()){
                QMessageBox::information(this,"¡Exito!","Se modifico correctamente la contraseña");
                ui->lineEdit_4->clear();
                ui->lineEdit_5->clear();
                ui->lineEdit_6->clear();
                ui->modif_contra->setVisible(false); //vuelvo al menu normal
                ui->widget->setVisible(true);
            }else{
                QMessageBox::critical(this,"¡Error!","No se pudo modificar la contraseña");
            }

        }else{
            QMessageBox::information(this,"¡Error!","No puso correctamente la nueva contraseña");
        }
    }else{
        QMessageBox::information(this,"¡Error!","No puso correctamente la vieja contraseña");
    }
}


//MUESTRO LO NECESARIO PARA MODIFICAR HORARIOS DE SUEÑO-----------------------------------------------------------------------------------
void perfil::on_pushButton_5_clicked()
{
    //oculto lo necesario
    ui->modif_hora->setVisible(true);
    ui->widget->setVisible(false);

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery info(db);
    //obtengo los horarios actuales y los ingreso en los timeedit
    info.prepare("SELECT rango_ini,rango_fin FROM horario WHERE idregistro= :id AND dia=:dia");
    info.bindValue(":id", id_usuario);
    info.bindValue(":dia", "entre");
    QSqlQuery info2(db);
    info2.prepare("SELECT rango_ini,rango_fin FROM horario WHERE idregistro= :id AND dia=:dia");
    info2.bindValue(":id", id_usuario);
    info2.bindValue(":dia", "fin");

    if(!info.exec() || !info2.exec()){
        QMessageBox::critical(this,"¡Error!", "No se logro ejecutar la busqueda de sus horarios:" + info.lastError().text());
    }else if(!info.next() || !info2.next()){
        QMessageBox::critical(this,"¡Error!", "No se logro devolver sus horario");
    }else{
        ui->timeEdit->setTime(info.value(0).toTime());
        ui->timeEdit_2->setTime(info.value(1).toTime());
        ui->timeEdit_3->setTime(info2.value(0).toTime());
        ui->timeEdit_4->setTime(info2.value(1).toTime());

    }
}

//MODIFICO SUS HORARIOS DE SUEÑO-----------------------------------------------------------
void perfil::on_pushButton_6_clicked()
{
    //me aseguro que tengan el mismo formato de HH:mm:ss que la bdd
    QString ini=ui->timeEdit->time().toString("HH:mm:ss");
    QString fin=ui->timeEdit_2->time().toString("HH:mm:ss"); //datos de sueño entre semana
    QTime entre_ini= QTime::fromString(ini,"HH:mm:ss");
    QTime entre_fin= QTime::fromString(fin,"HH:mm:ss");
    QString ini2=ui->timeEdit_3->time().toString("HH:mm:ss");
    QString fin2=ui->timeEdit_4->time().toString("HH:mm:ss"); //datos de sueño fin de semana
    QTime fin_ini= QTime::fromString(ini2,"HH:mm:ss");
    QTime fin_fin= QTime::fromString(fin2,"HH:mm:ss");

    if (verificar_horario(fin_ini, fin_fin, "fin") && verificar_horario(entre_ini, entre_fin, "entre")){
        QSqlDatabase db = QSqlDatabase::database();
        QSqlQuery mod(db);
        //modifico horarios de sueño entre semana
        mod.prepare("UPDATE horario SET rango_ini=:ini, rango_fin=:fin WHERE idregistro=:id AND dia=:dia");
        mod.bindValue(":id", id_usuario);
        mod.bindValue(":dia", "entre");
        mod.bindValue(":ini", entre_ini);
        mod.bindValue(":fin", entre_fin);
        QSqlQuery mod2(db);
        //modifico horarios de sueño los fin de semana
        mod2.prepare("UPDATE horario SET rango_ini=:ini, rango_fin=:fin WHERE idregistro=:id AND dia=:dia");
        mod2.bindValue(":id", id_usuario);
        mod2.bindValue(":dia", "fin");
        mod2.bindValue(":ini", fin_ini);
        mod2.bindValue(":fin", fin_fin);
        if(!mod.exec() || !mod2.exec()){
            QMessageBox::critical(this,"¡Error!", "No se logro modificar el horario:" + mod.lastError().text());
        }else{
            QMessageBox::information(this,"¡Exito!", "Se modifico el horario correctamente");
            ui->modif_hora->setVisible(false);
            ui->widget->setVisible(true);
        }
    } else {
        QMessageBox::warning(this, "ERROR", "El horario ingresado no es realista. Ingrese un horario valido");
    }
}

void perfil::obtener_porc_completacion(int arbol, QString nom_arbol)
{
    //obtengo la cantidad total de objetivos por árbol
    double total=0.0;
    QSqlQuery q;
    q.prepare(R"(
    SELECT COUNT(*) AS total_sin_horario
    FROM usuario_objetivo uo
    LEFT JOIN objetivo_horario oh ON uo.idusuario_objetivo = oh.idusuario_objetivo
    JOIN objetivos o ON o.idobjetivos = uo.idobjetivos
    JOIN categoria c ON c.idcategoria = o.idcategoria
    WHERE uo.idregistro = :id
      AND c.arbol_ind = :arbol
      AND oh.idusuario_objetivo IS NULL
)");
    q.bindValue(":id", id_usuario);
    q.bindValue(":arbol", arbol);

    if(q.exec() && q.next()) {
        total+= q.value("total_sin_horario").toDouble();
    } else {
        QMessageBox::critical(this, "Error", "Error calculando objetivos sin horario: " + q.lastError().text());
    }
    QSqlQuery q2;
    q2.prepare(R"(
    SELECT COUNT(*) AS total_con_horario
    FROM objetivo_horario oh
    JOIN horario h ON h.idhorario = oh.idhorario
    JOIN usuario_objetivo uo ON uo.idusuario_objetivo = oh.idusuario_objetivo
    JOIN objetivos o ON o.idobjetivos = uo.idobjetivos
    JOIN categoria c ON c.idcategoria = o.idcategoria
    WHERE uo.idregistro = :id
      AND c.arbol_ind = :arbol
      AND h.dia = :dia
)");
    q2.bindValue(":id", id_usuario);
    q2.bindValue(":arbol", arbol);
    q2.bindValue(":dia", QLocale(QLocale::Spanish).toString(QDate::currentDate(), "dddd").toLower());
    if(q2.exec() && q2.next()) {
        total += q2.value("total_con_horario").toDouble();
    } else {
        QMessageBox::critical(this, "Error", "Error calculando objetivos con horario: " + q2.lastError().text());
    }


    //obtengo cant de obj completados hoy (sin horario)
    double completados= 0.0;
    q.prepare(R"(
        SELECT COUNT(DISTINCT uo.idusuario_objetivo) AS completados
        FROM usuario_objetivo uo
        JOIN objetivos o ON uo.idobjetivos = o.idobjetivos
        JOIN categoria c ON o.idcategoria = c.idcategoria
        JOIN usuario_completacion uc ON uc.idusuario_objetivo = uo.idusuario_objetivo
        WHERE uo.idregistro = :id
          AND c.arbol_ind = :arbol
          AND uc.fecha = CURDATE()
    )");
    q.bindValue(":id", id_usuario);
    q.bindValue(":arbol", arbol);

    if (q.exec() && q.next()) {
        completados += q.value("completados").toDouble();
    } else {
        QMessageBox::critical(this, "Error", "Error obteniendo completados sin horario: " + q.lastError().text());
        return;
    }

    //obtengo cant de obj completados hoy (con horario);
    q.prepare(R"(
        SELECT COUNT(*) AS completados
        FROM objetivo_horario oh
        JOIN usuario_objetivo uo ON uo.idusuario_objetivo = oh.idusuario_objetivo
        JOIN objetivos o ON o.idobjetivos = uo.idobjetivos
        JOIN categoria c ON c.idcategoria = o.idcategoria
        JOIN horario h ON h.idhorario = oh.idhorario
        LEFT JOIN usuario_completacion uc
               ON uc.idobjetivo_horario = oh.idobjetivo_horario
               AND uc.fecha = CURDATE()
        WHERE uo.idregistro = :id
          AND c.arbol_ind = :arbol
          AND h.dia = :dia
          AND uc.idusuario_completacion IS NOT NULL
    )");
    q.bindValue(":id", id_usuario);
    q.bindValue(":arbol", arbol);
    q.bindValue(":dia", QLocale(QLocale::Spanish).toString(QDate::currentDate(), "dddd").toLower());

    if (q.exec() && q.next()) {
        completados += q.value("completados").toDouble();
    } else {
        QMessageBox::critical(this, "Error", "Error obteniendo completados con horario: " + q.lastError().text());
        return;
    }

    double porc_comp = 0.0;
    if(completados > 0.0)
        porc_comp = (completados * 100.0) / total;
    texto_porc += "Porcentaje de " + nom_arbol + ": " + QString::number(porc_comp, 'f', 2) + "%\n";
}

bool perfil::verificar_horario(QTime ini, QTime fin, QString sueno)
{
    //variable en la que guardare la cantidad de horas que duerme
    int horas;
    //si fin es menor que ini, significa que pasa de medianoche
    if (fin < ini)
        horas = (24 * 3600 * 1000 - ini.msecsSinceStartOfDay() + fin.msecsSinceStartOfDay()) / 3600000;
    else
        horas = ini.msecsTo(fin) / 3600000;

    if (horas < 5 || horas > 14) {
        return false;
    }
    QList <QString> lista;
    if(sueno == "entre")
        //guardo en la lista los dias de lunes a viernes
        lista << "lunes" << "martes" << "miercoles" << "jueves" << "viernes";
    else
        //guardo en la lista sabado y domingo
        lista << "sabado" << "domingo";
    QString dias;
    for (int i=0;i<lista.size();i++){
        dias += ":d" + QString::number(i) + ",";
    }
    dias.chop(1);
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulto (db);
    consulto.prepare("SELECT COUNT(*) FROM horario "
                     "WHERE idregistro = :id "
                     "AND dia IN (" + (dias) +
                     ") AND (rango_ini < :fin AND rango_fin > :ini)");
    consulto.bindValue(":id", id_usuario);
    consulto.bindValue(":ini", ini.toString("HH:mm:ss"));
    consulto.bindValue(":fin", fin.toString("HH:mm:ss"));
    for (int i=0;i<lista.size();i++){
        consulto.bindValue(":d" + QString::number(i), lista[i]);
    }
    if (!consulto.exec()){
        QMessageBox::critical(this,"EPIKO", consulto.lastError().text());
        return false;
    }
    if(consulto.next() && consulto.value(0).toInt() >= 1){
        QMessageBox::warning(this, "GUARDA", "El horario que queres ingresar se pisa con alguno ingresado");
        return false;
    }
    return true;
}

