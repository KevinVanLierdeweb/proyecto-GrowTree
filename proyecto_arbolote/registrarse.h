#ifndef REGISTRARSE_H
#define REGISTRARSE_H

#include <QWidget>
#include <QSignalMapper>
#include <QMainWindow>
#include <QDateTime>
namespace Ui {
class registrarse;
}

class registrarse : public QWidget
{
    Q_OBJECT

public:
    explicit registrarse(QWidget *parent = nullptr);
    ~registrarse();
signals:
    //la señal que se envia a mainwindow
    void ventanaCerrada();

private slots:
    //declaro funciones
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

    void closeEvent(QCloseEvent *event);

    void on_pushButton_3_clicked();

private:
    //todo es ingresado por el usuario
    //contraseña creada
    QString contrareal;
    //usuario creado
    QString usuario;
    Ui::registrarse *ui;
    //hora de sueño inicial entre semana
    QTime entre_ini;
    //hora de sueño final entre semana
    QTime entre_fin;
    //hora de sueño inicial fin de semana
    QTime fin_ini;
    //hora de sueño final fin de semana
    QTime fin_fin;
    //altura
    QString alturat;
    //peso
    QString pesot;
    //variable bandera para cuando ingresa horarios de entre semana o fin de semana
    int avance;
    //funcion que verifica que los horarios sean ingresados correctamente
    bool verificar_horario(QTime ini,QTime fin);
};

#endif // REGISTRARSE_H
