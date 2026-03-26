#ifndef ARBOL_SALUD_H
#define ARBOL_SALUD_H

#include <QWidget>
#include <QSqlQueryModel>
#include <QPixmap>
class mainwin;

namespace Ui {
class arbol_salud;
}

class arbol_salud : public QWidget
{
    Q_OBJECT

public:
    explicit arbol_salud(int id_usuario, QWidget *parent = nullptr);
    ~arbol_salud();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void on_tableView_clicked(const QModelIndex &index);

    void on_pushButton_3_clicked();

    void cargar_arbol();

private:
    Ui::arbol_salud *ui;
    void nuevaVentanita(QWidget *ventanita);
    void actualizar_table_pend();
    void actualizar_table_comp();

    int idreg; //iduser, parametro
    bool selec_dia; //sera true si el usuario selecciono un dia del combo
    bool comid; //sera true cuando encuentre un obj q corresponda a alimentacion
    int idobj_comida; //id del obj nutricion
    bool gym; //sera true cuando encuentre obj q sea gym
    int idobj; //id seleccionado del table
    int idobj_hora; //va a guardar el id_obj_horario en caso de que lo tenga
    QString nombreDia; //nombre de dia actual
    QSqlQueryModel *modeloPendientes; //variables "model" para actualizar tables
    QSqlQueryModel *modeloCompletados;
    mainwin *ventanaPrincipal; //puntero al mainwindow
    QPixmap pixmap; //imagen del arbol
    bool horario; //sera true si el seleccionado tiene horario
};

#endif // ARBOL_SALUD_H
