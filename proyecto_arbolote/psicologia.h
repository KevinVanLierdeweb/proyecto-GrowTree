#ifndef PSICOLOGIA_H
#define PSICOLOGIA_H

#include <QWidget>
#include <QDate>
#include <QPixmap>
#include <QSqlQueryModel>
namespace Ui {
class psicologia;
}

class psicologia : public QWidget
{
    Q_OBJECT

public:
    explicit psicologia(int id_usuario,QWidget *parent = nullptr);
    ~psicologia();

private slots:
    void on_pushButton_clicked();

    void on_calendarWidget_clicked(const QDate &date);

    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void cargar_arbol();

    void on_tableView_clicked(const QModelIndex &index);

    void actualizar_table_pend();

    void actualizar_table_comp();

    void on_pushButton_4_clicked();

private:
    //variable recibida de mainwindow
    int id_usuario;
    //fecha seleccionada del calendario
    QDate fechaSeleccionada;
    //se almacena la imagen del fondo
    QPixmap pixmap;
    //nombre del dia
    QString nombreDia;
    //id del objetivo
    int idobj;
    //true si el obj seleccionado tiene horario
    bool horario;
    //guarda el id del obj_horario
    int idobj_hora;
    QSqlQueryModel *modeloPendientes; //variables irrelevantes para actualizar tables, una forma distinta similar
    QSqlQueryModel *modeloCompletados;
    Ui::psicologia *ui;
};

#endif // PSICOLOGIA_H
