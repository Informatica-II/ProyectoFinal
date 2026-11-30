#ifndef ENEMIGONIVEL2_H
#define ENEMIGONIVEL2_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QPixmap>

class EnemigoNivel2 : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

private:
    int orientacion;
    float velocidad;
    int direccion;

    float minCoord;
    float maxCoord;

    QPixmap spriteArriba;
    QPixmap spriteAbajo;
    QPixmap spriteIzquierda;
    QPixmap spriteDerecha;

    int totalFrames;
    int anchoFrame;
    int altoFrame;
    int frameActual;
    int contadorAnimacion;

    bool movimientoCircular;
    float centroX;
    float centroY;
    float radioCircular;
    float anguloActual;
    float velocidadAngular;

    int vidaActual;
    int vidaMaxima;
    bool tieneVida;

public:
    EnemigoNivel2(int orientacionEnemigo, float xInicial, float yInicial, float limiteMin, float limiteMax, float vel = 3.0f, QObject *parent = nullptr);
    EnemigoNivel2(float cx, float cy, float radio, float velAngular, QObject *parent = nullptr);

    bool getTieneVida() const { return tieneVida; }
    int getVidaActual() const;
    int getVidaMaxima() const;
    bool estaVivo() const;
    void recibirDano(int cantidad);

    int getOrientacion() const { return orientacion; }
    int getDireccion() const { return direccion; }

    void actualizarMovimiento();
    void actualizarAnimacion();
};

#endif // ENEMIGONIVEL2_H