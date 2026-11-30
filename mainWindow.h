#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include "Nivel1.h"
#include "Nivel2.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_BtnNivel1_clicked();
    void on_BtnNivel2_clicked();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    Nivel1* primerNivel;
    Nivel2* segundoNivel;

    void ocultarSelectorNivel();
};

#endif // MAINWINDOW_H