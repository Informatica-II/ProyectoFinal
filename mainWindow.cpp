#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPixmap>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 1376, 834);
    ui->graphicsView->setScene(scene);

    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setFrameShape(QFrame::NoFrame);
    ui->graphicsView->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    setFixedSize(1376, 834);

    primerNivel = nullptr;
    segundoNivel = nullptr;

    QPixmap fondoSpringfield(":/imagenes/springfield.jpg");
    ui->label->setPixmap(fondoSpringfield.scaled(1376, 768, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));

    ui->BtnNivel1->setText("NIVEL 1");
    ui->BtnNivel2->setText("NIVEL 2");

    ui->BtnNivel1->setCursor(Qt::PointingHandCursor);
    ui->BtnNivel2->setCursor(Qt::PointingHandCursor);

    ui->BtnNivel1->setStyleSheet(
        "QPushButton {"
        "  background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffd426, stop:1 #f39c12);"
        "  color: #1a1a1a;"
        "  font-family: 'Arial';"
        "  font-size: 18px;"
        "  font-weight: bold;"
        "  padding: 12px 20px;"
        "  border: 3px solid #1a1a1a;"
        "  border-bottom: 6px solid #b9770e;"
        "  border-radius: 12px;"
        "}"
        "QPushButton:hover {"
        "  background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #ffe055, stop:1 #f5b041);"
        "}"
        "QPushButton:pressed {"
        "  background-color: #d68910;"
        "  border-bottom: 3px solid #1a1a1a;"
        "}"
        );

    ui->BtnNivel2->setStyleSheet(
        "QPushButton {"
        "  background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #5dade2, stop:1 #2471a3);"
        "  color: #ffffff;"
        "  font-family: 'Arial';"
        "  font-size: 18px;"
        "  font-weight: bold;"
        "  padding: 12px 20px;"
        "  border: 3px solid #154360;"
        "  border-bottom: 6px solid #154360;"
        "  border-radius: 12px;"
        "}"
        "QPushButton:hover {"
        "  background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #85c1e9, stop:1 #2e86c1);"
        "}"
        "QPushButton:pressed {"
        "  background-color: #1f618d;"
        "  border-bottom: 3px solid #154360;"
        "}"
        );

    ui->label->raise();
    ui->BtnNivel1->raise();
    ui->BtnNivel2->raise();
}

void MainWindow::ocultarSelectorNivel() {
    ui->label->hide();
    ui->BtnNivel1->hide();
    ui->BtnNivel2->hide();
}

void MainWindow::on_BtnNivel1_clicked() {
    if (primerNivel != nullptr) return;
    ocultarSelectorNivel();
    primerNivel = new Nivel1(scene);
    primerNivel->iniciarNivel();
}

void MainWindow::on_BtnNivel2_clicked() {
    if (segundoNivel != nullptr) return;
    ocultarSelectorNivel();
    segundoNivel = new Nivel2(scene);
    segundoNivel->iniciarNivel();
}

MainWindow::~MainWindow()
{
    delete primerNivel;
    primerNivel = nullptr;
    delete segundoNivel;
    segundoNivel = nullptr;
    delete ui;
}