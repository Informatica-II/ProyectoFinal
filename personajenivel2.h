#ifndef PERSONAJENIVEL2_H
#define PERSONAJENIVEL2_H

#include "PersonajeBase.h"
#include <QPixmap>
#include <QKeyEvent>
#include <QTimer>

class Nivel2;

class PersonajeNivel2 : public PersonajeBase {
    Q_OBJECT

private:
    float velocidadBase;
    float velocidadActual;
    int direccionActual;
    bool enMovimiento;
    bool enCombate;
    bool enAtaque;

    bool teclaW;
    bool teclaA;
    bool teclaS;
    bool teclaD;

    QTimer *timerBoost;

    QPixmap spriteArriba;
    QPixmap spriteAbajo;
    QPixmap spriteIzquierda;
    QPixmap spriteDerecha;
    QPixmap spriteQuieto;

    int totalFrames;
    int anchoFrame;
    int altoFrame;
    int frameActual;
    int contadorAnimacion;
    int framesQuieto;
    int frameQuietoActual;

    Nivel2 *nivelActual;
    int vidaActual;
    int vidaMaxima;

private slots:
    void desactivarBoostVelocidad();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

public:
    PersonajeNivel2(Nivel2 *nivel = nullptr);

    void activarBoostVelocidad(int duracionMs = 5000);
    void setEnCombate(bool combate);
    bool getEnCombate() const;
    void setEnAtaque(bool atacando);
    bool getEnAtaque() const;
    void actualizarMovimiento() override;
    void actualizarAnimacion() override;

    int getVidaActual() const;
    int getVidaMaxima() const;
    bool estaVivo() const;
    void recibirDano(int cantidad);
    void curar(int cantidad);
};

#endif // PERSONAJENIVEL2_H