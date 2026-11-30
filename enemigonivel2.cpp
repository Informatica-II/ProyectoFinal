#include "EnemigoNivel2.h"
#include <cmath>

EnemigoNivel2::EnemigoNivel2(int orientacionEnemigo, float xInicial, float yInicial, float limiteMin, float limiteMax, float vel, QObject *parent)
    : QObject(parent),
    QGraphicsPixmapItem(),
    orientacion(orientacionEnemigo),
    velocidad(vel),
    direccion(1),
    minCoord(limiteMin),
    maxCoord(limiteMax),
    totalFrames(16),
    anchoFrame(100),
    altoFrame(100),
    frameActual(0),
    contadorAnimacion(0),
    movimientoCircular(false),
    centroX(0.0f),
    centroY(0.0f),
    radioCircular(0.0f),
    anguloActual(0.0f),
    velocidadAngular(0.0f),
    vidaActual(60),
    vidaMaxima(60),
    tieneVida(true)
{
    spriteArriba.load(":/imagenes/MoeBack.png");
    spriteAbajo.load(":/imagenes/MoeFront.png");
    spriteIzquierda.load(":/imagenes/MoeIzq.png");
    spriteDerecha.load(":/imagenes/MoeDer.png");

    if (orientacion == 0) {
        if (!spriteDerecha.isNull()) {
            setPixmap(spriteDerecha.copy(0, 0, anchoFrame, altoFrame));
        }
    } else {
        if (!spriteAbajo.isNull()) {
            setPixmap(spriteAbajo.copy(0, 0, anchoFrame, altoFrame));
        }
    }

    setPos(xInicial, yInicial);
    setZValue(9);
}

EnemigoNivel2::EnemigoNivel2(float cx, float cy, float radio, float velAngular, QObject *parent)
    : QObject(parent),
    QGraphicsPixmapItem(),
    orientacion(0),
    velocidad(0.0f),
    direccion(1),
    minCoord(0.0f),
    maxCoord(0.0f),
    totalFrames(1),
    anchoFrame(64),
    altoFrame(64),
    frameActual(0),
    contadorAnimacion(0),
    movimientoCircular(true),
    centroX(cx),
    centroY(cy),
    radioCircular(radio),
    anguloActual(0.0f),
    velocidadAngular(velAngular),
    vidaActual(0),
    vidaMaxima(0),
    tieneVida(false)
{
    QPixmap texCircular(":/imagenes/Roca.png");
    if (!texCircular.isNull()) {
        setPixmap(texCircular.scaled(anchoFrame, altoFrame, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }

    float xInicial = centroX + radioCircular * cos(anguloActual);
    float yInicial = centroY + radioCircular * sin(anguloActual);
    setPos(xInicial, yInicial);
    setZValue(9);
}

int EnemigoNivel2::getVidaActual() const {
    return tieneVida ? vidaActual : 0;
}

int EnemigoNivel2::getVidaMaxima() const {
    return tieneVida ? vidaMaxima : 0;
}

bool EnemigoNivel2::estaVivo() const {
    if (!tieneVida) return true;
    return vidaActual > 0;
}

void EnemigoNivel2::recibirDano(int cantidad) {
    if (!tieneVida || cantidad <= 0 || vidaActual <= 0) return;
    vidaActual -= cantidad;
    if (vidaActual < 0) {
        vidaActual = 0;
    }
}

void EnemigoNivel2::actualizarMovimiento() {
    if (movimientoCircular) {
        const float dosPi = static_cast<float>(2.0 * M_PI);
        anguloActual += velocidadAngular;
        if (anguloActual > dosPi) {
            anguloActual -= dosPi;
        } else if (anguloActual < -dosPi) {
            anguloActual += dosPi;
        }

        float nuevaX = centroX + radioCircular * cos(anguloActual);
        float nuevaY = centroY + radioCircular * sin(anguloActual);
        setPos(nuevaX, nuevaY);
        return;
    }

    int dirAnterior = direccion;

    if (orientacion == 0) {
        float nuevaX = x() + (direccion * velocidad);

        if (nuevaX <= minCoord) {
            nuevaX = minCoord;
            direccion = 1;
        } else if (nuevaX >= maxCoord) {
            nuevaX = maxCoord;
            direccion = -1;
        }

        if (direccion != dirAnterior) {
            contadorAnimacion = 0;
            frameActual = (direccion == -1) ? (totalFrames - 1) : 0;
        }

        setPos(nuevaX, y());
    } else {
        float nuevaY = y() + (direccion * velocidad);

        if (nuevaY <= minCoord) {
            nuevaY = minCoord;
            direccion = 1;
        } else if (nuevaY >= maxCoord) {
            nuevaY = maxCoord;
            direccion = -1;
        }

        if (direccion != dirAnterior) {
            contadorAnimacion = 0;
            frameActual = 0;
        }

        setPos(x(), nuevaY);
    }
}

void EnemigoNivel2::actualizarAnimacion() {
    if (movimientoCircular) {
        return;
    }

    contadorAnimacion++;
    if (contadorAnimacion < 4) return;
    contadorAnimacion = 0;

    if (orientacion == 0 && direccion == -1) {
        frameActual--;
        if (frameActual < 0) {
            frameActual = totalFrames - 1;
        }
    } else {
        frameActual++;
        if (frameActual >= totalFrames) {
            frameActual = 0;
        }
    }

    QPixmap *tiraActual = nullptr;
    if (orientacion == 0) {
        tiraActual = (direccion > 0) ? &spriteDerecha : &spriteIzquierda;
    } else {
        tiraActual = (direccion > 0) ? &spriteAbajo : &spriteArriba;
    }

    if (tiraActual && !tiraActual->isNull()) {
        setPixmap(tiraActual->copy(frameActual * anchoFrame, 0, anchoFrame, altoFrame));
    }
}