#ifndef MAINWIN_H
#define MAINWIN_H

#include <QMainWindow>
#include <QMdiSubWindow>
#include <QWidget>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class mainwin;
}
QT_END_NAMESPACE

class mainwin : public QMainWindow
{
    Q_OBJECT

public:
    mainwin(QWidget *parent = nullptr);
    void loadSubWindow(QWidget *ventana);
    void centrarVentana();
    ~mainwin();

private slots:
    void on_pushButton_3_clicked();

    void on_pushButton_clicked();



    void ocultarMdiArea();

    void on_pushButton_7_clicked();

    void on_pushButton_6_clicked();

    void on_pushButton_4_clicked();

    void on_pushButton_8_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_2_clicked();

private:
    void centrar_ventana(QMdiArea *mdi, QMdiSubWindow *sub);
    void cerrar_ventana_inicio();
    bool band_ini; //true cuando inicio se cierre
    Ui::mainwin *ui;
    //fondo
    QPixmap fondo;
    //bandera de verificacion
    bool verif=false;
    //id de quien inicio sesion
    int id_usuario;
};
#endif // MAINWIN_H
