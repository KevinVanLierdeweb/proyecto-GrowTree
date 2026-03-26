#include "inicio.h"
#include "ui_inicio.h"
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>
#include <QMessageBox>
#include <QPixmap>
inicio::inicio(int id_usuario, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::inicio)
    , id_usuario(id_usuario)
{
    ui->setupUi(this);
    ui->frame_4->setVisible(false);
    this->setMinimumSize(425, 181);    //defino tamaño minimo de la ventana para no hacerse mas pequeño de lo debido
    QPixmap map= QPixmap (":/imagenes/fondo_general.jpeg");
    QPixmap scaledPixmapFondo = map.scaled(ui->fondo->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    ui->fondo->setPixmap(scaledPixmapFondo);
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery dameNom (db);
    dameNom.prepare("SELECT username, acceso FROM registro WHERE idregistro = :id");
    dameNom.bindValue(":id", id_usuario);
    dameNom.exec();
    dameNom.next();
    ui->label->setText("Buenos dias, " + dameNom.value(0).toString() + "\n\nPuede acceder a las ventanas\nusando los botones\nen la zona inferior");
    if (dameNom.value(1).toInt() == 0){
        ui->frame_4->setVisible(true);
        ui->frame->setVisible(false);
        ui->frame_3->setVisible(false);
        ui->label_18->setText("GUIA DE BOTONES\n\n  1. Agenda: Ingresa y maneja sus horarios\n  2. Objetivos: Ingresa y elimina objetivos\n  3/4/5: Muestra objetivos asignados a dicho árbol\n  6. Perfil: Permite modificar datos personales");
        QSqlQuery act (db);
        act.prepare("UPDATE registro SET acceso = 1 WHERE idregistro = :id");
        act.bindValue(":id", id_usuario);
        if (!act.exec()){
            QMessageBox::critical(this,"ErROR", "aca " + act.lastError().text());
        }
    }
    texto_porc = "";
    porc_total=0.0;
    obtener_porc_completacion(1,"arbol salud");
    obtener_porc_completacion(2,"arbol psico");
    obtener_porc_completacion(3,"arbol respo");
    ui->label_14->setText(texto_porc.trimmed());
    ui->progre->setText("Porcentaje general: " + QString::number(porc_total/3, 'f', 2)+ "%");
    // Obtener la fecha actual y formatearla en español
    QLocale locale(QLocale::Spanish, QLocale::Argentina);
    QDate fechaActual = QDate::currentDate();
    QString fechaFormateada = locale.toString(fechaActual, "d 'de' MMMM");
    ui->dia->setText("Hoy es " + fechaFormateada);

}

inicio::~inicio()
{
    delete ui;
}

void inicio::obtener_porc_completacion(int arbol, QString nom_arbol)
{
    QStringList dias = {"domingo","lunes","martes","miercoles","jueves","viernes","sabado"};
    QString diaActual = dias[QDate::currentDate().dayOfWeek() % 7];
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
    q2.bindValue(":dia",diaActual);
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
    q.bindValue(":dia", diaActual);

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
    porc_total += porc_comp;
}
