#include "gimnasio.h"
#include "ui_gimnasio.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QPixmap>
gimnasio::gimnasio(int id_usuario,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::gimnasio)
    , iduser(id_usuario)
{
    ui->setupUi(this);
    QPixmap map= QPixmap (":/imagenes/fondo_subsalud.png");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    ui->widget->setVisible(false);
    ui->widget_4->setVisible(false);
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameCatEjercicios("SELECT * FROM categoria_eje", db);
    dameCatEjercicios.exec();
    while (dameCatEjercicios.next()){ //lleno combo d categorias
        ui->combo_musc->addItem(dameCatEjercicios.value(1).toString(), dameCatEjercicios.value(0).toInt());
        //qDebug() << "ID: " << dameCatEjercicios.value(0).toString() << " | NOMBRE: " << dameCatEjercicios.value(1).toString();
    }
    QSqlQuery dameEjercicios (db);
    dameEjercicios.prepare("SELECT e.idejercicio, e.nombreejercicio FROM ejercicio e JOIN categoria_eje ce ON e.idcategoria_eje = ce.idcategoria_eje WHERE idcategoria_eje = 1");
    dameEjercicios.exec(); //lleno combo de ejercicios
    while (dameEjercicios.next()){
        ui->comboBox_2->addItem(dameEjercicios.value(1).toString(), dameEjercicios.value(0).toInt());
    }
    QSqlQuery dameMisDias (db); //agarro los dias de la semana en los cuales el usuario tenga obj "gimnasio"
    dameMisDias.prepare("SELECT DISTINCT h.dia FROM horario h "
                        "JOIN objetivo_horario oh ON oh.idhorario = h.idhorario "
                        "JOIN usuario_objetivo uo ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                        "JOIN objetivos o ON o.idobjetivos = uo.idobjetivos "
                        "WHERE o.idobjetivos = 1 "
                        "AND uo.idregistro = :iduser "
                        "ORDER BY FIELD (h.dia, 'lunes', 'martes', 'miercoles', 'jueves', 'viernes', 'sabado', 'domingo')");
    dameMisDias.bindValue(":iduser", iduser);
    if (!dameMisDias.exec())
        QMessageBox::critical(this, "ERROR", "pepe: " + dameMisDias.lastError().text());
    else while (dameMisDias.next())
            ui->combo_dias->addItem(dameMisDias.value(0).toString()); //y lleno el combo de dias
    nombreDia = ui->combo_dias->currentText();

}

gimnasio::~gimnasio()
{
    delete ui;
}
//COMBO-------------------------------------------------------------------------
void gimnasio::on_comboBox_2_currentIndexChanged(int index)
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameDatos (db);
    dameDatos.prepare("SELECT e.nombreejercicio, ce.nombre_categoria_eje FROM ejercicio e JOIN categoria_eje ce ON e.idcategoria_eje = ce.idcategoria_eje where e.idejercicio = :dato");
    dameDatos.bindValue(":dato", ui->comboBox_2->currentData().toInt());
    if (!dameDatos.exec()){
        QMessageBox::critical(this, "JIUSTONKHEAHO", "tenemos un problema: " + dameDatos.lastError().text());
    } else {
        dameDatos.next();
        nombreEjercicio = dameDatos.value(0).toString();
        nombreCat = dameDatos.value(1).toString();
    }
}
//BOTON "AGREGAR"-------------------------------------------------------------------------
void gimnasio::on_btn_eje_clicked()
{
    int id = ui->comboBox_2->currentData().toInt(); //guardo en "id" el idejercicio
    QSqlDatabase db = QSqlDatabase::database();
    QMessageBox::StandardButton chek;
    chek = QMessageBox::question(this, "Confirmar", "¿Estás seguro de agregar este ejercicio a tu rutina?\nDETALLES:\n\n  Ejercicio: " + nombreEjercicio + "\n  Musculo: " + nombreCat + "\n  Dia: " + ui->combo_dias->currentText(), QMessageBox::Yes | QMessageBox::No);
    if (chek == QMessageBox::Yes) {
        QSqlQuery ver_mios (db);
        ver_mios.prepare("SELECT e.idejercicio " //dame mis ejercicios
                         "FROM ejercicio e "
                         "JOIN rutina r ON r.idejercicio = e.idejercicio "
                         "WHERE r.idregistro = :iduser "
                         "AND r.dia = :dia");
        ver_mios.bindValue(":iduser", iduser);
        ver_mios.bindValue(":dia", nombreDia);
        if(!ver_mios.exec()){
            QMessageBox::critical(this, "TODOMAL", ver_mios.lastError().text());
            return;
        }
        while (ver_mios.next()){
            if(ver_mios.value(0).toInt() == id){ //si el ej q ingresó ya lo tenia agregado, error
                QMessageBox::critical(this, "ERRORR", "No podes ingresar un mismo ejercicio dos veces un mismo dia");
                return;
            }
        }

        QSqlQuery insertObj (db); //agrego en la rutina los datos del ej
        insertObj.prepare("INSERT INTO rutina (idregistro, idejercicio, series_repeticion, dia) VALUES (:iduser, :id, :serep, :dia)");
        insertObj.bindValue(":iduser", iduser);
        insertObj.bindValue(":id", id);
        insertObj.bindValue(":serep", "3x10");
        insertObj.bindValue(":dia", nombreDia);
        if(!insertObj.exec()){
            QMessageBox::critical(this, "ERROR", "error con el insert: " + insertObj.lastError().text());
        } else {
            QMessageBox::information(this, "HECHO", "Ejercicio registrado con éxito.");
            actualizar_table();
        }
    }
}
//TABLE-------------------------------------------------------------------------
void gimnasio::on_tableView_2_clicked(const QModelIndex &index)
{
    ui->widget_4->setVisible(true);
    ui->widget->setVisible(false);
    int fila = index.row();
    const QAbstractItemModel* modelo = index.model();
    QVariant indice = modelo->data(modelo->index(fila,0), Qt::DisplayRole);
    ideje = indice.toInt();
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameDatos (db); //select para llenar los label del costado
    dameDatos.prepare("SELECT e.nombreejercicio, ce.nombre_categoria_eje, r.series_repeticion "
                      "FROM rutina r JOIN ejercicio e ON r.idejercicio = e.idejercicio "
                      "JOIN categoria_eje ce ON ce.idcategoria_eje = e.idcategoria_eje "
                      "WHERE e.idejercicio = :dato AND r.dia = :dia");
    dameDatos.bindValue(":dato", ideje);
    dameDatos.bindValue(":dia", nombreDia);
    dameDatos.exec();
    if (!dameDatos.next()){
        QMessageBox::critical(this, "JIUSFDEOMNOsdTON", "tenemos un problema: " + dameDatos.lastError().text());
    } else {
        ui->nom_3->setText(dameDatos.value(0).toString());
        ui->musc_2->setText(dameDatos.value(1).toString());
        ui->serep->setText(dameDatos.value(2).toString());
    }
}
//BOTON "ELIMINAR"-------------------------------------------------------------------------
void gimnasio::on_pushButton_clicked()
{
    ui->widget->setVisible(false);
    QSqlDatabase db = QSqlDatabase::database();
    QMessageBox::StandardButton chek;
    chek = QMessageBox::question(this, "Confirmar", "¿Estás seguro de eliminar este objetivo?", QMessageBox::Yes | QMessageBox::No);
    if (chek == QMessageBox::Yes) {
        QSqlQuery borrandoObj (db); //borra :V
        borrandoObj.prepare("DELETE FROM rutina WHERE idejercicio = :id AND idregistro = :iduser AND dia = :dia");
        borrandoObj.bindValue(":id", ideje);
        borrandoObj.bindValue(":iduser", iduser);
        borrandoObj.bindValue(":dia", nombreDia);
        if (!borrandoObj.exec()){
            QMessageBox::critical(this, "ERROR", "error borrando registro: " + borrandoObj.lastError().text());
        } else {
            QMessageBox::information(this, "HECHO", "Registro borrado con éxito.");
            actualizar_table();
        }
    }
}
//ACTUALIZARÁ EL TABLE-------------------------------------------------------------------------
void gimnasio::actualizar_table()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulta (db);
    consulta.prepare("SELECT e.idejercicio as Indice, e.nombreejercicio as Ejercicio, ce.nombre_categoria_eje as Músculo "
                     "FROM ejercicio e "
                     "JOIN categoria_eje ce ON e.idcategoria_eje = ce.idcategoria_eje "
                     "JOIN rutina r ON r.idejercicio = e.idejercicio "
                     "WHERE r.idregistro = :iduser "
                     "AND r.dia = :dia");
    consulta.bindValue(":iduser", iduser);
    consulta.bindValue(":dia", nombreDia);
    consulta.exec();
    QSqlQueryModel *modelo = new QSqlQueryModel;
    modelo->setQuery(std::move(consulta));

    ui->tableView_2->setModel(modelo);

}



void gimnasio::on_combo_dias_currentTextChanged(const QString &arg1)
{
    ui->widget_4->setVisible(false);
    nombreDia = arg1; //guarda en "nombreDia" el dia actuañ del combo
    actualizar_table();
}


void gimnasio::on_combo_musc_currentIndexChanged(int index)
{
    nombreCat = ui->combo_musc->currentText();
    ui->comboBox_2->clear(); //limpio el combo de ej
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameEjercicios (db);
    dameEjercicios.prepare("SELECT e.idejercicio, e.nombreejercicio FROM ejercicio e JOIN categoria_eje ce ON e.idcategoria_eje = ce.idcategoria_eje WHERE ce.idcategoria_eje = :id");
    dameEjercicios.bindValue(":id", ui->combo_musc->currentData().toInt());
    if(!dameEjercicios.exec()){
        QMessageBox::critical(this, "ERROR", "error mostrando estos datos: " + dameEjercicios.lastError().text());
        return;
    }
    while (dameEjercicios.next()){//y lo lleno con los ej correspondientes ala nueva categoira
        ui->comboBox_2->addItem(dameEjercicios.value(1).toString(), dameEjercicios.value(0).toInt());
    }
}


//BTN "modifica"
void gimnasio::on_pushButton_2_clicked()
{
    ui->widget->setVisible(true);
    ui->spinBox->setValue(3);
    ui->spinBox_2->setValue(10);
}

//BTN cnacelar
void gimnasio::on_pushButton_4_clicked()
{
    ui->widget->setVisible(false);
    ui->spinBox->setValue(3);
    ui->spinBox_2->setValue(10);
}

//BTN "confirmar"
void gimnasio::on_pushButton_3_clicked()
{
    int series = ui->spinBox->value();
    int repes = ui->spinBox_2->value();
    if (2 > series || series > 4 || 6 > repes || repes > 15){ //chequeo que sean valores coherentes y si no, le aviso
        QMessageBox::StandardButton chek;
        chek = QMessageBox::question(this, "Confirmar", "Alguno de los valores ingresados se pasa de los límites que recomendamos (entre 2 y 4 series, de entre 6-15 repeticiones). ¿Modificar de todas formas?", QMessageBox::Yes | QMessageBox::No);
        if (chek == QMessageBox::No) { //si el user se arrepiente, no hace naada
            return;
        }
    }
    QString serep = QString::number(series) + "x" + QString::number(repes); //creo el str de sereis_repeticiones
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery actualizo (db);//y hago el update corresponidente
    actualizo.prepare("UPDATE rutina SET series_repeticion = :serep WHERE idejercicio = :ideje AND idregistro = :iduser AND dia = :dia");
    actualizo.bindValue(":serep", serep);
    actualizo.bindValue(":ideje", ideje);
    actualizo.bindValue(":iduser", iduser);
    actualizo.bindValue(":dia", nombreDia);
    if (!actualizo.exec()){
        QMessageBox::information(this, "ERROR", "aca: " + actualizo.lastError().text());
        return;
    }
    QMessageBox::information(this,"Hecho", "Registro modificado correctamente");
    ui->widget->setVisible(false);
    actualizar_table();
}


//BTN genera rutina automatica
void gimnasio::on_pushButton_5_clicked()
{
    QMessageBox::StandardButton chek;
    chek = QMessageBox::question(this, "Confirmar", "Esto va a borrar todos los ejercicios que hayan sido registrados. ¿Desea continuar?", QMessageBox::Yes | QMessageBox::No);
    if (chek == QMessageBox::Yes) { //le pregunta si quiere, ya que esto borra cualquier registro previo
        QSqlDatabase db = QSqlDatabase::database();
        QSqlQuery borrandoRutin(db); //limpio todos los ejercicios asociados al user
        borrandoRutin.prepare("DELETE FROM rutina WHERE idregistro = :iduser");
        borrandoRutin.bindValue(":iduser", iduser);
        if (!borrandoRutin.exec()){
            QMessageBox::critical(this,"problemon", "aqi: " + borrandoRutin.lastError().text());
            return;
        }

        QSqlQuery dameDias(db);

        dameDias.prepare("SELECT DISTINCT h.dia FROM horario h " //agarro los dias en que el usuario tenga gym
                         "JOIN objetivo_horario oh ON oh.idhorario = h.idhorario "
                         "JOIN usuario_objetivo uo ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                         "JOIN objetivos o ON o.idobjetivos = uo.idobjetivos "
                         "WHERE o.idobjetivos = 1 AND uo.idregistro = :iduser "
                         "ORDER BY FIELD (h.dia, 'lunes', 'martes', 'miercoles', 'jueves', 'viernes', 'sabado', 'domingo')");
        dameDias.bindValue(":iduser", iduser);
        int cantDias = 0;
        QStringList diasUsuario;
        if (!dameDias.exec()) {
            QMessageBox::critical(this, "ERROR", "Error al buscar días: " + dameDias.lastError().text());
            return;
        }
        while (dameDias.next()){
            cantDias ++; //voy guardando en cantdias la cant d dias :V
            diasUsuario.append(dameDias.value(0).toString()); //y en una lista el nombre del dia
        }

        if (cantDias < 2) { //para que no se pase de lanza
            QMessageBox::warning(this, "Atención", "Necesitás tener al menos 2 días de gym para generar una rutina.");
            return;
        }
        if (cantDias > 6) {
            QMessageBox::warning(this, "Atención", "No se pueden generar rutinas para más de 6 días.");
            return;
        }

        QMap<int, QList<int>> rutinas; // aca estoy generando una especie de matriz en la q agrupo los idejercicio segun la cantidad de dias

        rutinas[2] = {2,9,11,17,22, 26,29,30,35,39};
        rutinas[3] = {2,9,11,17,22, 26,29,30,35,39, 2,9,11,17,22};
        rutinas[4] = {2,9,11,17,22, 26,29,30,35,39, 2,9,11,17,22, 26,29,30,35,39};
        rutinas[5] = {1,2,3,11,22, 9,8,16,19,42, 26,29,30,35,39, 1,2,3,11,22, 9,8,16,19,42};
        rutinas[6] = {1,2,3,11,22, 9,8,16,19,42, 26,29,30,35,39, 1,2,3,11,22, 9,8,16,19,42, 26,29,30,35,39};

        QList<int> ejerciciosSeleccionados = rutinas[cantDias]; // y aca guardo la lista que me sirva a mi de esas 4 listas ya definidas, dependiendo de "cantDias"

        int indiceEjercicio = 0;
        for (int i = 0; i < cantDias; i++) {
            QString diaActual = diasUsuario.at(i); //agarro de la lista de dias, el dia en posicion "i"

            //5 ejercicios por dia
            for (int j = 0; j < 5; j++) {
                int idejercicio = ejerciciosSeleccionados.at(indiceEjercicio++); //aca agarro, de la lista que pickie desde el "map", cada uno de los id con el for
                QSqlQuery inserto(db);
                inserto.prepare("INSERT INTO rutina (idregistro, idejercicio, series_repeticion, dia) "
                                "VALUES (:iduser, :idEje, :serep, :dia)");
                inserto.bindValue(":iduser", iduser);
                inserto.bindValue(":idEje", idejercicio);
                inserto.bindValue(":serep", "3x10");
                inserto.bindValue(":dia", diaActual);

                if (!inserto.exec()) {
                    QMessageBox::critical(this, "ERROR", "Error insertando rutina: " + inserto.lastError().text());
                    return;
                }
            }
        }

        QMessageBox::information(this, "Éxito", "Rutina generada correctamente para " + QString::number(cantDias) + " días.");
        actualizar_table();
    }
}

