#include "PersonajeNivel2.h"
#include "Nivel2.h"

PersonajeNivel2::PersonajeNivel2(Nivel2 *nivel) : PersonajeBase(), nivelActual(nivel) {
    velocidadBase = 4.5f;
    velocidadActual = velocidadBase;
    direccionActual = 0;
    enMovimiento = false;
    enCombate = false;
    enAtaque = false;

    teclaW = false;
    teclaA = false;
    teclaS = false;
    teclaD = false;

    totalFrames = 16;
    anchoFrame = 100;
    altoFrame = 100;
    frameActual = 0;
    contadorAnimacion = 0;
    framesQuieto = 17;
    frameQuietoActual = 0;

    vidaMaxima = 100;
    vidaActual = vidaMaxima;

    spriteArriba.load(":/imagenes/MargeRunBack.png");
    spriteAbajo.load(":/imagenes/MargeRunFront.png");
    spriteIzquierda.load(":/imagenes/MargeRunIzq.png");
    spriteDerecha.load(":/imagenes/MargeRunDer.png");
    spriteQuieto.load(":/imagenes/MargeQuieta.png");

    if (!spriteQuieto.isNull()) {
        setPixmap(spriteQuieto.copy(0, 0, anchoFrame, altoFrame));
    }

    setPos(200.0f, 384.0f);
    setZValue(10);

    timerBoost = new QTimer(this);
    timerBoost->setSingleShot(true);
    connect(timerBoost, &QTimer::timeout, this, &PersonajeNivel2::desactivarBoostVelocidad);
}

void PersonajeNivel2::setEnCombate(bool combate) {
    enCombate = combate;
    if (enCombate) {
        enMovimiento = false;
        teclaW = false;
        teclaA = false;
        teclaS = false;
        teclaD = false;
    }
}

bool PersonajeNivel2::getEnCombate() const {
    return enCombate;
}

void PersonajeNivel2::setEnAtaque(bool atacando) {
    enAtaque = atacando;
    if (enAtaque) {
        enMovimiento = false;
    }
}

bool PersonajeNivel2::getEnAtaque() const {
    return enAtaque;
}

void PersonajeNivel2::keyPressEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) return;

    if (nivelActual && nivelActual->estaNivelCompletado()) {
        enMovimiento = false;
        event->ignore();
        return;
    }

    if (enCombate || enAtaque || !timerJuego || !timerJuego->isActive()) {
        event->ignore();
        return;
    }

    switch (event->key()) {
    case Qt::Key_W:
        teclaW = true;
        event->accept();
        return;
    case Qt::Key_S:
        teclaS = true;
        event->accept();
        return;
    case Qt::Key_A:
        teclaA = true;
        event->accept();
        return;
    case Qt::Key_D:
        teclaD = true;
        event->accept();
        return;
    default:
        break;
    }

    PersonajeBase::keyPressEvent(event);
}

void PersonajeNivel2::keyReleaseEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) return;

    switch (event->key()) {
    case Qt::Key_W:
        teclaW = false;
        event->accept();
        return;
    case Qt::Key_S:
        teclaS = false;
        event->accept();
        return;
    case Qt::Key_A:
        teclaA = false;
        event->accept();
        return;
    case Qt::Key_D:
        teclaD = false;
        event->accept();
        return;
    default:
        break;
    }

    QGraphicsPixmapItem::keyReleaseEvent(event);
}

void PersonajeNivel2::activarBoostVelocidad(int duracionMs) {
    velocidadActual = 7.5f;
    timerBoost->start(duracionMs);
}

void PersonajeNivel2::desactivarBoostVelocidad() {
    velocidadActual = velocidadBase;
}

int PersonajeNivel2::getVidaActual() const {
    return vidaActual;
}

int PersonajeNivel2::getVidaMaxima() const {
    return vidaMaxima;
}

bool PersonajeNivel2::estaVivo() const {
    return vidaActual > 0;
}

void PersonajeNivel2::recibirDano(int cantidad) {
    if (cantidad <= 0 || vidaActual <= 0) return;
    vidaActual -= cantidad;
    if (vidaActual < 0) {
        vidaActual = 0;
    }
}

void PersonajeNivel2::curar(int cantidad) {
    if (cantidad <= 0 || vidaActual <= 0) return;
    vidaActual += cantidad;
    if (vidaActual > vidaMaxima) {
        vidaActual = vidaMaxima;
    }
}

void PersonajeNivel2::actualizarMovimiento() {
    if (nivelActual && nivelActual->estaNivelCompletado()) {
        enMovimiento = false;
        return;
    }

    if (enCombate || enAtaque) {
        enMovimiento = false;
        return;
    }

    float dx = 0.0f;
    float dy = 0.0f;
    int nuevaDir = direccionActual;

    if (teclaW && !teclaS) {
        dy = -velocidadActual;
        nuevaDir = 1;
    } else if (teclaS && !teclaW) {
        dy = velocidadActual;
        nuevaDir = 0;
    } else if (teclaA && !teclaD) {
        dx = -velocidadActual;
        nuevaDir = 2;
    } else if (teclaD && !teclaA) {
        dx = velocidadActual;
        nuevaDir = 3;
    }

    bool seMueveAhora = (dx != 0.0f || dy != 0.0f);

    if (seMueveAhora) {
        if (!enMovimiento || nuevaDir != direccionActual) {
            direccionActual = nuevaDir;
            contadorAnimacion = 0;
            frameActual = (direccionActual == 2) ? (totalFrames - 1) : 0;
        }

        float posX = x();
        float posY = y();

        if (dx != 0.0f) {
            float pruebaX = posX + dx;
            if (pruebaX < 0.0f) pruebaX = 0.0f;
            if (pruebaX > 1376.0f - anchoFrame) pruebaX = 1376.0f - anchoFrame;

            if (!nivelActual || !nivelActual->hayColisionConMuro(pruebaX, posY)) {
                posX = pruebaX;
            }
        }

        if (dy != 0.0f) {
            float pruebaY = posY + dy;
            if (pruebaY < 0.0f) pruebaY = 0.0f;
            if (pruebaY > 832.0f - altoFrame) pruebaY = 832.0f - altoFrame;

            if (!nivelActual || !nivelActual->hayColisionConMuro(posX, pruebaY)) {
                posY = pruebaY;
            }
        }

        setPos(posX, posY);
    } else if (enMovimiento) {
        contadorAnimacion = 0;
        frameQuietoActual = 0;
    }

    enMovimiento = seMueveAhora;
}

void PersonajeNivel2::actualizarAnimacion() {
    if (enAtaque) {
        return;
    }

    if (!enMovimiento) {
        if (spriteQuieto.isNull() || framesQuieto <= 0) return;

        contadorAnimacion++;
        if (contadorAnimacion >= 6) {
            contadorAnimacion = 0;
            frameQuietoActual++;
            if (frameQuietoActual >= framesQuieto) {
                frameQuietoActual = 0;
            }
        }

        setPixmap(spriteQuieto.copy(frameQuietoActual * anchoFrame, 0, anchoFrame, altoFrame));
        return;
    }

    contadorAnimacion++;
    if (contadorAnimacion >= 4) {
        contadorAnimacion = 0;

        if (direccionActual == 2) {
            frameActual--;
            if (frameActual < 0) frameActual = totalFrames - 1;
        } else {
            frameActual++;
            if (frameActual >= totalFrames) frameActual = 0;
        }

        QPixmap* tiraActual = nullptr;
        switch (direccionActual) {
        case 1: tiraActual = &spriteArriba;    break;
        case 0: tiraActual = &spriteAbajo;     break;
        case 2: tiraActual = &spriteIzquierda; break;
        case 3: tiraActual = &spriteDerecha;   break;
        default: break;
        }

        if (tiraActual && !tiraActual->isNull()) {
            setPixmap(tiraActual->copy(frameActual * anchoFrame, 0, anchoFrame, altoFrame));
        }
    }
}