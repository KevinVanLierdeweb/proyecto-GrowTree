#ifndef INICIO_H
#define INICIO_H

#include <QWidget>

namespace Ui {
class inicio;
}

class inicio : public QWidget
{
    Q_OBJECT

public:
    explicit inicio(int id_usuario, QWidget *parent = nullptr);
    ~inicio();

private:
    Ui::inicio *ui;
    int id_usuario; //variable recibida del mainwindow
    double porc_total; //contendra la suma de los 3 porcentajes para un promedio gral
    void obtener_porc_completacion(int arbol, QString nom_arbol);
    QString texto_porc; //el texto que mostrara el label de porcentaje
};

#endif // INICIO_H
