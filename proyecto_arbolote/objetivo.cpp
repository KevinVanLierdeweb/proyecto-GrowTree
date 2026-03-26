#include "objetivo.h"
#include "ui_objetivo.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QTime>
#include <QPixmap>
objetivo::objetivo(int id_usuario,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::objetivo)
    , iduser(id_usuario)
{
    ui->setupUi(this);
    idobj_comida = -1;

    ocultar_mostrar_cosos(false);
    ocultar_detalles(false);
    ocultar_nuevo_obj(false); //oculto los conjuntos de elementos innecesarios
    ocultar_elim(false);
    QPixmap map= QPixmap (":/imagenes/fondo_mdi.jpeg");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    actualizar_table(1);
    actualizar_mi_table(1);

    QSqlDatabase db = QSqlDatabase::database();
    ui->comboBox_2->clear();
    QSqlQuery agarro ("SELECT nombrecategoria FROM categoria WHERE arbol_ind = 1", db);
    while (agarro.next()){ //llenando combo de cat para el ingreso de nuevos obj
        ui->comboBox_2->addItem(agarro.value(0).toString());
    }

    QSqlQuery revisar (db);
    revisar.prepare("SELECT o.idobjetivos, o.nombreobjetivo, c.nombrecategoria "
                    "FROM categoria c "
                    "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                    "JOIN usuario_objetivo uo ON uo.idobjetivos = o.idobjetivos "
                    "WHERE uo.idregistro = :iduser");
    revisar.bindValue(":iduser", iduser);
    revisar.exec();
    while (revisar.next()){ //guardo aca el id obj nutricion
        if (revisar.value(2).toString().toLower() == "alimentacion"){
            idobj_comida = revisar.value(0).toInt();
        }
    }

}


objetivo::~objetivo()
{
    delete ui;
}

//cuando clickea table de arriba, los no suyos
void objetivo::on_tableView_clicked(const QModelIndex &index)
{
    ocultar_mostrar_cosos(false);
    int fila = index.row();
    const QAbstractItemModel* modelo = index.model();
    QVariant indice = modelo->data(modelo->index(fila,0), Qt::DisplayRole);
    idobj = indice.toInt();
    ocultar_detalles(true); //muestra los elementos del ui necesarios

    QSqlDatabase db = QSqlDatabase::database();
    mio = false; //establece qeu no es un objetivo que el user tenga seleccionado
    QSqlQuery dameDatos (db); //aca agarra los datos necesarios tipo nombre, categoria,etc
    dameDatos.prepare("SELECT o.nombreobjetivo, c.nombrecategoria, c.tengo_horario FROM objetivos o JOIN categoria c ON o.idcategoria = c.idcategoria WHERE o.idobjetivos = :dato AND c.arbol_ind = :arbolito");
    dameDatos.bindValue(":dato", idobj);
    dameDatos.bindValue(":arbolito", ui->comboBox->currentIndex()+1);
    dameDatos.exec();
    if (!dameDatos.next()){
        QMessageBox::critical(this,"ERROR", "Error al ver los datos: " + dameDatos.lastError().text());
    } else {
        ui->nom->setText(dameDatos.value(0).toString());
        ui->cat->setText(dameDatos.value(1).toString());
        if (dameDatos.value(2).toInt() == 0){ //si es un obj q no tenga horarios, oculta los elementos relacionados con eso y marca horario = fals
            ocultar_detalles(false);
            ui->nom->setVisible(true);
            ui->cat->setVisible(true);
            ui->pushButton->setVisible(true);
            horario = false;
        } else //en caso de q sí tenga horarios, marco horario como true
            horario = true;
        if (dameDatos.value(1).toString().toLower()=="alimentacion") // ysi encuentra uno de cat alimentacion, agrega comida =true
            comida = true;
        else
            comida = false;
    }
}


void objetivo::on_pushButton_clicked()
{
    QSqlDatabase db = QSqlDatabase::database();
    if (!horario){
        if (comida && idobj_comida != -1){ // ya tenía un obj_nutricion cargado?
            QMessageBox::critical(this,"ERROR", "No podes tener dos objetivos de categoria ALIMENTACION; borra el anterior para ingresar uno nuevo");
            return;
        }
        if (comida){ // si el obj seleccionado es de comida
            idobj_comida = idobj;
            QSqlQuery dameDatos (db);
            dameDatos.prepare("SELECT peso FROM registro WHERE idregistro = :iduser");
            dameDatos.bindValue(":iduser", iduser);
            dameDatos.exec();
            dameDatos.next();
            float peso = dameDatos.value(0).toFloat();

            QSqlQuery generarObjNutricion(db); //iinsert en obj nutri con respecto a su peso
            generarObjNutricion.prepare("INSERT INTO objetivo_nutricion (obj_proteina, obj_grasa, obj_carbohidrato, idregistro) "
                                        "VALUES (:prote, :grasa, :carbo, :iduser)");
            generarObjNutricion.bindValue(":iduser", iduser);

            float obj_prote, obj_carbo, obj_grasa;

            if (idobj_comida == 11) { //revisar para q sea definicion
                obj_prote = peso * 2.2;
                obj_grasa = peso * 0.8;
                obj_carbo = peso * 2.5;
            }
            else if (idobj_comida == 12) { //revisar para q sea volumen
                obj_prote = peso * 2.0;
                obj_grasa = peso * 1.0;
                obj_carbo = peso * 4.0;
            }
            else {
                QMessageBox::warning(this, "Aviso", "El objetivo alimenticio no es válido.");
                return;
            }
            generarObjNutricion.bindValue(":prote", obj_prote);
            generarObjNutricion.bindValue(":grasa", obj_grasa);
            generarObjNutricion.bindValue(":carbo", obj_carbo);

            if (!generarObjNutricion.exec()) {
                QMessageBox::critical(this, "ERROR", "No se pudo insertar el objetivo nutricional: " + generarObjNutricion.lastError().text());
            } else {
                QMessageBox::information(this, "Hecho", "Objetivo nutricional generado correctamente.");
            }

        }
        QSqlQuery insertSinHora(db); //cuando el obj no tenga horario, se ingresa de esta forma YA en este botn
        insertSinHora.prepare("INSERT INTO usuario_objetivo (idregistro, idobjetivos) VALUES (:iduser, :idobj)");
        insertSinHora.bindValue(":iduser", iduser);
        insertSinHora.bindValue(":idobj", idobj);
        if(!insertSinHora.exec()){
            QMessageBox::critical(this, "ERROR ACA", "mal insert: " + insertSinHora.lastError().text());
            return;
        } else {
            crear_usu_comp(insertSinHora.lastInsertId().toInt(),false);
            QMessageBox::information(this, "HECHO", "Ya se ingresó su objetivo");
            ocultar_detalles(false);
            actualizar_table(ui->comboBox->currentIndex()+1);
            actualizar_mi_table(ui->comboBox->currentIndex()+1);
        }
    } else {
        bool ok;
        duracion = ui->lineEdit_4->text().toInt(&ok);
        if (!ok || duracion <= 0){ //agarro el valor del linedit "duracion" y chequeo que sea valido
            QMessageBox::critical(this, "ERROR", "Debes ingresar un numero válido en el campo duracion (estrictamente numero entero de minutos, mayor a 0)");
            return;
        }
        ui->combo_dispo->clear(); //limpio el combo de los horarios disponibles
        huecos = tieneDisponibilidad(ui->combo_dias->currentText(), duracion); //guardo en huecos el resultado de la funcion de "tieneDisponibilidad"
        if (huecos.isEmpty()) {
            QMessageBox::information(this, "Sin disponibilidad", "No hay horarios libres ese día.");
        } else {
            QString texto = "Tenés los siguientes horarios disponibles:\n\n"; //creo un string para dsp mostrar en un combo
            QString aux_texto; //uso esta tmb para agregar al combo de horarios_disp
            for (auto h : huecos) {//'auto' hace que el programita detecte el tipo automaticamente, pa no poner todo el cachivache ese de qlist qpair noseqe
                aux_texto = QString("- %1 a %2")
                                .arg(h.first.toString("hh:mm"))
                                .arg(h.second.toString("hh:mm"));
                texto += aux_texto;
                texto += "\n";
                ui->combo_dispo->addItem(aux_texto);
            }
            QMessageBox::information(this, "Disponibilidad", texto);
            ocultar_mostrar_cosos(true);
            ocultar_detalles(false);
        }
    }
}
//combo de arbol
void objetivo::on_comboBox_currentIndexChanged(int index)
{
    ocultar_detalles(false);
    ocultar_elim(false);
    ocultar_mostrar_cosos(false);
    actualizar_mi_table(index+1);
    actualizar_table(index+1);

    QSqlDatabase db = QSqlDatabase::database();

    ui->comboBox_2->clear();
    QSqlQuery agarro (db);
    agarro.prepare("SELECT nombrecategoria FROM categoria WHERE arbol_ind = :arbolito AND tengo_horario = 1");
    agarro.bindValue(":arbolito", index+1);
    agarro.exec();
    while (agarro.next()){
        ui->comboBox_2->addItem(agarro.value(0).toString());
    }
}
//BTN delete
void objetivo::on_pushButton_2_clicked()
{
    ocultar_mostrar_cosos(false);
    QSqlDatabase db = QSqlDatabase::database();

    QMessageBox::StandardButton chek;
    chek = QMessageBox::question(this, "Confirmar", "¿Estás seguro de eliminar este objetivo?", QMessageBox::Yes | QMessageBox::No);
    if (chek == QMessageBox::Yes) {
        if(horario){ //si el obj tiene horario
            int idHoraBorrado = ui->combo_fechora->currentData().toInt(); //guardo el horario que estoy borrando
            QSqlQuery borrar_rutina(db);
            borrar_rutina.prepare("DELETE FROM rutina WHERE idregistro= :id");
            borrar_rutina.bindValue(":id", iduser);
            if(!borrar_rutina.exec()){
                QMessageBox::critical(this, "ERROR", "error 0,5 borrando registro: " + borrar_rutina.lastError().text());
            }
            //qDebug() << "IDHORABORRADO: " << QString::number(idHoraBorrado);
            QSqlQuery borrandoHoraObj (db);
            borrandoHoraObj.prepare("DELETE FROM objetivo_horario " //borro obj_hjorario q tmb borrara usu comp
                                    "WHERE idhorario = :idhora "
                                    "AND idusuario_objetivo = "
                                    "(select idusuario_objetivo from usuario_objetivo "
                                    "where idobjetivos = :idobj and idregistro = :iduser)");
            borrandoHoraObj.bindValue(":idhora", idHoraBorrado);
            borrandoHoraObj.bindValue(":idobj", mi_idobj);
            borrandoHoraObj.bindValue(":iduser", iduser);
            if (!borrandoHoraObj.exec()){
                QMessageBox::critical(this, "ERROR", "error UNO borrando registro: " + borrandoHoraObj.lastError().text());
                return;
            }

            QSqlQuery borrandoHora (db); //borro horario
            borrandoHora.prepare("DELETE "
                                 "FROM horario "
                                 "WHERE idhorario = :idhora "
                                 "AND idregistro = :iduser");
            borrandoHora.bindValue(":iduser", iduser);
            borrandoHora.bindValue(":idhora", idHoraBorrado);
            if (!borrandoHora.exec()){
                QMessageBox::critical(this, "ERROR", "error DOS borrando registro: " + borrandoHora.lastError().text());
                return;
            }

        }
        if (comida){ //si el obj es de comida, borro el obj nutricion
            QSqlQuery borrandoObjNutri (db);
            //qDebug()<<"ENTRE APPPPPPPP";
            borrandoObjNutri.prepare("DELETE FROM objetivo_nutricion WHERE idregistro = :iduser");
            borrandoObjNutri.bindValue(":iduser", iduser);
            if(!borrandoObjNutri.exec()){
                QMessageBox::critical(this, "ERROR", "borrando nutriciones: " + borrandoObjNutri.lastError().text());
                return;
            } else{
                idobj_comida = -1;
            }
        }

        QSqlQuery borrandoObj (db); // e independientemente de todo eso, borro "usuario_objetivo"
        borrandoObj.prepare("DELETE FROM usuario_objetivo "
                            "WHERE idobjetivos = :idobj "
                            "AND idregistro = :iduser "
                            "AND idusuario_objetivo NOT IN "
                            "(select idusuario_objetivo "
                            "from objetivo_horario)");
        borrandoObj.bindValue(":idobj", mi_idobj);
        borrandoObj.bindValue(":iduser", iduser);

        if (!borrandoObj.exec()){
            QMessageBox::critical(this, "ERROR", "error TRES borrando registro: " + borrandoObj.lastError().text());
            return;
        } else {
            QMessageBox::information(this, "HECHO", "Registro borrado con éxito.");
            actualizar_mi_table(ui->comboBox->currentIndex()+1);
            actualizar_table(ui->comboBox->currentIndex()+1);
            ocultar_detalles(false);
            ocultar_elim(false);
        }
    }
}
//mi table
void objetivo::on_tableView_2_clicked(const QModelIndex &index)
{
    ocultar_mostrar_cosos(false);
    int fila = index.row();
    const QAbstractItemModel* modelo = index.model();
    QVariant indice = modelo->data(modelo->index(fila,0), Qt::DisplayRole);
    ocultar_elim(true);
    ocultar_detalles(true);

    mi_idobj = indice.toInt();
    QSqlDatabase db = QSqlDatabase::database();
    mio = true; //prendo "Mio"

    QSqlQuery dameTengoHora (db); //se fija si el obj tiene horario
    dameTengoHora.prepare("SELECT c.tengo_horario, c.nombrecategoria FROM categoria c "
                          "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                          "JOIN usuario_objetivo uo ON uo.idobjetivos = o.idobjetivos "
                          "WHERE uo.idregistro = :iduser "
                          "AND uo.idobjetivos = :idobj "
                          "AND c.arbol_ind = :arbolito");
    dameTengoHora.bindValue(":idobj", mi_idobj);
    dameTengoHora.bindValue(":iduser", iduser);
    dameTengoHora.bindValue(":arbolito", ui->comboBox->currentIndex()+1);
    if (!dameTengoHora.exec() || !dameTengoHora.next()){
        QMessageBox::critical(this, "MOGO", "error bobo: " + dameTengoHora.lastError().text());
        return;
    }
    if(dameTengoHora.value(0).toInt() == 0){ //si no lo tiene, apaga "horario" y oculta lo relacionado
        horario = false;
        ui->combo_fechora->setVisible(false);
        ocultar_detalles(false);
    }
    else //sino, lo prende
        horario = true;
    if (dameTengoHora.value(1).toString().toLower() == "alimentacion"){
        comida=true;//prende comida si detecta una comida
    } else{ //sino, apaga
        comida = false;
    }

    QSqlQuery dameDatos (db);
    if(horario){ //si el obj tiene horario, la consulta buscara todo lo relacionado (nombre, cat, horarios)
        dameDatos.prepare("SELECT o.idobjetivos, h.dia, h.rango_ini, h.rango_fin, c.nombrecategoria, o.nombreobjetivo, oh.idhorario "
                          "FROM horario h "
                          "JOIN objetivo_horario oh ON oh.idhorario = h.idhorario "
                          "JOIN usuario_objetivo uo ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                          "JOIN objetivos o ON uo.idobjetivos = o.idobjetivos "
                          "JOIN categoria c ON o.idcategoria = c.idcategoria "
                          "WHERE uo.idregistro = :iduser "
                          "AND uo.idobjetivos = :idobj "
                          "AND c.arbol_ind = :arbolito");
    } else { //si el obj no tiene, solo agarra nombre y cateogria
        dameDatos.prepare("SELECT o.nombreobjetivo, c.nombrecategoria "
                          "FROM categoria c "
                          "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                          "JOIN usuario_objetivo uo ON uo.idobjetivos = o.idobjetivos "
                          "WHERE uo.idregistro = :iduser "
                          "AND uo.idobjetivos = :idobj "
                          "AND c.arbol_ind = :arbolito");
    }

    dameDatos.bindValue(":idobj", mi_idobj);
    dameDatos.bindValue(":iduser", iduser);
    dameDatos.bindValue(":arbolito", ui->comboBox->currentIndex()+1);
    ui->combo_fechora->clear(); //limpia el combo
    if (!dameDatos.exec()){
        QMessageBox::critical(this,"ERROR", "Error al ver los datos: " + dameDatos.lastError().text());
    } else if(horario){
        while (dameDatos.next()){ //guardo en el combo todos los rangos_horarios en los que el usuario tiene registrado este obj sleeccionado
            int idHoraActual = dameDatos.value(6).toInt();
            QString str_fechora_total = dameDatos.value(1).toString() + ": " + dameDatos.value(2).toString() + " - " + dameDatos.value(3).toString();
            ui->combo_fechora->addItem(str_fechora_total, idHoraActual); //muestro parametro 1, guardo parametro 2 invisible
            ui->cat->setText(dameDatos.value(4).toString());
            ui->nom->setText(dameDatos.value(5).toString());
        }
    } else if(dameDatos.next()){
        //si no tengo horarios guardo unicamnete nom y cat
        ui->nom->setVisible(true);
        ui->cat->setVisible(true);
        ui->cat->setText(dameDatos.value(1).toString());
        ui->nom->setText(dameDatos.value(0).toString());
    }
}
//actualiza table de arriba
void objetivo::actualizar_table(int arbolito)
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulta (db); //todos los no seleccionados
    consulta.prepare("SELECT o.idobjetivos as Indice, o.nombreobjetivo as Objetivo, "
                     "c.nombrecategoria as Categoria "
                     "FROM categoria c "
                     "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                     "WHERE c.arbol_ind = :arbolito "
                     "AND NOT EXISTS ("
                     "    SELECT * FROM usuario_objetivo uo "
                     "    WHERE uo.idobjetivos = o.idobjetivos "
                     "    AND uo.idregistro = :iduser"
                     ")");
    consulta.bindValue(":iduser", iduser);
    consulta.bindValue(":arbolito", arbolito);


    if (!consulta.exec()){
        QMessageBox::critical(this,"OYE", "error: " + consulta.lastError().text());
    } else {
        QSqlQueryModel *modelo = new QSqlQueryModel;
        modelo->setQuery(std::move(consulta));

        ui->tableView->setModel(modelo);
    }
}
//actualiza table de abajo
void objetivo::actualizar_mi_table(int arbolito)
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery miConsulta (db); //todos los seleccionados
    miConsulta.prepare("SELECT o.idobjetivos as Indice, o.nombreobjetivo as Objetivo, c.nombrecategoria as Categoria "
                       "FROM categoria c "
                       "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                       "JOIN usuario_objetivo uo ON uo.idobjetivos = o.idobjetivos "
                       "WHERE c.arbol_ind = :arbolito AND uo.idregistro = :iduser");
    miConsulta.bindValue(":iduser", iduser);
    miConsulta.bindValue(":arbolito", arbolito);
    if (!miConsulta.exec()){
        QMessageBox::critical(this,"OYE", "error: " + miConsulta.lastError().text());
    } else {
        QSqlQueryModel *miModelo = new QSqlQueryModel;
        miModelo->setQuery(std::move(miConsulta));

        ui->tableView_2->setModel(miModelo);
    }
}

void objetivo::ocultar_mostrar_cosos(bool a)
{
    ui->pushButton_7->setVisible(a);
    ui->pushButton_8->setVisible(a);
    ui->combo_dispo->setVisible(a);
}

void objetivo::ocultar_detalles(bool a)
{
    ui->cat->setVisible(a);
    ui->nom->setVisible(a);
    ui->dur->setVisible(a);
    ui->min->setVisible(a);
    ui->lineEdit_4->setVisible(a);
    ui->pushButton->setVisible(a);
    ui->combo_dias->setVisible(a);
}

void objetivo::ocultar_nuevo_obj(bool a)
{
    ui->pushButton_6->setVisible(a);
    ui->label_10->setVisible(a);
    ui->lineEdit->setVisible(a);
    ui->horizontalSlider->setVisible(a);
    ui->puntaje->setVisible(a);
    ui->label_12->setVisible(a);
    ui->pushButton_4->setVisible(a);
    ui->comboBox_2->setVisible(a);
}

void objetivo::ocultar_elim(bool a)
{
    ui->pushButton_2->setVisible(a);
    ui->combo_fechora->setVisible(a);
}

void objetivo::nuevaVentana(QWidget *ventana)
{
    ventana->setAttribute(Qt::WA_DeleteOnClose);   // se destruye al cerrar
    ventana->setWindowModality(Qt::NonModal);      // no bloquea la ventana principal
    ventana->setWindowFlags(Qt::Window);           // se comporta como una ventana completa
    ventana->show();                               // mostrarla
}
//crea registro de usuario_completacion
void objetivo::crear_usu_comp(int idusu_obj, bool hora)
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery ins (db);
    if(hora){ //si tiene hora, lo crea con fk hacia obj horairo
        ins.prepare("INSERT INTO usuario_completacion (idobjetivo_horario) "
                    "VALUES (:id)");
    } else { //si no la tuviese, la crea con fk hacia usu obj
        ins.prepare("INSERT INTO usuario_completacion (idusuario_objetivo) "
                    "VALUES (:id)");
    }
    ins.bindValue(":id", idusu_obj);
    if(!ins.exec())
        QMessageBox::critical(this,"ERROR", "ester egg PAPU :V " + ins.lastError().text());
}
//te dice todos los rangos dispo en 'dia' para "duracionMinutos"
QList<QPair<QTime, QTime>> objetivo::tieneDisponibilidad(const QString &dia, int duracionMinutos)
{
    QList<QPair<QTime, QTime>> disponibles; //creo la lista

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameHorario(db);
    dameHorario.prepare("SELECT rango_ini, rango_fin FROM horario " //agarro rini y rfin, pares ordenados crono
                        "WHERE idregistro = :id AND dia = :dia "
                        "ORDER BY rango_ini");
    dameHorario.bindValue(":id", iduser);
    dameHorario.bindValue(":dia", dia);
    dameHorario.exec();

    QList<QTime> inicios; //creo una lista para los horarios inicio
    QList<QTime> finales; //y otra p los final
    while (dameHorario.next()) {
        inicios << dameHorario.value("rango_ini").toTime();
        finales << dameHorario.value("rango_fin").toTime();
    }
    QSqlQuery dameSueno (db);
    if (dia == "sabado" || dia == "domingo"){
    dameSueno.prepare("SELECT rango_ini, rango_fin FROM horario "
                      "WHERE idregistro = :id AND dia = 'fin'");
        qDebug() << "llegue";
    } else {
    dameSueno.prepare("SELECT rango_ini, rango_fin FROM horario "
                      "WHERE idregistro = :id AND dia = 'entre'");
    }
    dameSueno.bindValue(":id", iduser);
    if (!dameSueno.exec() || !dameSueno.next()){
        QMessageBox::warning(this, "ERRROr","pillando dia de semaana: " + dameSueno.lastError().text());
        return disponibles;
    }
    int hueco_minutos;
    QTime inicioDia = dameSueno.value(1).toTime();
    QTime finDia = dameSueno.value(0).toTime(); //eesto establece cuando se despierta/duierme
    QTime anterior = inicioDia;
    for (int i = 0; i < inicios.size(); ++i) { //por cada rango que encuentra
        if(inicios[i] > anterior)
            hueco_minutos = anterior.msecsTo(inicios[i]) / 60000;
        else
            hueco_minutos = inicios[i].msecsTo(anterior) / 60000;
        qDebug() << "vuelta";

        if (hueco_minutos - 20 >= duracionMinutos){ // si el hueco -20 es mayor a la duracion selec
            qDebug() << "entre";
            disponibles.append(qMakePair(anterior, inicios[i])); //guardo "par" de horarios; r_ini y r_fin
        }
        anterior = finales[i];
    }
    if(finDia > anterior)
        hueco_minutos = anterior.msecsTo(finDia) / 60000;
    else
        hueco_minutos = finDia.msecsTo(anterior) / 60000;
    if (hueco_minutos - 20 >= duracionMinutos){
        disponibles.append(qMakePair(anterior, finDia)); //guardo "par" de horarios; r_ini y r_fin
    }

    return disponibles; //devulevo lista
}
//btn cancelar
void objetivo::on_pushButton_3_clicked()
{
    ocultar_mostrar_cosos(false);
    ocultar_nuevo_obj(true);
    ui->pushButton_3->setVisible(false);
    ui->lineEdit->clear();
}

//btn agreagr (objetivo)
void objetivo::on_pushButton_4_clicked()
{
    QString nombre = ui->lineEdit->text();
    QString cat = ui->comboBox_2->currentText();
    if (nombre == ""){
        QMessageBox::critical(this,"ERROR", "Debes completar todos los campos obligatorios.");
    } else {
        QMessageBox::StandardButton chek;
        chek = QMessageBox::question(this, "Confirmar", "¿Estás seguro de que queres dar de alta este objetivo?\n\nDETALLES\n  Nombre: " + nombre + "\n  Puntaje: " + QString::number(puntaje) + "\n  Categoria: " + cat + "\n  Arbol: " + ui->comboBox->currentText(), QMessageBox::Yes | QMessageBox::No);
        if (chek == QMessageBox::Yes) {
            QSqlDatabase db = QSqlDatabase::database();
            QSqlQuery inserto (db);
            inserto.prepare("INSERT INTO objetivos (nombreobjetivo, valor, idcategoria) VALUES (:nom, :valor, (select idcategoria from categoria where nombrecategoria = :cat))");
            inserto.bindValue(":nom", nombre);
            inserto.bindValue(":valor", puntaje);
            inserto.bindValue(":cat", cat);
            if (!inserto.exec()){
                QMessageBox::critical(this, "ERROR", "Ha ocurrido un error insertando: " + inserto.lastError().text());
            } else {
                QMessageBox::information(this, "HECHO", "Objetivo ingresado correctamente.");
                actualizar_table(ui->comboBox->currentIndex()+1);
                actualizar_mi_table(ui->comboBox->currentIndex()+1);
                ocultar_nuevo_obj(false);
                ui->pushButton_3->setVisible(true);
                ui->lineEdit->clear();
                ui->horizontalSlider->setValue(0);
            }
        }
    }
}

//btn_agrega_Cat
void objetivo::on_pushButton_5_clicked()
{
    QString nombre = ui->lineEdit_3->text();
    if (nombre == ""){
        QMessageBox::critical(this, "ERROR", "Debes ingresar el nombre de la categoria en el espacio de arriba.");
    } else {
        QMessageBox::StandardButton chek;
        chek = QMessageBox::question(this, "Confirmar", "¿Estás seguro de que queres dar de alta la categoria " + nombre + "\ndel árbol de " + ui->comboBox->currentText() + "?" , QMessageBox::Yes | QMessageBox::No);
        if (chek == QMessageBox::Yes) {
            QSqlDatabase db = QSqlDatabase::database();
            QSqlQuery dameCat ("SELECT nombrecategoria FROM categoria", db);
            while (dameCat.next()){
                if (ui->lineEdit_3->text().toLower().replace(" ","") == dameCat.value(0).toString().toLower().replace(" ","")){
                    QMessageBox::critical(this,"ERROR", "Ya existe esta categoria");
                    return;
                }
            }
            QSqlQuery inserto (db);
            inserto.prepare("INSERT INTO categoria (nombrecategoria, arbol_ind, tengo_horario) VALUES (:nom, :arbolito, 1)");
            inserto.bindValue(":nom", nombre);
            inserto.bindValue(":arbolito", ui->comboBox->currentIndex()+1);
            if (!inserto.exec()){
                QMessageBox::critical(this,"ERROR", "ESTOY ARDIDO: " + inserto.lastError().text());
            } else {
                QMessageBox::information(this,"ECHO", "Categoria agregada con exito.");
            }
            ui->lineEdit_3->clear();
            ui->comboBox_2->addItem(nombre);
        }
    }
}

//btn_cancelar de agrgar obj
void objetivo::on_pushButton_6_clicked()
{
    ocultar_nuevo_obj(false);
    ui->pushButton_3->setVisible(true);
}
//btn_sumar o algo asi
void objetivo::on_pushButton_7_clicked()
{
    QString dia_elegido = ui->combo_dias->currentText();
    int id_rango_elegido = ui->combo_dispo->currentIndex();
    QPair<QTime,QTime> rango_elegido = huecos[id_rango_elegido]; //guardo en un "qpair" el rango elegido
    int idUOtemp = 0;

    QSqlDatabase db = QSqlDatabase::database();
    QTime rango_ini_definitivo = rango_elegido.first.addSecs(30 * 60);
    QTime rango_fin_definitivo = rango_ini_definitivo.addSecs(duracion * 60);
    if ((rango_fin_definitivo.msecsTo(rango_elegido.second)) / 60000 < 30){ //me fijo, si no me alcanza para dejarle 30min de cada lado, lea viso que le voy a dejar 10
        QMessageBox::StandardButton chek;
        chek = QMessageBox::question(this, "Confirmar", "Los horarios van a quedar muy ajustados. Deseas agregar este objetivo de todas formas?", QMessageBox::Yes | QMessageBox::No);
        if (chek == QMessageBox::No) {
            QMessageBox::information(this,"CANCELADO", "Acción cancelada"); //si no le gusta chau toodo
            return;
        } else {
            rango_ini_definitivo = rango_elegido.first.addSecs(10 * 60);
            rango_fin_definitivo = rango_ini_definitivo.addSecs(duracion * 60);
        }
    }
    QSqlQuery dameDesc (db);
    dameDesc.prepare("SELECT nombreobjetivo FROM objetivos WHERE idobjetivos = :id");
    if (!mio){
        QSqlQuery insertObj (db);
        insertObj.prepare("INSERT INTO usuario_objetivo (idregistro, idobjetivos) VALUES (:iduser, :idobj)");
        insertObj.bindValue(":iduser", iduser);
        insertObj.bindValue(":idobj", idobj);
        if(!insertObj.exec()){
            QMessageBox::critical(this, "ERROR", "error con el insert: " + insertObj.lastError().text());
            return;
        }
        idUOtemp = insertObj.lastInsertId().toInt();
        dameDesc.bindValue(":id", idobj);
    } else
        dameDesc.bindValue(":id", mi_idobj);
    if(!dameDesc.exec() || !dameDesc.next()){
        QMessageBox::critical(this,"ERROR", "pillando desc: " + dameDesc.lastError().text());
    }
    QSqlQuery insertHorario (db);
    insertHorario.prepare("INSERT INTO horario (idregistro, rango_ini, rango_fin, dia, descripcion) VALUES (:iduser, :rini, :rfin, :dia, :desc)");
    insertHorario.bindValue(":iduser", iduser);
    insertHorario.bindValue(":rini", rango_ini_definitivo);
    insertHorario.bindValue(":rfin", rango_fin_definitivo);
    insertHorario.bindValue(":dia", dia_elegido);
    insertHorario.bindValue(":desc", dameDesc.value(0).toString());
    if (!insertHorario.exec()){
        QMessageBox::critical(this, "ERROR", "error con el ppepreppreop insert: " + insertHorario.lastError().text());
    } else {
        QSqlQuery insertHoraObj (db);
        insertHoraObj.prepare("INSERT INTO objetivo_horario (idusuario_objetivo, idhorario) VALUES (:id, :idhora)");
        if (!mio)
            insertHoraObj.bindValue(":id", idUOtemp);
        else{
            QSqlQuery dameIdCorrespondiente (db);
            dameIdCorrespondiente.prepare("select oh.idusuario_objetivo from usuario_objetivo uo "
                                          "join objetivo_horario oh on oh.idusuario_objetivo = uo.idusuario_objetivo "
                                          "where oh.idhorario = :idhora");
            dameIdCorrespondiente.bindValue(":idhora", ui->combo_fechora->currentData().toInt());
            if (!dameIdCorrespondiente.exec() || !dameIdCorrespondiente.next()){
                QMessageBox::critical(this, "ERROR", "error bobo, muerte: " + dameIdCorrespondiente.lastError().text());
                return;
            }
            insertHoraObj.bindValue(":id", dameIdCorrespondiente.value(0).toInt());
        }
        insertHoraObj.bindValue(":idhora", insertHorario.lastInsertId());
        if (!insertHoraObj.exec()){
            QMessageBox::critical(this, "ERROR", "error con el OTRO insert: " + insertHoraObj.lastError().text());
        } else {
            crear_usu_comp(insertHoraObj.lastInsertId().toInt(),true);
            QMessageBox::information(this, "HECHO", "Objetivo registrado con éxito.");
            actualizar_mi_table(ui->comboBox->currentIndex()+1);
            actualizar_table(ui->comboBox->currentIndex()+1);
            ocultar_detalles(false);
            ocultar_elim(false);
            ocultar_mostrar_cosos(false);
        }
    }
}

//btn cancelar de enmedio
void objetivo::on_pushButton_8_clicked()
{
    QMessageBox::information(this,"VALE", "Acción cancelada");
    ocultar_mostrar_cosos(false);
    ocultar_detalles(true);
}


void objetivo::on_horizontalSlider_valueChanged(int value)
{
    puntaje=value+1;
    ui->puntaje->setText("Puntaje: " + QString::number(puntaje));
}




