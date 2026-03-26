#ifndef GIMNASIO_H
#define GIMNASIO_H

#include <QWidget>

namespace Ui {
class gimnasio;
}

class gimnasio : public QWidget
{
    Q_OBJECT

public:
    explicit gimnasio(int id_usuario,QWidget *parent = nullptr);
    ~gimnasio();

private slots:
    void on_comboBox_2_currentIndexChanged(int index);

    void on_btn_eje_clicked();

    void on_tableView_2_clicked(const QModelIndex &index);

    void on_pushButton_clicked();

    void on_combo_dias_currentTextChanged(const QString &arg1);

    void on_combo_musc_currentIndexChanged(int index);

    void on_pushButton_2_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_5_clicked();

private:
    Ui::gimnasio *ui;
    int iduser; //parametro
    int ideje; //id seleccionado del tbale
    void actualizar_table();
    QString nombreDia; //nombre del dia de hoy
    QString nombreEjercicio; //nombre del eje seleccionado del combo creo
    QString nombreCat; //cat seleccionada del combo croe
};

#endif // GIMNASIO_H
