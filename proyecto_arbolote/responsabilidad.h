#ifndef RESPONSABILIDAD_H
#define RESPONSABILIDAD_H

#include <QWidget>
#include <QDate>
#include <QPixmap>
#include <QSqlQueryModel>
#include <QStandardItemModel>
namespace Ui {
class responsabilidad;
}

class responsabilidad : public QWidget
{
    Q_OBJECT

public:
    explicit responsabilidad(int id_usuario,QWidget *parent = nullptr);
    ~responsabilidad();

private slots:
    void cargar_arbol();

    void actualizar_table_pend();

    void actualizar_table_comp();

    void on_tableView_clicked(const QModelIndex &index);

    void on_pushButton_4_clicked();

    void on_pushButton_2_clicked();

    void cargarAdicciones();

    void actualizarContadores();

    void on_tableView_3_clicked(const QModelIndex &index);

    void on_pushButton_3_clicked();

    void on_pushButton_5_clicked();

    void on_pushButton_clicked();

    void sumarpuntos();

private:
    Ui::responsabilidad *ui;
    QString nombreDia;
    QPixmap pixmap;
    int id_usuario;
    int idobj;
    QSqlQueryModel *modeloPendientes; //variables irrelevantes para actualizar tables, una forma distinta similar
    QSqlQueryModel *modeloCompletados;
    int idadi;
    //true si el obj selec tiene hora
    bool horario;
    //guarda id obj hora del obj seleccionado
    int idobj_hora;
    QTimer *timer;
    QStandardItemModel *modelo;

    QString calcularTiempo(const QDateTime &ultimaVez);
};

#endif // RESPONSABILIDAD_H
