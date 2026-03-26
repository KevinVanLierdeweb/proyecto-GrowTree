#ifndef AGENDA_H
#define AGENDA_H

#include <QWidget>

namespace Ui {
class agenda;
}

class agenda : public QWidget
{
    Q_OBJECT

public:             //recibimiento de variable del mainwindow
    explicit agenda(int id_usuario,QWidget *parent = nullptr);
    ~agenda();

private slots:
    //declaro funciones
    void on_pushButton_clicked();

    void on_comboBox_currentIndexChanged(int index);

    void on_tableView_clicked(const QModelIndex &index);

    void on_pushButton_2_clicked();

    void on_pushButton_5_clicked();

    void on_tableView_2_clicked(const QModelIndex &index);

    void on_comboBox_2_currentIndexChanged(int index);

    void on_pushButton_6_clicked();


    void on_pushButton_3_clicked();

private:

    int idobj;     //idojbetivo obtenido del tableview
    Ui::agenda *ui;
    int id_usuario;  //id de quien inicio sesion
    QString strfecha;  //fecha de combobox
    QString strfecha2; //fecha del combobox_2
    int idmod;         //id de objetivo a modificar de tableview_2
    QString ini;       //horario inicial en QString
    QString fin;      //horario final en QString
    void actualizando_horario(QTime inicio, QTime final);  //actualizo horarios
};

#endif // AGENDA_H
