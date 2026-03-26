#include "responsabilidad.h"
#include "ui_responsabilidad.h"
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
#include <QTimer>
#include <QDateTime>

responsabilidad::responsabilidad(int id_usuario,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::responsabilidad)
    ,id_usuario(id_usuario)
{
    ui->setupUi(this);
    ui->widget->setVisible(false);
    ui->pushButton_4->setVisible(false);
    idadi=-1;
    QPixmap map= QPixmap (":/imagenes/fondo_respo.png");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    //asigno el modelo para adicciones
    modelo = new QStandardItemModel(this);
    modelo->setHorizontalHeaderLabels({"ID", "Adicción", "Días", "Horas", "Minutos", "Segundos"});
    ui->tableView_3->setModel(modelo);
    //oculto el id del modelo del tableview 3
     ui->tableView->setColumnHidden(0, true);
    // ajusto a ancho de columnas
    ui->tableView->setColumnWidth(1, 200); // nombre
    ui->tableView->setColumnWidth(2, 80);  // días
    ui->tableView->setColumnWidth(3, 80);  // horas
    ui->tableView->setColumnWidth(4, 80);  // minutos
    ui->tableView->setColumnWidth(5, 80);  // segundos
    sumarpuntos();

    // creo timer para actualizar cada segundo
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &responsabilidad::actualizarContadores);
    cargarAdicciones();

    // inicio el timer
    timer->start(1000); // actualizo cada 1 segundo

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

    modeloPendientes = new QSqlQueryModel(this);
    modeloCompletados = new QSqlQueryModel(this);

    actualizar_table_comp();
    actualizar_table_pend();

    ui->tableView->setModel(modeloPendientes);
    ui->tableView_2->setModel(modeloCompletados);
}

responsabilidad::~responsabilidad()
{
    delete ui;
}

void responsabilidad::cargar_arbol()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery puntos(db);
    puntos.prepare("SELECT puntos_responsabilidad FROM registro WHERE idregistro= :id");
    puntos.bindValue(":id", id_usuario);
    if(!puntos.exec()){
        QMessageBox::critical(this,"¡Error!","No se logro obtener su puntaje");
    }else if(!puntos.next()){
        QMessageBox::critical(this,"¡Error!","No se devolvio su puntaje");
    }else{

        int punto = puntos.value(0).toInt();
        if(punto <= 250){
            pixmap.load(":/imagenes/level1_respo.png");
        }else if(punto<=500){
            pixmap.load(":/imagenes/level2_respo.png");
        }else if(punto<=1000){
            pixmap.load(":/imagenes/level3_respo.png");
        }else if(punto<=2500){
            pixmap.load(":/imagenes/level4_respo.png");
        }else {
            pixmap.load(":/imagenes/level5_respo.png");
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

void responsabilidad::actualizar_table_pend()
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
      AND c.arbol_ind = 3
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
//actualiza table de los comletados
void responsabilidad::actualizar_table_comp()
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
      AND c.arbol_ind = 3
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

void responsabilidad::on_tableView_clicked(const QModelIndex &index)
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




void responsabilidad::on_pushButton_4_clicked()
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


void responsabilidad::on_pushButton_2_clicked()
{
    QString nom = ui->lineEdit->text().trimmed();

    if (nom.isEmpty()) {
        QMessageBox::warning(this, "Advertencia", "Debe ingresar un nombre");
        return;
    }
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery insertar(db);
    QDateTime fechanow = QDateTime::currentDateTime();
    insertar.prepare("INSERT INTO adicciones (idregistro, nombre, ultima_vez) "
                     "VALUES (:id, :nombre, :fecha)");
    insertar.bindValue(":id", id_usuario);
    insertar.bindValue(":nombre", nom);
    insertar.bindValue(":fecha",fechanow);
    if(!insertar.exec()){
        QMessageBox::critical(this, "¡Error!", "No se logro ingresar la adiccion");
        return;
    }
    QMessageBox::information(this, "¡Felicidades!", "Es tu primer paso!!!");
    ui->lineEdit->clear();
    cargarAdicciones();
}

void responsabilidad::actualizarContadores()
{
    QDateTime ahora = QDateTime::currentDateTime();

    for (int fila = 0; fila < modelo->rowCount(); fila++) {
        // obtengo la fecha de inicio desde el UserRole
        QDateTime ultimaVez = modelo->item(fila, 0)->data(Qt::UserRole).toDateTime();

        // calculo diferencia en una variable que pueda almacenar numeros muy grandes
        qint64 segundosTotales = ultimaVez.secsTo(ahora);

        if (segundosTotales < 0) {
            segundosTotales = 0;
        }

        // calculo días, horas, minutos y segundos
        int dias = segundosTotales / 86400;
        int horas = (segundosTotales % 86400) / 3600;
        int minutos = (segundosTotales % 3600) / 60;
        int segundos = segundosTotales % 60;

        // actualizo las celdas
        modelo->item(fila, 2)->setText(QString::number(dias));
        modelo->item(fila, 3)->setText(QString::number(horas));
        modelo->item(fila, 4)->setText(QString::number(minutos));
        modelo->item(fila, 5)->setText(QString::number(segundos));

    }
}

void responsabilidad::cargarAdicciones()
{
    //limpio el tableview
    modelo->removeRows(0, modelo->rowCount());

    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulta(db);
    consulta.prepare("SELECT idadicciones, nombre, ultima_vez "
                     "FROM adicciones "
                     "WHERE idregistro = :id "
                     "ORDER BY ultima_vez DESC");
    consulta.bindValue(":id", id_usuario);

    if (!consulta.exec()) {
        QMessageBox::critical(this, "Error","No se pudieron cargar las adicciones: " + consulta.lastError().text());
        return;
    }
    //mientras hayan adicciones
    while (consulta.next()) {
        //guardo datos
        int id = consulta.value(0).toInt();
        QString nombre = consulta.value(1).toString();
        QDateTime fecha = consulta.value(2).toDateTime();
        //creo una lista que almacenara las celdas de las filas
        QList<QStandardItem*> fila;

        // columna 0: id
        QStandardItem *itemId = new QStandardItem(QString::number(id));
        itemId->setData(fecha, Qt::UserRole); // guardo la fecha en UserRole
        fila.append(itemId);

        // columna 1: Nombre
        QStandardItem *itemNombre = new QStandardItem(nombre);
        itemNombre->setEditable(false);
        fila.append(itemNombre);

        // columnas 2-5: días, horas, minutos, segundos
        for (int i = 0; i < 4; i++) {
            QStandardItem *item = new QStandardItem("0");
            item->setEditable(false);
            item->setTextAlignment(Qt::AlignCenter);
            fila.append(item);
        }

        modelo->appendRow(fila);
    }

    // actualizo los contadores
    actualizarContadores();
}


void responsabilidad::on_tableView_3_clicked(const QModelIndex &index)
{
    int fila = index.row();
    idadi = modelo->item(fila, 0)->text().toInt();
}


void responsabilidad::on_pushButton_3_clicked()
{
    if(idadi==-1){
        QMessageBox::information(this,"ADVERTENCIA", "Debe seleccionar una adiccion");
        return;
    }
    QMessageBox::StandardButton check;
    check = QMessageBox::question(this, "Confirmar","¿Estás seguro de eliminar este registro?",QMessageBox::Yes | QMessageBox::No);

    if (check == QMessageBox::No) {
        return;
    }
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery eliminar(db);
    eliminar.prepare("DELETE FROM adicciones WHERE idadicciones = :id");
    eliminar.bindValue(":id", idadi);
    if(!eliminar.exec()){
        QMessageBox::critical(this,"¡Error!", "No se ha podido eliminar:" + eliminar.lastError().text());
        return;
    }
    idadi=-1;
    cargarAdicciones();
    QMessageBox::information(this, "¡Exito!", "Adiccion eliminada correctamente");
}


void responsabilidad::on_pushButton_5_clicked()
{
    ui->widget->setVisible(false);
    ui->widget_2->setVisible(true);
}


void responsabilidad::on_pushButton_clicked()
{
    ui->widget->setVisible(true);
    ui->widget_2->setVisible(false);
}

void responsabilidad::sumarpuntos()
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery consulta(db);
    consulta.prepare("SELECT idadicciones, ultima_vez "
                     "FROM adicciones "
                     "WHERE idregistro = :id");
    consulta.bindValue(":id", id_usuario);

    if (!consulta.exec()) {
        QMessageBox::critical(this,"¡Error!", "No se logro obtener los datos");
        return;
    }

    int puntos = 0;

    while (consulta.next()) {
        QDateTime fecha = consulta.value(1).toDateTime();

        //calculo cuantos dias pasaron
        qint64 dias = fecha.daysTo(QDateTime::currentDateTime());

        // Por cada día completo, sumar 5 puntos
        if (dias >= 1) {
            puntos += (dias * 5);
        }
    }

    //sumo los puntos por dia de dejar adicciones
    if (puntos > 0) {
        QSqlQuery sumarPuntos(db);
        sumarPuntos.prepare("UPDATE registro SET puntos_responsabilidad = puntos_responsabilidad + :puntos "
                            "WHERE idregistro = :id");
        sumarPuntos.bindValue(":puntos", puntos);
        sumarPuntos.bindValue(":id", id_usuario);

        if (sumarPuntos.exec()) {
            QMessageBox::information(this, "¡Puntos ganados!",QString("¡Felicidades! Has ganado %1 puntos por mantener tu compromiso.").arg(puntos));
        }
    }
}

