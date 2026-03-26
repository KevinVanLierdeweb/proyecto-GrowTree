#ifndef PERFIL_H
#define PERFIL_H

#include <QWidget>

namespace Ui {
class perfil;
}

class perfil : public QWidget
{
    Q_OBJECT

public:
    explicit perfil(int id_usuario,QWidget *parent = nullptr);
    ~perfil();

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_3_clicked();

    void on_pushButton_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_6_clicked();

private:
    Ui::perfil *ui;
    int id_usuario; //variable recibida del mainwindow
    QString user;   //username del usuario
    int altura;     //altura del usuario
    double peso;   //peso del usuario
    void obtener_porc_completacion(int arbol, QString nom_arbol);
    QString texto_porc; //el texto que mostrara el label de porcentaje
    bool verificar_horario(QTime ini, QTime fin, QString sueno);
};

#endif // PERFIL_H
