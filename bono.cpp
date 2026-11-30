#include "Bono.h"
#include <QGraphicsScene>

Bono::Bono(int carrilY, int velocidad, PersonajeNivel1* jugador)
    : QObject(), QGraphicsPixmapItem() {

    QPixmap sprite(":/imagenes/Dona.png");
    setPixmap(sprite.scaled(50, 50, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    velocidadX = velocidad;
    carrilAsignado = carrilY;
    homero = jugador;

    setPos(1376, carrilY + 35);

    int capaZ = (carrilY == 470) ? 11 : (carrilY == 540) ? 12 : 10;
    setZValue(capaZ);

    timerMovimiento = new QTimer(this);
    connect(timerMovimiento, &QTimer::timeout, this, &Bono::mover);
    timerMovimiento->start(16);
}

void Bono::mover() {
    setPos(x() - velocidadX, y());

    if (homero && collidesWithItem(homero) &&
        carrilAsignado == static_cast<int>(homero->getSueloActual())) {
        homero->activarInvulnerabilidad(6000);
        detener();
        if (scene()) scene()->removeItem(this);
        deleteLater();
        return;
    }

    if (x() < -100) {
        detener();
        if (scene()) scene()->removeItem(this);
        deleteLater();
    }
}

void Bono::detener() {
    if (timerMovimiento && timerMovimiento->isActive()) {
        timerMovimiento->stop();
    }
}

Bono::~Bono() {
    detener();
}
