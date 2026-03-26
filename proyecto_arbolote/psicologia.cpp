#include "psicologia.h"
#include "ui_psicologia.h"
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
psicologia::psicologia(int id_usuario,QWidget *parent)
    : QWidget(parent)
    , id_usuario(id_usuario)
    ,ui(new Ui::psicologia)
{
    ui->setupUi(this);
    ui->pushButton_4->setVisible(false);
    QDate hoy = QDate::currentDate();
    int numeroDia = hoy.dayOfWeek(); //veo cual dia es hoy
    switch (numeroDia){
    case 1:
        nombreDia = "lunes";
        break;
    case 2:
        nombreDia = "martes";
        break;
    case 3:
        nombreDia = "miercoles";
        break;
    case 4:
        nombreDia = "jueves";
        break;
    case 5:
        nombreDia = "viernes";
        break;
    case 6:
        nombreDia = "sabado";
        break;
    case 7:
        nombreDia = "domingo";
        break;
    }

    QPixmap map= QPixmap (":/imagenes/fondo_psico.png");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    ui->plainTextEdit_2->setPlainText("Seleccione una fecha");
    ui->progressBar->setValue(50);
    ui->plainTextEdit_2->setReadOnly(true);
    ui->plainTextEdit_3->setReadOnly(true);
    ui->cargar->setVisible(false);
    ui->mostrar->setVisible(false);
    ui->arbol->setVisible(false);
    QSqlDatabase db = QSqlDatabase::database();

    modeloPendientes = new QSqlQueryModel(this);
    modeloCompletados = new QSqlQueryModel(this);

    actualizar_table_comp();
    actualizar_table_pend();

    ui->tableView->setModel(modeloPendientes);
    ui->tableView_2->setModel(modeloCompletados);

    QSqlQuery consulta(db);
    consulta.prepare("SELECT 1 FROM notes WHERE idregistro = :dato1 AND fecha= :dato2");
    consulta.bindValue(":dato1", id_usuario);
    consulta.bindValue(":dato2", hoy);
    if(!consulta.exec()){
        QMessageBox::critical(this,"Error en el check","hubo un problema al momento de verificar si hizo su nota diaria");
    }else if(!consulta.next()){
        ui->cargar->setVisible(true);

    }else{
        QMessageBox::information(this,"Ups...","usted ya hizo su nota diaria");
        cargar_arbol();

        ui->arbol->setVisible(true);
    }
}


psicologia::~psicologia()
{
    delete ui;
}

void psicologia::on_pushButton_clicked()
{
    QSqlDatabase db = QSqlDatabase::database();
    int felicidad= ui->horizontalSlider->value();
    QString texto= ui->plainTextEdit->toPlainText();
    QDate hoy= QDate::currentDate();
    QSqlQuery consulta(db);
    consulta.prepare("INSERT INTO notes (fecha,texto,felicidad,idregistro) VALUES (:dato1,:dato2,:dato3,:dato4)");
    consulta.bindValue(":dato1",hoy);
    consulta.bindValue(":dato2",texto);
    consulta.bindValue(":dato3",felicidad);
    consulta.bindValue(":dato4",id_usuario);
    QSqlQuery info(db);
    info.prepare("SELECT puntos_psicologia FROM registro WHERE idregistro = :dato1");
    info.bindValue(":dato1", id_usuario);
    info.exec();
    info.next();
    int puntos_old;
    puntos_old= info.value(0).toInt();
    int puntos_new= puntos_old+15;

    QSqlQuery carga(db);
    carga.prepare("UPDATE registro SET puntos_psicologia = :dato1 WHERE idregistro= :dato2");
    carga.bindValue(":dato1", puntos_new);
    carga.bindValue(":dato2", id_usuario);

    if(!consulta.exec() || !carga.exec()){
        QMessageBox::critical(this,"¡Error!","No se logro cargar su nota:" + consulta.lastError().text());
    }else{
        QMessageBox::information(this,"¡Exito!","Se cargo su nota ¡sigue asi!");
        cargar_arbol();
        ui->arbol->setVisible(true);
        ui->cargar->setVisible(false);

    }
}



void psicologia::on_calendarWidget_clicked(const QDate &date)
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery info(db);
    info.prepare("SELECT texto, felicidad FROM notes WHERE idregistro = :id AND fecha = :fecha");
    info.bindValue(":id", id_usuario);
    info.bindValue(":fecha", date);
    if(info.exec()){
        if(info.next()){
            QString texto = info.value(0).toString();
            int animo= info.value(1).toInt();
            ui->progressBar->setValue(animo);
            ui->plainTextEdit_2->setPlainText(texto);
        }else{
            ui->plainTextEdit_2->setPlainText("No hay nota registrada en esa fecha");
            ui->progressBar->setValue(50);
        }
    }else{
        QMessageBox::critical(this, "¡Error!", "No se pudo ejecutar la consulta: " + info.lastError().text());
    }
}



void psicologia::on_pushButton_2_clicked()
{
    ui->mostrar->setVisible(true);
    ui->arbol->setVisible(false);
}


void psicologia::on_pushButton_3_clicked()
{
    ui->mostrar->setVisible(false);
    ui->arbol->setVisible(true);
}

void psicologia::cargar_arbol()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery puntos(db);
    puntos.prepare("SELECT puntos_psicologia FROM registro WHERE idregistro= :id");
    puntos.bindValue(":id", id_usuario);
    if(!puntos.exec()){
        QMessageBox::critical(this,"¡Error!","No se logro obtener su puntaje");
    }else if(!puntos.next()){
        QMessageBox::critical(this,"¡Error!","No se devolvio su puntaje");
    }else{

        int punto = puntos.value(0).toInt();
        if(punto <= 250){
            pixmap.load(":/imagenes/level1_psico.png");
        }else if(punto<=500){
            pixmap.load(":/imagenes/level2_psico.png");
        }else if(punto<=1000){
            pixmap.load(":/imagenes/level3_psico.png");
        }else if(punto<=2500){
            pixmap.load(":/imagenes/level4_psico.png");
        }else{
            pixmap.load(":/imagenes/level5_psico.png");
        }
        if(pixmap.isNull()) {
            QMessageBox::warning(this, "Error", "No se pudo cargar la imagen del recurso");
        } else {
            if(pixmap.width() > ui->label_7->width() || pixmap.height() > ui->label_7->height()) {
                QPixmap scaledPixmap = pixmap.scaled(ui->label_7->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation);
                ui->label_7->setPixmap(scaledPixmap);
            } else {
                ui->label_7->setPixmap(pixmap);
            }
        }
    }

}
//ACTUALIZO TABLA DE OJBETIVOS PENDIENTES------------------------------------------------
void psicologia::actualizar_table_pend()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery queryPendientes (db);
    queryPendientes.prepare(R"(
    SELECT
        o.idobjetivos AS Indice,
        o.nombreobjetivo AS objetivo,
        c.nombrecategoria AS categoria,
        CASE WHEN c.tengo_horario = 1 THEN h.rango_ini ELSE NULL END AS rango_ini,
        CASE WHEN c.tengo_horario = 1 THEN h.rango_fin ELSE NULL END AS rango_fin
    FROM usuario_objetivo uo
    JOIN objetivos o ON uo.idobjetivos = o.idobjetivos
    JOIN categoria c ON o.idcategoria = c.idcategoria
    LEFT JOIN objetivo_horario oh
           ON oh.idusuario_objetivo = uo.idusuario_objetivo
    LEFT JOIN horario h
           ON h.idhorario = oh.idhorario
    LEFT JOIN usuario_completacion uc
           ON (
                (uc.idobjetivo_horario = oh.idobjetivo_horario)
                OR (uc.idusuario_objetivo = uo.idusuario_objetivo)
              )
           AND uc.fecha = CURDATE()
    WHERE uo.idregistro = :idusuario
      AND c.arbol_ind = 2
      AND (
            c.tengo_horario = 0
            OR h.dia = :dia
          )
      AND uc.idusuario_completacion IS NULL
    ORDER BY o.nombreobjetivo;
)");
    queryPendientes.bindValue(":idusuario", id_usuario);
    queryPendientes.bindValue(":dia", nombreDia);
    queryPendientes.exec();

    modeloPendientes->setQuery(std::move(queryPendientes));
}
//actualiza table de los completados
void psicologia::actualizar_table_comp()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery queryCompletados (db);
    //devuelve los objetivos que el usuario haya completado hoy
    queryCompletados.prepare(R"(
    SELECT
        o.idobjetivos AS Indice,
        o.nombreobjetivo AS objetivo,
        c.nombrecategoria AS categoria,
        CASE WHEN c.tengo_horario = 1 THEN h.rango_ini ELSE NULL END AS rango_ini,
        CASE WHEN c.tengo_horario = 1 THEN h.rango_fin ELSE NULL END AS rango_fin
    FROM usuario_objetivo uo
    JOIN objetivos o ON uo.idobjetivos = o.idobjetivos
    JOIN categoria c ON o.idcategoria = c.idcategoria
    LEFT JOIN objetivo_horario oh
           ON oh.idusuario_objetivo = uo.idusuario_objetivo
    LEFT JOIN horario h
           ON h.idhorario = oh.idhorario
    LEFT JOIN usuario_completacion uc
           ON (
                (uc.idobjetivo_horario = oh.idobjetivo_horario)
                OR (uc.idusuario_objetivo = uo.idusuario_objetivo)
              )
           AND uc.fecha = CURDATE()
    WHERE uo.idregistro = :idusuario
      AND c.arbol_ind = 2
      AND (
            c.tengo_horario = 0
            OR h.dia = :dia
          )
      AND uc.idusuario_completacion IS NOT NULL
    ORDER BY o.nombreobjetivo;
)"); //detalles: uso case para que solo agarre los rangos en caso de que existan
    //uso "or" en las condiciones where y join para que filtre de una forma u otra dependiendo de la existencia de obj_horario
    queryCompletados.bindValue(":idusuario", id_usuario);
    queryCompletados.bindValue(":dia", nombreDia);
    queryCompletados.exec();
    modeloCompletados->setQuery(std::move(queryCompletados));
}

void psicologia::on_tableView_clicked(const QModelIndex &index)
{
    int fila = index.row();
    const QAbstractItemModel *modelo = index.model();
    QVariant indice = modelo->data(modelo->index(fila, 0), Qt::DisplayRole);
    idobj = indice.toInt();
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameHorario (db);
    //pregunto si el obj seleccionado tiene horario
    dameHorario.prepare("SELECT c.tengo_horario FROM categoria c "
                        "JOIN objetivos o ON o.idcategoria = c.idcategoria "
                        "WHERE o.idobjetivos = :idobj");
    dameHorario.bindValue(":idobj", idobj);
    if (!dameHorario.exec())
        QMessageBox::critical(this,"ben 10 es alto superheroe", dameHorario.lastError().text());
    dameHorario.next();
    if(dameHorario.value(0).toInt() == 1){
        //tiene horario, entonces horario = true
        horario = true;
        //y guardo el rango de inicio y fin de dicho horario
        QString rango_ini = modelo->data(modelo->index(fila, 3), Qt::DisplayRole).toString();
        QString rango_fin = modelo->data(modelo->index(fila, 4), Qt::DisplayRole).toString();
        QSqlQuery dameIdHora(db);
        //para luego agarrar ese obj_horario en especifico en caso de que quiera completarlo
        dameIdHora.prepare(R"(
        SELECT oh.idobjetivo_horario
        FROM objetivo_horario oh
        JOIN horario h ON h.idhorario = oh.idhorario
        WHERE oh.idusuario_objetivo IN (
            SELECT uo.idusuario_objetivo
            FROM usuario_objetivo uo
            WHERE uo.idobjetivos = :idobj
              AND uo.idregistro = :idreg
        )
        AND h.dia = :dia
        AND h.rango_ini = :rango_ini
        AND h.rango_fin = :rango_fin
    )");
        dameIdHora.bindValue(":idobj", idobj);
        dameIdHora.bindValue(":idreg", id_usuario);
        dameIdHora.bindValue(":dia", nombreDia);
        dameIdHora.bindValue(":rango_ini", rango_ini);
        dameIdHora.bindValue(":rango_fin", rango_fin);
        if (dameIdHora.exec() && dameIdHora.next()) {
            idobj_hora = dameIdHora.value(0).toInt();
        }
    } else { //si no tiene, horario = false
        horario = false;
    }
    ui->pushButton_4->setVisible(true);
}



void psicologia::on_pushButton_4_clicked()
{
    QMessageBox::StandardButton chek;
    chek = QMessageBox::question(this,"SIN ESCUSAS","¿Marcar este objetivo como completado? (no te mientas a vos mismo)",QMessageBox::Yes | QMessageBox::No);

    if (chek == QMessageBox::Yes) {
        QSqlDatabase db = QSqlDatabase::database();
        QSqlQuery marcarCompletado (db);
        //si el obj tiene horario, uso ese id para filtrar cual actualizo
        if (horario) {
            marcarCompletado.prepare(
                "UPDATE usuario_completacion uc "
                "SET uc.fecha = CURDATE() "
                "WHERE uc.idobjetivo_horario = :idhora"
                );
            marcarCompletado.bindValue(":idhora", idobj_hora);
        } else { //sino, uso idobjetivos
            marcarCompletado.prepare(
                "UPDATE usuario_completacion uc "
                "JOIN usuario_objetivo uo ON uc.idusuario_objetivo = uo.idusuario_objetivo "
                "SET uc.fecha = CURDATE() "
                "WHERE uo.idobjetivos = :idobj "
                "AND uo.idregistro = :idreg"
                );
            marcarCompletado.bindValue(":idobj", idobj);
            marcarCompletado.bindValue(":idreg", id_usuario);
        }
        if (!marcarCompletado.exec()) {
            QMessageBox::critical(this, "MOGO", "error bobo: " + marcarCompletado.lastError().text());
        } else {
            QSqlQuery sumoPuntos(db);
            sumoPuntos.prepare( //y actualizo el puntaje en la db
                "UPDATE registro r "
                "JOIN usuario_objetivo uo ON uo.idregistro = r.idregistro "
                "JOIN objetivos o ON o.idobjetivos = uo.idobjetivos "
                "LEFT JOIN objetivo_horario oh ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                "SET r.puntos_salud = r.puntos_salud + o.valor "
                "WHERE o.idobjetivos = :idobj "
                "AND r.idregistro = :iduser");
            sumoPuntos.bindValue(":iduser", id_usuario);
            sumoPuntos.bindValue(":idobj", idobj);

            if (!sumoPuntos.exec()) {
                QMessageBox::critical(this, "ERROR", "bobo: " + sumoPuntos.lastError().text());
            }

            QMessageBox::information(this, "HECHO", "Ya se sumó tu puntaje");
            actualizar_table_comp();
            actualizar_table_pend();
            ui->pushButton_4->setVisible(false);
        }
    }
}

