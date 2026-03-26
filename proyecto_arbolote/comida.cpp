#include "comida.h"
#include "ui_comida.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QDate>
#include <QPixmap>
comida::comida(int id_usuario, int idobj_comida, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::comida)
    , iduser(id_usuario)
    , idobj_comida(idobj_comida)
{
    ui->setupUi(this);
    ui->widget->setVisible(false); //oculto lo innecesario
    QPixmap map= QPixmap (":/imagenes/fondo_subsalud.png");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    //actualizo el table de miscomidas
    modelo = new QSqlQueryModel;
    actualizar_table();
    ui->tableView->setModel(modelo);

    switch (idobj_comida){ //revisar, depende de como esté ingresado en la bdd PD NO ES NECESARIO DE MOMENTO
    case 1:
        obj_comida = "defincion";
        break;
    case 2:
        obj_comida = "volumen";
        break;
    }
    //llenamos combo de comidas
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameComidas("SELECT nombre_comida, idcomidas FROM comidas ORDER BY nombre_comida DESC",db);
    if(!dameComidas.exec()){
        QMessageBox::critical(this,"ERROR", "problemasmentales: " + dameComidas.lastError().text());
    } else while(dameComidas.next()){
            ui->comboBox->addItem(dameComidas.value(0).toString(), dameComidas.value(1).toInt());
        }
    //llenamos el label que muestra el obj del usuario
    QSqlQuery dameObjNutricion (db);
    dameObjNutricion.prepare("SELECT * FROM objetivo_nutricion WHERE idregistro = :iduser");
    dameObjNutricion.bindValue(":iduser", iduser);
    if(!dameObjNutricion.exec()){
        QMessageBox::critical(this,"ERROR", "estas en problemas: " + dameObjNutricion.lastError().text());
    } else {
        dameObjNutricion.next();
        obj_prote = dameObjNutricion.value(1).toFloat();
        obj_grasa = dameObjNutricion.value(2).toFloat();
        obj_carbo = dameObjNutricion.value(3).toFloat();
        float calorias = (obj_prote * 4) + (obj_carbo * 4) + (obj_grasa * 9);
        QString str_objetivo = "CALORIAS: " + QString::number(calorias)
                               + "\nProteína: " + QString::number(obj_prote) +
                               "  Grasa: " + QString::number(obj_grasa) + "  Carbohidratos: " + QString::number(obj_carbo);

        ui->label_12->setText(str_objetivo);
    }
    chequeo_fechas();
}

comida::~comida()
{
    delete ui;
}
//BOTON "AGREGAR"-------------------------------------------------------------------------
void comida::on_btn_comida_clicked()
{
    int id = ui->comboBox->currentData().toInt();
    float peso = ui->horizontalSlider->value();
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery inserto (db); //insertara en "registro_comida" los datos de la comida seleccionada
    inserto.prepare("INSERT INTO registro_comida (idregistro, fecha, idcomidas, proteina, grasa, carbohidrato, ing_manual, nombre_comida)"
                    " SELECT :iduser as idregistro, CURDATE() as fecha, idcomidas,"
                    " proteina * (:peso) as proteina, grasa * (:peso) as grasa, carbohidrato * (:peso) as carbohidrato, 0 as ing_manual, nombre_comida"
                    " FROM comidas"
                    " WHERE idcomidas = :id");
    inserto.bindValue(":id", id);
    inserto.bindValue(":iduser", iduser);
    inserto.bindValue(":peso", peso/100.0);
    if(!inserto.exec()){
        QMessageBox::critical(this, "ERROR", "Hubo un error ingresando los datos: " + inserto.lastError().text());
    } else {
        QMessageBox::information(this, "HECHO", "Ya se ingresó el registro de su comida");
        actualizar_table();
    }
}

//COMBO ARRIBA IZQ-------------------------------------------------------------------------
void comida::on_comboBox_currentIndexChanged(int index)
{
    ui->widget->setVisible(true); //muestra la desc del alimento
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameDatos (db);
    dameDatos.prepare("SELECT * FROM comidas WHERE idcomidas = :dato");
    dameDatos.bindValue(":dato", ui->comboBox->currentData().toInt());
    if (!dameDatos.exec()){
        QMessageBox::critical(this, "JIUSTON", "tenemos un problema: " + dameDatos.lastError().text());
    } else {
        dameDatos.next();
        ui->nom->setText(dameDatos.value(1).toString());
        ui->prote->setText(dameDatos.value(2).toString());
        ui->grasa->setText(dameDatos.value(3).toString());
        ui->carbo->setText(dameDatos.value(4).toString());
        float calorias = dameDatos.value(2).toFloat() * 4.0 + dameDatos.value(3).toFloat() * 9.0 + dameDatos.value(4).toFloat() * 4.0;
        ui->cal->setText(QString::number(calorias));
    }
}
//ACTUALIZA TABLE-------------------------------------------------------------------------
void comida::actualizar_table()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulta (db);
    consulta.prepare("SELECT idregistro_comida AS indice, proteina, carbohidrato, grasa, nombre_comida AS Alimento, fecha, (proteina * 4 + carbohidrato * 4 + grasa * 9) AS calorias "
                     "FROM registro_comida "
                     "WHERE idregistro = :iduser"
                     " ORDER BY fecha DESC");
    consulta.bindValue(":iduser", iduser);
    consulta.exec();
    modelo->setQuery(std::move(consulta));

}

void comida::chequeo_fechas()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery control(db);
    //agarro la ultima fecha de la que se tenga registro de uc
    control.prepare("SELECT uc.fecha FROM usuario_completacion uc JOIN "
                    "usuario_objetivo uo ON uc.idusuario_objetivo = uo.idusuario_objetivo "
                    "JOIN objetivos o ON o.idobjetivos = uo.idobjetivos "
                    "JOIN categoria c ON c.idcategoria = o.idcategoria "
                    "WHERE uo.idregistro = :id "
                    "AND c.nombrecategoria = 'alimentacion' "
                    "ORDER BY uc.fecha DESC LIMIT 1");
    control.bindValue(":id", iduser);
    control.exec();

    QDate hoy = QDate::currentDate();
    QDate ultimaFecha;

    if (!control.next()){
        QMessageBox::critical(this,"MALO", "feo: " + control.lastError().text());
        return;
    }

    ultimaFecha = control.value(0).toDate();

    if (ultimaFecha < hoy) { //si ya cambio el dia, revisa la completacion del objetivo de ayer
        QDate diaARevisar = ultimaFecha;
        calcular_cumplimiento(diaARevisar);
        if (dieta_comp){
            //y actualizo control con la nueva fecha
            QSqlQuery actualiza(db);
            actualiza.prepare("UPDATE usuario_completacion SET fecha = :hoy WHERE idusuario_objetivo = "
                              "(SELECT uo.idusuario_objetivo FROM usuario_objetivo uo "
                              "JOIN objetivos o ON o.idobjetivos = uo.idobjetivos "
                              "JOIN categoria c ON o.idcategoria = c.idcategoria "
                              "WHERE uo.idregistro = :id "
                              "AND c.nombrecategoria = 'alimentacion')");
            actualiza.bindValue(":hoy", hoy);
            actualiza.bindValue(":id", iduser);
            if(!actualiza.exec()){
                QMessageBox::critical(this,"BOBO", "aca_ " + actualiza.lastError().text());
                return;
            }else{
                QMessageBox::information(this,"Buen Día", "ya revisamos tu rendimiento ayer");
            }
        }
    }
}

void comida::calcular_cumplimiento(QDate dia)
{
    //reinicio las variables
    prote_comp = false;
    carbo_comp = false;
    grasa_comp = false;
    dieta_comp = 0;
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameTodo (db);//agarro la suma de macros de todos los registrocomida con fecha "dia"
    dameTodo.prepare("SELECT SUM(proteina), SUM(carbohidrato), SUM(grasa) FROM registro_comida WHERE idregistro = :iduser AND fecha = :fecha");
    dameTodo.bindValue(":iduser",iduser);
    dameTodo.bindValue(":fecha", dia);
    if(!dameTodo.exec()){
        QMessageBox::critical(this,"mal", "error en consulta; " + dameTodo.lastError().text());
    }else if(dameTodo.next()){ //y me fijo si completó o nel
        if(obj_prote + 10 > dameTodo.value(0).toFloat() && dameTodo.value(0).toFloat() > obj_prote - 10){
            prote_comp=true;
        }
        if(obj_carbo + 10 > dameTodo.value(1).toFloat() && dameTodo.value(1).toFloat() > obj_carbo - 10){
            carbo_comp=true;
        }
        if(obj_grasa + 10 > dameTodo.value(2).toFloat() && dameTodo.value(2).toFloat() > obj_grasa - 10){
            grasa_comp=true;
        }
        if(carbo_comp && grasa_comp && prote_comp){
            dieta_comp = 1;
        }
    }

}
//VERIFICA LOS LINEEDIT-------------------------------------------------------------------------
int comida::verif_ingreso()
{
    bool ok1, ok2, ok3;
    float prote = ui->ing_prote->text().toFloat(&ok1);
    float carbo = ui->ing_carbo->text().toFloat(&ok2);
    float grasa = ui->ing_grasa->text().toFloat(&ok3);
    if (!ok1 || !ok2 || !ok3 || prote <0 || carbo <0 || grasa <0){
        QMessageBox::critical(this, "ERROR", "Ingresá datos válidos (estrictamente numéricos, mayores a 0)");
        return (0);
    } else {
        return (1);
    }
}
//BOTON "INGRESAR"-------------------------------------------------------------------------
void comida::on_btn_comida_3_clicked()
{
    if (verif_ingreso() == 0){
        return;
    }
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery inserto (db); //inserta en reg_comida los datos de los linedit sin asignar un idcomidas
    inserto.prepare("INSERT INTO registro_comida (idregistro, fecha, proteina, grasa, carbohidrato, ing_manual, nombre_comida) "
                    "VALUES (:iduser, CURDATE(), :prote, :grasa, :carbo, 1, :nom)");
    inserto.bindValue(":iduser", iduser);
    inserto.bindValue(":prote", ui->ing_prote->text().toFloat());
    inserto.bindValue(":carbo", ui->ing_carbo->text().toFloat());
    inserto.bindValue(":grasa", ui->ing_grasa->text().toFloat());
    inserto.bindValue(":nom", ui->ing_nom->text());
    if(!inserto.exec()){
        QMessageBox::critical(this, "ERROR", "Hubo un error ingresando los datos: " + inserto.lastError().text());
    } else {
        QMessageBox::information(this, "HECHO", "Ya se ingresó el registro de su comida");
        actualizar_table();
    }
}
//BOTON "REGISTRAR"-------------------------------------------------------------------------
void comida::on_btn_comida_2_clicked()
{
    if (verif_ingreso() == 0){
        return;
    }
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery verif (db);
    verif.prepare("SELECT nombre_comida FROM comidas WHERE nombre_comida LIKE :dato");
    verif.bindValue(":dato", "%" + ui->ing_nom->text().remove(" ").toLower() + "%");
    if(!verif.exec()){
        QMessageBox::information(this,"MAL","todo: " + verif.lastError().text());
        return;
    }
    if(verif.next()){
        QMessageBox::information(this,"MAL","Ya existe comida similar (nombre: " + verif.value(0).toString() + ")");
        return;
    }

    QSqlQuery inserto (db); //agrega la comida a la lista de comidas, tomando el valor de los linedit
    inserto.prepare("INSERT INTO comidas (nombre_comida, grasa, proteina, carbohidrato) VALUES (:nom, :grasa, :prote, :carbo)");
    inserto.bindValue(":prote", ui->ing_prote->text().toFloat());
    inserto.bindValue(":carbo", ui->ing_carbo->text().toFloat());
    inserto.bindValue(":grasa", ui->ing_grasa->text().toFloat());
    inserto.bindValue(":nom", ui->ing_nom->text());
    if(!inserto.exec()){
        QMessageBox::critical(this, "ERROR", "Hubo un error ingresando los datos: " + inserto.lastError().text());
    } else {
        QMessageBox::information(this, "HECHO", "Ya se ingresó el registro de su comida");
        ui->comboBox->addItem(ui->ing_nom->text(), inserto.lastInsertId().toInt());
    }
    ui->ing_carbo->clear();
    ui->ing_nom->clear();
    ui->ing_grasa->clear();
    ui->ing_prote->clear();

}
//SLIDER-------------------------------------------------------------------------
void comida::on_horizontalSlider_sliderMoved(int position)
{
    ui->label_9->setText("PESO (gramos):" + QString::number(position));
}
//TABLE-------------------------------------------------------------------------
void comida::on_tableView_clicked(const QModelIndex &index)
{
    int fila = index.row();
    const QAbstractItemModel* modelo = index.model();
    QVariant indice = modelo->data(modelo->index(fila,0), Qt::DisplayRole);
    id_reg_selec = indice.toInt(); //guardo aca el id seleccionado del tbale
}
//BOTON "ELIMINAR-------------------------------------------------------------------------
void comida::on_btn_comida_4_clicked()
{
    QSqlDatabase db = QSqlDatabase::database();
    QMessageBox::StandardButton chek;
    chek = QMessageBox::question(this, "Confirmar", "¿Estás seguro de eliminar este registro erróneo?", QMessageBox::Yes | QMessageBox::No);
    if (chek == QMessageBox::Yes) {
        QSqlQuery borrando (db);
        borrando.prepare("DELETE FROM registro_comida WHERE idregistro_comida = :id");
        borrando.bindValue(":id", id_reg_selec);
        if (!borrando.exec()){
            QMessageBox::critical(this, "ERROR", "Algo paso borrando el registro: " + borrando.lastError().text());
        } else {
            QMessageBox::information(this, "HECHO", "Registro eliminado correctamente.");
            actualizar_table();
        }
    }
}

