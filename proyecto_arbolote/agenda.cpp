#include "agenda.h"
#include "ui_agenda.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QMdiArea>
#include <QCloseEvent>
#include <QTimeEdit>
#include <QTime>
#include <QDebug>
#include <QPixmap>
agenda::agenda(int id_usuario,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::agenda)
    ,id_usuario(id_usuario)
{
    ui->setupUi(this);
    //pongo fondo
    QPixmap map= QPixmap (":/imagenes/fondo_mdi.jpeg");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    idmod=-1;          //asigno a como si no hubiera seleccionado ningun objetivo a modificar
    idobj = -1;
    ui->modificar->setVisible(false);     //oculto modificar
    strfecha= "domingo";                  //asigno la fecha del combobox en texto
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulta(db);
    consulta.prepare("SELECT idhorario as Indice, rango_ini AS inicio,rango_fin AS fin, descripcion FROM horario WHERE idregistro= :dato1 AND dia=:dato2 AND idhorario NOT IN (SELECT idhorario FROM objetivo_horario)");
    consulta.bindValue(":dato1", id_usuario);
    consulta.bindValue(":dato2", strfecha);
    consulta.exec();
    QSqlQueryModel *modelo = new QSqlQueryModel;
    modelo->setQuery(std::move(consulta));
    ui->tableView->setModel(modelo);
}

agenda::~agenda()
{
    delete ui;
}
//INGRESO LOS HORARIOS EN EL DIA CORRESPONDIENTE------------------------------------------------------------------------
void agenda::on_pushButton_clicked()
{
    if(ui->desc->text()=="Dormision"){
        QMessageBox::warning(this,"tramposo","No puede tener esa descrpicion");
        return;
    }
    QSqlDatabase db = QSqlDatabase::database();
    QString rango_ini = ui->timeEdit->time().toString("HH:mm:ss");
    QString rango_fin = ui->timeEdit_2->time().toString("HH:mm:ss");

    //verifico que el horario no esté invertido
    if (ui->timeEdit->time() >= ui->timeEdit_2->time()) {
        QMessageBox::warning(this, "Error", "La hora de inicio debe ser menor que la hora de fin.");
        return;
    }

    //compruebo si ya existe un horario que se solape
    QSqlQuery check(db);
    check.prepare(
        "SELECT COUNT(*) "
        "FROM horario "
        "WHERE idregistro = :id "
        "AND (dia = :dia OR dia = :sueno) "
        "AND ("
        "   (rango_ini < rango_fin AND :nuevo_ini < rango_fin AND :nuevo_fin > rango_ini) "
        "   OR "
        "   (rango_ini > rango_fin AND ("
        "       (:nuevo_ini < '23:59:59' AND :nuevo_fin > rango_ini) "
        "       OR "
        "       (:nuevo_ini < rango_fin AND :nuevo_fin > '00:00:00') "
        "   ))"
        ")"
        );  //detalles: es medio complejo la comparacion de horarios porque si
    //el r_ini fuese del dia anterior, debe cambiar la comparacion
    check.bindValue(":id", id_usuario);
    check.bindValue(":dia", strfecha);
    check.bindValue(":nuevo_ini", rango_ini);
    check.bindValue(":nuevo_fin", rango_fin);
    //determino si es finde o es dia de semana
    if(strfecha == "sabado" || strfecha == "domingo")
        check.bindValue(":sueno", "fin");
    else
        check.bindValue(":sueno", "entre");

    if (!check.exec()) {
        QMessageBox::critical(this, "Error SQL", "No se pudo verificar superposición: " + check.lastError().text());
        return;
    }

    if (check.next() && check.value(0).toInt() > 0) {   //verifico si se solapa con otro horario
        QMessageBox::warning(this, "Horario duplicado",
                             "El rango de horas que intentas registrar se superpone con otro horario existente.");
        return;
    }

    //si no hay solapamientos, inserto el nuevo horario
    QSqlQuery insert(db);
    insert.prepare("INSERT INTO horario (idregistro, rango_ini, rango_fin, dia, descripcion) "
                   "VALUES (:id, :ini, :fin, :dia, :descripcion)");
    insert.bindValue(":id", id_usuario);
    insert.bindValue(":ini", rango_ini);
    insert.bindValue(":fin", rango_fin);
    insert.bindValue(":dia", strfecha);
    insert.bindValue(":descripcion", ui->desc->text());

    if (!insert.exec()) {
        QMessageBox::critical(this, "Error", "No se logró cargar el horario: " + insert.lastError().text());
        return;
    }

    QMessageBox::information(this, "Éxito", "Se logró cargar el horario correctamente.");

    //actualizo la tabla
    QSqlQuery consulta(db);
    consulta.prepare("SELECT idhorario as Indice, rango_ini AS inicio,rango_fin AS fin, descripcion FROM horario WHERE idregistro= :dato1 AND dia=:dato2 AND idhorario NOT IN (SELECT idhorario FROM objetivo_horario)");
    consulta.bindValue(":dato1", id_usuario);
    consulta.bindValue(":dato2", strfecha);
    if (!consulta.exec()) {
        QMessageBox::critical(this, "Error", "Error al actualizar la tabla: " + consulta.lastError().text());
        return;
    }

    auto *modelo = new QSqlQueryModel;
    modelo->setQuery(std::move(consulta));
    ui->tableView->setModel(modelo);
}




//ACTUALIZO TABLEVIEW DE MIS HORARIOS-----------------------------------------------------
void agenda::on_comboBox_currentIndexChanged(int index)
{
    idobj = -1;
    strfecha= ui->comboBox->currentText();    //asigno el texto del combobox a la variable
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulta(db);
    consulta.prepare("SELECT idhorario AS Indice, rango_ini AS inicio,rango_fin AS fin, descripcion FROM horario WHERE idregistro= :dato1 AND dia=:dato2 AND idhorario NOT IN (SELECT idhorario FROM objetivo_horario)");
    consulta.bindValue(":dato1", id_usuario);
    consulta.bindValue(":dato2", strfecha);
    if(!consulta.exec()){
        QMessageBox::critical(this,"hay un error...en algo",consulta.lastError().text());

    }else
    {
        QSqlQueryModel *modelo = new QSqlQueryModel;
        modelo->setQuery(std::move(consulta));
        ui->tableView->setModel(modelo);
    }
}
    //OBTENGO ID DE LA FILA PRESIONADA EN TABLEVIEW----------------------------------
    void agenda::on_tableView_clicked(const QModelIndex &index)
    {
        QSqlDatabase db = QSqlDatabase::database();
        int fila = index.row();
        const QAbstractItemModel* model = index.model();
        QVariant indice = model->data(model->index(fila, 0), Qt::DisplayRole);
        idobj = indice.toInt();
        qDebug() << QString::number(idobj);
        QSqlQuery consulta (db); //me da la descripcion, y la pongo en el linedit
        consulta.prepare("SELECT descripcion, rango_ini, rango_fin FROM horario WHERE idhorario = :id");
        consulta.bindValue(":id", idobj);
        if (!consulta.exec() || !consulta.next()){
            QMessageBox::critical(this,"ERROR", "sql: " + consulta.lastError().text());
        } else {
            ui->desc->setText(consulta.value(0).toString());
            ui->timeEdit->setTime(consulta.value(1).toTime());
            ui->timeEdit_2->setTime(consulta.value(2).toTime());
        }
    }

    //ELIMINO HORARIO DE USUARIO DEL TABLEVIEW---------------------------------------------------------------
    void agenda::on_pushButton_2_clicked()
    {
        if(idobj == -1){
            QMessageBox::critical(this,"ERROR", "Debe seleccionar un registro primero");
            return;
        }
        QSqlDatabase db = QSqlDatabase::database();
        QSqlQuery consulta2(db);
        consulta2.prepare("DELETE FROM horario WHERE idhorario=:dato1");
        consulta2.bindValue(":dato1", idobj);
        if(consulta2.exec()){
            QMessageBox::information(this,"Eliminado","Se elimino con exito su horario");
        }else{
            QMessageBox::information(this,"¡Error!","No se pudo eliminar");
        }

    QSqlQuery consulta(db);                                   //actualizo tableview
    consulta.prepare("SELECT idhorario AS Indice, rango_ini AS inicio,rango_fin AS fin, descripcion FROM horario WHERE idregistro= :dato1 AND dia=:dato2 AND idhorario NOT IN (SELECT idhorario FROM objetivo_horario)");
    consulta.bindValue(":dato1", id_usuario);
    consulta.bindValue(":dato2", strfecha);
    if(!consulta.exec()){
        QMessageBox::critical(this,"hay un error...en algo",consulta.lastError().text());

    }else
    {
        ui->desc->clear();
        QSqlQueryModel *modelo = new QSqlQueryModel;
        modelo->setQuery(std::move(consulta));
        ui->tableView->setModel(modelo);
    }
}
    //BOTON PARA MODIFICAR HORARIOS DE OBJETIVOS-----------------------------------------------------------------------
    void agenda::on_pushButton_5_clicked()
    {
        if(idmod!=-1){
        ui->modificar->setVisible(true);
        QSqlDatabase db = QSqlDatabase::database();
        QSqlQuery a(db);
        a.prepare("SELECT o.idobjetivos AS Indice,o.nombreobjetivo AS Objetivo,o.valor AS Puntaje, c.nombrecategoria as Categoria, h.rango_ini as Inicio, h.rango_fin as Fin "
                  "FROM categoria c "
                  "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                  "JOIN usuario_objetivo uo ON uo.idobjetivos = o.idobjetivos "
                  "JOIN objetivo_horario oh ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                  "JOIN horario h ON h.idhorario = oh.idhorario "
                  "WHERE oh.idobjetivo_horario = :dato1");
        a.bindValue(":dato1", idmod);
        if(!a.exec()){
            QMessageBox::critical(this,"No se ejecuto:",a.lastError().text());
        }
        if(!a.next()){
            QMessageBox::critical(this,"No se ejecuto2:",a.lastError().text());
        }
        ini= a.value(4).toString();

        QTime inir= QTime::fromString(ini,"HH:mm:ss");
        fin= a.value(5).toString();

        QTime finr= QTime::fromString(fin,"HH:mm:ss");
        ui->timeEdit_3->setTime(inir);
        ui->timeEdit_4->setTime(finr);


    }else{
        QMessageBox::critical(this,"¡Error!","Debe seleccionar un objetivo a modificar");
    }
}

    //OBTENGO ID DE HORARIO DE OBJETIVO A MODIFICAR DEL TABLEVIEW_2---------------------------------
    void agenda::on_tableView_2_clicked(const QModelIndex &index)
    {
        int fila = index.row();
        const QAbstractItemModel* model = index.model();
        QVariant indice = model->data(model->index(fila, 0), Qt::DisplayRole);
        idmod = indice.toInt();
    }

    //OBTENGO DIA DEL COMBOBOX_2 PARA ACTUALIZAR TABLEVIEW_2---------------------------
    void agenda::on_comboBox_2_currentIndexChanged(int index)
    {
        strfecha2= ui->comboBox_2->currentText();
        QSqlDatabase db = QSqlDatabase::database();

        QSqlQuery consulta(db);
        consulta.prepare("SELECT oh.idobjetivo_horario as Indice,o.nombreobjetivo AS Nombre,o.valor AS Puntaje, c.nombrecategoria AS Categoria, h.rango_ini AS Inicio, h.rango_fin AS Fin "
                         "FROM categoria c "
                         "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                         "JOIN usuario_objetivo uo ON uo.idobjetivos = o.idobjetivos "
                         "JOIN objetivo_horario oh ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                         "JOIN horario h ON h.idhorario = oh.idhorario "
                         "WHERE h.dia=:dato2 AND uo.idregistro = :dato1");
        consulta.bindValue(":dato1", id_usuario);
        consulta.bindValue(":dato2", strfecha2);
        if(!consulta.exec()){
            QMessageBox::critical(this,"hay un error...en algo",consulta.lastError().text());

        }else{
            QSqlQueryModel *modelo = new QSqlQueryModel;
            modelo->setQuery(std::move(consulta));
            ui->tableView_2->setModel(modelo);
        }

    }

    //MODIFICO HORARIO DE OBJETIVO------------------------------------------------------------
    void agenda::on_pushButton_6_clicked()
    {
        QSqlDatabase db = QSqlDatabase::database();
        QSqlQuery consulta(db);
        consulta.prepare("SELECT rango_ini,rango_fin,descripcion FROM horario WHERE idregistro= :dato1 AND (dia=:dato2 OR dia=:dato3) AND idhorario != (select idhorario from objetivo_horario where idobjetivo_horario = :idhora)");
        consulta.bindValue(":dato1", id_usuario);          //consulta posee todos los horarios de este dia del usuario
        consulta.bindValue(":dato2", strfecha2);
        consulta.bindValue(":idhora", idmod);
        if (strfecha2 == "sabado" || strfecha2 == "domingo"){
            consulta.bindValue(":dato3", "fin");
        } else {
            consulta.bindValue(":dato3", "entre");
        }
        if(!consulta.exec()){
            QMessageBox::critical(this,"1hay un error...en algo",consulta.lastError().text());

        }else{
            QSqlQuery a(db);
            a.prepare("SELECT o.idobjetivos,o.nombreobjetivo,o.valor, c.nombrecategoria, h.rango_ini, h.rango_fin "
                      "FROM categoria c "
                      "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                      "JOIN usuario_objetivo uo ON uo.idobjetivos = o.idobjetivos "
                      "JOIN objetivo_horario oh ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                      "JOIN horario h ON h.idhorario = oh.idhorario "
                      "WHERE oh.idobjetivo_horario = :dato1");
            a.bindValue(":dato1", idmod);                                 //obtengo los horarios del objetivo a modificar
            if(!a.exec()){
                QMessageBox::critical(this,"No se ejecuto:",a.lastError().text());
            }
            if(!a.next()){
                QMessageBox::critical(this,"No se ejecuto2:",a.lastError().text());
            }
            ini= a.value(4).toString();
            fin= a.value(5).toString();
            QTime ini_ingresado= ui->timeEdit_3->time();
            QTime fin_ingresado= ui->timeEdit_4->time();
            bool ban=false;
            bool ban_2=false;
            qDebug()<< "dia:" << strfecha2;
            qDebug()<< "inicio:" << ini;
            qDebug()<< "final:" << fin;
            qDebug() << "Ejecuto consulta..." << consulta.lastQuery();
            qDebug() << "Tiene resultados?" << consulta.next();
            consulta.previous();
            QString descripcion;
            while(consulta.next() && (ban==false || ban_2==false)){

                QString ini_usu= consulta.value(0).toString();
                QString fin_usu= consulta.value(1).toString();
                QTime ini_us= QTime::fromString(ini_usu,"HH:mm:ss");
                QTime fin_us=QTime::fromString(fin_usu,"HH:mm:ss");
                qDebug()<< "ini regis:" << ini_us;
                qDebug()<< "final regis:" << fin_us;

                QTime ini_registrado=QTime::fromString(ini,"HH:mm:ss");
                QTime fin_registrado=QTime::fromString(fin,"HH:mm:ss");

                int duracionMinutos_ing = ini_ingresado.msecsTo(fin_ingresado) / 60000;
                int duracionMinutos_reg = ini_registrado.msecsTo(fin_registrado) / 60000;

                if (duracionMinutos_reg != duracionMinutos_ing){      //el usuario al cambiar la duracion del objetivo se le avisa
                    ban_2=true;
                    descripcion = consulta.value(2).toString();
                    //si el horario cambiado de objetivo ingresado se solapa con algun horario del usuario
                } if((ini_ingresado>=ini_us && ini_ingresado<=fin_us) || (fin_ingresado>=ini_us && fin_ingresado<=fin_us) || (ini_ingresado<=ini_us && fin_ingresado>fin_us)){
                    ban=true;
                    descripcion = consulta.value(2).toString();
                }
                qDebug()<<"vuelta"<<consulta.value(0) << "||" << consulta.value(1) <<": "<< consulta.value(2);
            }
            qDebug()<< "ingresado inicio" << ini_ingresado;
            qDebug()<< "ingresado final:" << fin_ingresado;

            qDebug()<<"valor ban: "<<ban;
            qDebug()<<"valor ban2: "<<ban_2;
            if (descripcion == "Dormision" && ban){
                QMessageBox::warning(this,"Alto", "Este horario se pisa con tu horario de sueño.\nHacé las modificaciones necesarias para continuar");
                return;
            }
            if(ban_2 && ban){
                //comienzo a dar los avisos
                QMessageBox::StandardButton chek;
                chek = QMessageBox::question(this,"Confirmar","Esta por aumentar la duracion del objetivo y se le sobrepone con sus horarios ocupado (" + descripcion + ")",QMessageBox::Yes | QMessageBox::No);
                if(chek == QMessageBox::Yes){
                    actualizando_horario(ini_ingresado,fin_ingresado);

                }
            } else if (ban){
                QMessageBox::StandardButton chek;
                chek = QMessageBox::question(this,"Confirmar","Este horario se sobrepone con otro (" + descripcion + ")\nDesea ingresarlo de todas formas?",QMessageBox::Yes | QMessageBox::No);
                if(chek == QMessageBox::Yes){
                    actualizando_horario(ini_ingresado,fin_ingresado);
                }

            } else if (ban_2){

                QMessageBox::StandardButton chek;
                chek = QMessageBox::question(this,"Confirmar","La duracion de su objetivo cambio ¿are you sure?",QMessageBox::Yes | QMessageBox::No);
                if(chek == QMessageBox::Yes){
                    actualizando_horario(ini_ingresado,fin_ingresado);
                    ui->modificar->setVisible(false);
                }
            }else{
                actualizando_horario(ini_ingresado,fin_ingresado);
            }
        }


    }

    //ACTUALIZO LOS HORARIOS--------------------------------------------------------------------------------
    void agenda::actualizando_horario(QTime inicio, QTime final)
    {
        QSqlDatabase db = QSqlDatabase::database();
        QSqlQuery mod(db);
        mod.prepare("UPDATE horario SET rango_ini= :ri, rango_fin=:rf WHERE idhorario= "
                    "(select idhorario from objetivo_horario where idobjetivo_horario = :id)");
        mod.bindValue(":id", idmod);
        mod.bindValue(":ri", inicio);
        mod.bindValue(":rf", final);
        if(!mod.exec()){
            QMessageBox::critical(this,"2hay un error...en algo","ERROR:" + mod.lastError().text());
        }else{
            QMessageBox::information(this,"¡Exito!", "Se modifico correctamente.");
        }

}



void agenda::on_pushButton_3_clicked()
{

    if(idobj == -1){
        QMessageBox::critical(this,"ERROR", "Debe seleccionar un registro primero");
        return;
    }
    QString nueva_desc = ui->desc->text();
    if(nueva_desc=="Dormision"){
        QMessageBox::warning(this,"tramposo","No puede tener esa descrpicion");
        return;
    }
    QString rango_ini = ui->timeEdit->time().toString("HH:mm");
    QString rango_fin = ui->timeEdit_2->time().toString("HH:mm");
    QSqlDatabase db = QSqlDatabase::database();
    //verifico que el horario no esté invertido
    if (ui->timeEdit->time() >= ui->timeEdit_2->time()) {
        QMessageBox::warning(this, "Error", "La hora de inicio debe ser menor que la hora de fin.");
        return;
    }
    //compruebo si ya existe un horario que se solape
    QSqlQuery check(db);
    check.prepare(
        "SELECT COUNT(*) "
        "FROM horario "
        "WHERE idregistro = :id "
        "AND dia = :dia "
        "AND (:nuevo_ini < rango_fin AND :nuevo_fin > rango_ini) "
        "AND idhorario != :idhora"
        );
    check.bindValue(":id", id_usuario);
    check.bindValue(":dia", strfecha);
    check.bindValue(":nuevo_ini", rango_ini);
    check.bindValue(":nuevo_fin", rango_fin);
    check.bindValue(":idhora", idobj);

    if (!check.exec()) {
        QMessageBox::critical(this, "Error SQL", "No se pudo verificar superposición: " + check.lastError().text());
        return;
    }

    if (check.next() && check.value(0).toInt() > 0) {   //verifico si se solapa con otro horario
        QMessageBox::warning(this, "Horario duplicado",
                             "El rango de horas que intentas registrar se superpone con otro horario existente.");
        return;
    }

    //si no hay solapamientos, actualizo el horario
    QSqlQuery insert(db);
    insert.prepare("UPDATE horario SET "
                   "rango_ini = :ini, rango_fin = :fin, "
                   "descripcion = :descripcion "
                   "WHERE idhorario = :idhora");
    insert.bindValue(":ini", rango_ini);
    insert.bindValue(":fin", rango_fin);
    insert.bindValue(":descripcion", nueva_desc);
    insert.bindValue(":idhora", idobj);
    if (!insert.exec()) {
        QMessageBox::critical(this, "Error", "No se logró cargar el horario: " + insert.lastError().text());
        return;
    }

    QMessageBox::information(this, "Éxito", "Se logró cargar el horario correctamente.");

    //actualizo la tabla
    QSqlQuery consulta(db);
    consulta.prepare("SELECT idhorario as Indice, rango_ini AS inicio,rango_fin AS fin, descripcion FROM horario WHERE idregistro= :dato1 AND dia=:dato2 AND idhorario NOT IN (SELECT idhorario FROM objetivo_horario)");
    consulta.bindValue(":dato1", id_usuario);
    consulta.bindValue(":dato2", strfecha);
    if (!consulta.exec()) {
        QMessageBox::critical(this, "Error", "Error al actualizar la tabla: " + consulta.lastError().text());
        return;
    }

    auto *modelo = new QSqlQueryModel;
    modelo->setQuery(std::move(consulta));
    ui->tableView->setModel(modelo);
}

