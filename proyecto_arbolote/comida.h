#ifndef COMIDA_H
#define COMIDA_H

#include <QWidget>

#include <QSqlQueryModel>

namespace Ui {
class comida;
}

class comida : public QWidget
{
    Q_OBJECT

public:
    explicit comida(int id_usuario, int idobj_comida, QWidget *parent = nullptr);
    ~comida();

private slots: //declaracion de slots
    void on_btn_comida_clicked();

    void on_comboBox_currentIndexChanged(int index);

    void on_btn_comida_3_clicked();

    void on_btn_comida_2_clicked();

    void on_horizontalSlider_sliderMoved(int position);

    void on_tableView_clicked(const QModelIndex &index);

    void on_btn_comida_4_clicked();

private:
    Ui::comida *ui;
    int iduser; //iduser llgea como parametro
    int id_reg_selec; //id seleccionado del table
    int idobj_comida; //llega como parametro, se obtiene desde "arbol_salud"
    QString obj_comida; //no es necesaria esta variable creo, el string de si es defi o vol
    void actualizar_table();
    void chequeo_fechas();
    void calcular_cumplimiento(QDate dia);
    int verif_ingreso();
    bool prote_comp; //true si completó las cosas
    bool grasa_comp;
    bool carbo_comp;
    int dieta_comp;

    float obj_prote, obj_carbo, obj_grasa; //gr de macros a alcanzar

    QSqlQueryModel *modelo; //modelo para actualizar tables
};

#endif // COMIDA_H
