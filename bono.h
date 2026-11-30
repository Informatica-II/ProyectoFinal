#ifndef BONO_H
#define BONO_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QTimer>
#include "PersonajeNivel1.h"

class Bono : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
private:
    int velocidadX;
    int carrilAsignado;
    QTimer* timerMovimiento;
    PersonajeNivel1* homero;

public:
    Bono(int carrilY, int velocidad, PersonajeNivel1* jugador);
    void detener();
    ~Bono();


public slots:
    void mover();
};

#endif // BONO_H