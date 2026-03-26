#include "arbol_salud.h"
#include "ui_arbol_salud.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QDate>
#include <QMdiSubWindow>
#include <QPixmap>
#include "comida.h"
#include "gimnasio.h"
#include <mainwin.h>

arbol_salud::arbol_salud(int id_usuario, QWidget *parent)
    : QWidget(parent), ui(new Ui::arbol_salud)
    , idreg(id_usuario)
{
    ui->setupUi(this);
    ui->pushButton_3->setVisible(false);
    // Obtener puntero al mainwin
    ventanaPrincipal = qobject_cast<mainwin*>(parent);
    QPixmap map= QPixmap (":/imagenes/fondo_salud.png");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    comid = false;
    gym = false;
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
    cargar_arbol();

    QSqlDatabase db = QSqlDatabase::database();

    modeloPendientes = new QSqlQueryModel(this);
    modeloCompletados = new QSqlQueryModel(this);

    actualizar_table_comp();
    actualizar_table_pend();

    ui->tableView->setModel(modeloPendientes);
    ui->tableView_2->setModel(modeloCompletados);
    //select para ver si algun obj es de gym o dieta
    QSqlQuery dameGym (db);
    dameGym.prepare("SELECT o.idobjetivos, o.idcategoria "
                    "FROM objetivos o "
                    "JOIN usuario_objetivo uo ON o.idobjetivos = uo.idobjetivos "
                    "WHERE uo.idregistro = :iduser");
    dameGym.bindValue(":iduser", idreg);
    dameGym.exec();
    while(dameGym.next()){
        if (dameGym.value(0).toInt() == 1)
            gym = true;
        //qDebug()<< "IDCATEGORIA DE: " << dameGym.value(0).toString() << " es "<< dameGym.value(1).toString();
        if (dameGym.value(1).toInt() == 15){
            comid = true;
            idobj_comida = dameGym.value(0).toInt();
        }
    }
    //consulta que devuelve nombre de aquellos objetivos que lleven mas de 5 dias sin ser completados
    QSqlQuery chekConstancia (db);
    chekConstancia.prepare(R"(
            SELECT
                o.nombreobjetivo,
                DATEDIFF(CURDATE(), MAX(uc.fecha)) AS dias_desde_ultimo,
                o.idobjetivos
            FROM usuario_objetivo uo
            JOIN objetivos o ON o.idobjetivos = uo.idobjetivos
            JOIN categoria c ON c.idcategoria = o.idcategoria
            LEFT JOIN objetivo_horario oh
                   ON oh.idusuario_objetivo = uo.idusuario_objetivo
            LEFT JOIN usuario_completacion uc
                   ON (uc.idobjetivo_horario = oh.idobjetivo_horario
                       OR uc.idusuario_objetivo = uo.idusuario_objetivo)
            WHERE uo.idregistro = :idusuario
              AND c.arbol_ind = 1
            GROUP BY o.nombreobjetivo, o.idobjetivos
            HAVING dias_desde_ultimo > 5;
    )"); //detalles: datediff devuelve la diferencia entre 2 fechas
    chekConstancia.bindValue(":idusuario", idreg);
    if (!chekConstancia.exec()){
        QMessageBox::critical(this, "error", "enc onsulta boba " + chekConstancia.lastError().text());
    } else {
        //genero una variable "lista" que contendra aquellos objetivos que devuelva la consulta
        QString lista;
        while (chekConstancia.next()){
            QString nomObj = chekConstancia.value(0).toString();
            lista += " - " + nomObj + "\n";
            //y resto los puntos correspondientes a dicho objetivo, x3
            QSqlQuery restoPuntos(db);
            restoPuntos.prepare(
                "UPDATE registro r "
                "JOIN usuario_objetivo uo ON uo.idregistro = r.idregistro "
                "JOIN objetivos o ON o.idobjetivos = uo.idobjetivos "
                "LEFT JOIN objetivo_horario oh ON oh.idusuario_objetivo = uo.idusuario_objetivo "
                "SET r.puntos_salud = r.puntos_salud - o.valor * 3 "
                "WHERE o.idobjetivos = :idobj "
                "AND r.idregistro = :iduser"
                );
            restoPuntos.bindValue(":iduser", idreg);
            restoPuntos.bindValue(":idobj", chekConstancia.value(2).toInt());

            if (!restoPuntos.exec()) {
                QMessageBox::critical(this, "ERROR", "bobo: " + restoPuntos.lastError().text());
            }
        }
        //si la lista tiene al menos un objetivo, le mando una advertencia al usuario
        if(!lista.isEmpty()){
            QMessageBox::warning(this, "Advertencia", "Llevas varios dias sin cumplir los siguientes objetivos:\n" + lista);
        }
    }
}

arbol_salud::~arbol_salud()
{
    delete ui;
}
//BOTON DETALLE RUTINA
void arbol_salud::on_pushButton_clicked()
{
    if (!gym)
        QMessageBox::information(this, "ADVERTENCIA", "No está disponible");
    else
        nuevaVentanita(new gimnasio(idreg,this));
}
//BOTON DETALLE DE DIETA
void arbol_salud::on_pushButton_2_clicked()
{
    if (!comid)
        QMessageBox::information(this, "ADVERTENCIA", "No está disponible");
    else
        nuevaVentanita(new comida(idreg,idobj_comida,this));
}
//nueva ventana
void arbol_salud::nuevaVentanita(QWidget *ventanita) //ESTA FUNCION DEBE HACER QUE SE ABRA D OTRA FORMA
{
    if (ventanaPrincipal) {
        ventanaPrincipal->loadSubWindow(ventanita);
    } else {
        QMessageBox::warning(this, "Error", "No se puede abrir la ventana en el área principal.");
        ventanita->deleteLater();
    }
}
//ACTUALIZA TABLE DE PENDIENTES
void arbol_salud::actualizar_table_pend()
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
      AND c.arbol_ind = 1
      AND c.nombrecategoria != 'alimentacion'
      AND (
            c.tengo_horario = 0
            OR h.dia = :dia
          )
      AND uc.idusuario_completacion IS NULL
    ORDER BY o.nombreobjetivo;
)");
    queryPendientes.bindValue(":idusuario", idreg);
    queryPendientes.bindValue(":dia", nombreDia);
    queryPendientes.exec();

    modeloPendientes->setQuery(std::move(queryPendientes));
}
//ACTUALIZA TABLE DE COMPLETADOS
void arbol_salud::actualizar_table_comp()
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
      AND c.arbol_ind = 1
      AND c.nombrecategoria != 'alimentacion'
      AND (
            c.tengo_horario = 0
            OR h.dia = :dia
          )
      AND uc.idusuario_completacion IS NOT NULL
    ORDER BY o.nombreobjetivo;
)"); //detalles: uso case para que solo agarre los rangos en caso de que existan
    //uso "or" en las condiciones where y join para que filtre de una forma u otra dependiendo de la existencia de obj_horario
    queryCompletados.bindValue(":idusuario", idreg);
    queryCompletados.bindValue(":dia", nombreDia);
    queryCompletados.exec();
    modeloCompletados->setQuery(std::move(queryCompletados));
}
//CLICKEA TABLEVIEW "PENDIENTES"
void arbol_salud::on_tableView_clicked(const QModelIndex &index)
{
    //guardo en "fila" la seleccionada
    int fila = index.row();
    const QAbstractItemModel *modelo = index.model();
    //y en "indice" el ID de dicha fila (luego lo paso a int en idobj)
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
        dameIdHora.bindValue(":idreg", idreg);
        dameIdHora.bindValue(":dia", nombreDia);
        dameIdHora.bindValue(":rango_ini", rango_ini);
        dameIdHora.bindValue(":rango_fin", rango_fin);
        if (dameIdHora.exec() && dameIdHora.next()) {
            idobj_hora = dameIdHora.value(0).toInt();
        }
    } else { //si no tiene, horario = false
        horario = false;
    }
    ui->pushButton_3->setVisible(true);
}
//BOTON "COMPLETADO"
void arbol_salud::on_pushButton_3_clicked()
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
            marcarCompletado.bindValue(":idreg", idreg);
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
            sumoPuntos.bindValue(":iduser", idreg);
            sumoPuntos.bindValue(":idobj", idobj);

            if (!sumoPuntos.exec()) {
                QMessageBox::critical(this, "ERROR", "bobo: " + sumoPuntos.lastError().text());
            }

            QMessageBox::information(this, "HECHO", "Ya se sumó tu puntaje");
            actualizar_table_comp();
            actualizar_table_pend();
            ui->pushButton_3->setVisible(false);
        }
    }
}

void arbol_salud::cargar_arbol()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery puntos(db);
    puntos.prepare("SELECT puntos_salud FROM registro WHERE idregistro= :id");
    puntos.bindValue(":id", idreg);
    if(!puntos.exec()){
        QMessageBox::critical(this,"¡Error!","No se logro obtener su puntaje");
    }else if(!puntos.next()){
        QMessageBox::critical(this,"¡Error!","No se devolvio su puntaje");
    }else{

        int punto = puntos.value(0).toInt();
        if(punto <= 250){
            pixmap.load(":/imagenes/level1_salud.png");
        }else if(punto<=500){
            pixmap.load(":/imagenes/level2_salud.png");
        }else if(punto<=1000){
            pixmap.load(":/imagenes/level3_salud.png");
        }else if(punto<=2500){
            pixmap.load(":/imagenes/level4_salud.png");
        }else {
            pixmap.load(":/imagenes/level5_salud.png");
        }
        if(pixmap.isNull()) {
            QMessageBox::warning(this, "Error", "No se pudo cargar la imagen del recurso");
        } else {
            if(pixmap.width() > ui->arbol->width() || pixmap.height() > ui->arbol->height()) {
                QPixmap scaledPixmap = pixmap.scaled(ui->arbol->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation);
                ui->arbol->setPixmap(scaledPixmap);
            } else {
                ui->arbol->setPixmap(pixmap);
            }
        }
    }

}
