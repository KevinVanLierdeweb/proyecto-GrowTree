#ifndef OBJETIVO_H
#define OBJETIVO_H

#include <QWidget>
#include <QSqlDatabase>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QTime>

namespace Ui {
class objetivo;
}

class objetivo : public QWidget
{
    Q_OBJECT

public:
    explicit objetivo(int id_usuario,QWidget *parent = nullptr);
    ~objetivo();
private slots:
    void on_tableView_clicked(const QModelIndex &index);

    void on_pushButton_clicked();

    void on_comboBox_currentIndexChanged(int index);

    void on_pushButton_2_clicked();

    void on_tableView_2_clicked(const QModelIndex &index);

    void on_pushButton_3_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_7_clicked();

    void on_pushButton_8_clicked();

    void on_horizontalSlider_valueChanged(int value);

private:
    Ui::objetivo *ui;
    void actualizar_table(int arbolito);
    void actualizar_mi_table(int arbolito);
    void ocultar_mostrar_cosos(bool a);
    void ocultar_detalles(bool a);
    void ocultar_nuevo_obj(bool a);
    void ocultar_elim(bool a);
    void nuevaVentana(QWidget *ventana);
    void crear_usu_comp(int idusu_obj, bool hora);

    QList<QPair<QTime, QTime>> tieneDisponibilidad(const QString &dia, int duracionMinutos);
    int iduser; //DEBE LLEGAR COMO PARAMETRO DE LA VENTANA PRINCIPAL
    int idobj; //id seleccionado del table de arriba
    int mi_idobj; //id seleccionado de "mi_table"
    int puntaje; //puntaje sleeccionado al ingresar un obj a la lista
    int duracion; //duracion seleccionada al agregar un obj de la lista a los tuyios
    bool mio; //devuelve true si el obj seleccionado ya esta agregado a los tuyios
    bool horario; //devuelve tru si el seleccionado tiene horario
    bool comida; //devuelve tru si el seleccionado es de comida
    int idobj_comida; //guarda el id de obj_nutricion
    QList<QPair<QTime,QTime>> huecos; //lista de los hjorarios libres
};

#endif // OBJETIVO_H
