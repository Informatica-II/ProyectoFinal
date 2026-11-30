#include "Nivel2.h"
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QGraphicsItem>
#include <QTransform>
#include <QFile>
#include <QDir>
#include <QUrl>
#include <cmath>

Nivel2::Nivel2(QGraphicsScene *scene, QObject *parent)
    : QObject(parent),
    escena(scene),
    marge(nullptr),
    barraFondo(nullptr),
    barraProgreso(nullptr),
    textoProgreso(nullptr),
    textoVictoria(nullptr),
    timer(nullptr),
    donacionesActuales(0),
    donacionesMeta(5),
    anchoBarraTotal(260),
    nivelCompletado(false),
    esperandoLlegarAMeta(false),
    zonaMeta(nullptr),
    etiquetaMeta(nullptr),
    areaMeta(8.0f, 68.0f, 56.0f, 56.0f),
    plantillaMapa(nullptr),
    barraVidaFondo(nullptr),
    barraVidaRelleno(nullptr),
    textoVidaMarge(nullptr),
    enemigoEnCombate(nullptr),
    cooldownRoca(0),
    nivelAtaqueAgente(1),
    turnoDeMarge(true),
    contadorCooldownTurno(0),
    anchoFrameAtaque(100),
    altoFrameAtaque(100),
    frameAtaqueActual(0),
    totalFramesAtaqueActual(0),
    ticksAnimAtaque(0),
    dirAtaqueActual(0),
    ataqueDeMarge(true),
    animacionActiva(false),
    musicaFondo(nullptr),
    salidaAudio(nullptr),
    tempMusica(nullptr)
{
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &Nivel2::actualizarNivel);
}

bool Nivel2::estaNivelCompletado() const {
    return nivelCompletado;
}

void Nivel2::crearPlantillaMapa() {
    if (plantillaMapa != nullptr) {
        destruirPlantillaMapa();
    }

    const int base[FILAS][COLUMNAS] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,0,1,1,0,1,0,1,1,1,0,1,1,1,1,1,0,1},
        {1,0,0,1,0,1,1,0,0,1,1,0,0,1,0,0,0,0,1,0,1},
        {1,0,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,1},
        {1,0,0,1,0,1,1,1,1,1,1,1,0,0,0,0,0,0,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,0,0,0,0,1,1,1,0,1,1,1,0,0,0,0,1,1,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,1,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,1,0,1},
        {1,0,0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0,0,1}
    };

    plantillaMapa = new int*[FILAS];
    for (int f = 0; f < FILAS; ++f) {
        plantillaMapa[f] = new int[COLUMNAS];
        for (int c = 0; c < COLUMNAS; ++c) {
            plantillaMapa[f][c] = base[f][c];
        }
    }
}

void Nivel2::destruirPlantillaMapa() {
    if (plantillaMapa == nullptr) return;

    for (int f = 0; f < FILAS; ++f) {
        delete[] plantillaMapa[f];
    }
    delete[] plantillaMapa;
    plantillaMapa = nullptr;
}

void Nivel2::crearMapa() {
    if (!plantillaMapa) return;

    QPixmap texMuro(":/imagenes/Muro.png");
    QPixmap muroEscalado;
    if (!texMuro.isNull()) {
        muroEscalado = texMuro.scaled(TAM_CELDA, TAM_CELDA, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    }

    for (int f = 0; f < FILAS; ++f) {
        for (int c = 0; c < COLUMNAS; ++c) {
            if (plantillaMapa[f][c] == 1) {
                float x = static_cast<float>(c * TAM_CELDA);
                float y = static_cast<float>(f * TAM_CELDA);

                QGraphicsPixmapItem *bloqueImg = new QGraphicsPixmapItem(muroEscalado);
                bloqueImg->setPos(x, y);
                bloqueImg->setZValue(5);
                escena->addItem(bloqueImg);
                muros.append(bloqueImg);
            }
        }
    }
}

void Nivel2::crearEnemigos() {
    EnemigoNivel2 *e1 = new EnemigoNivel2(0, 780.0f, 12.0f,   554.0f, 1200.0f, 3.0f, this);
    EnemigoNivel2 *e2 = new EnemigoNivel2(0, 230.0f, 206.0f,  166.0f, 370.0f,  2.5f, this);
    EnemigoNivel2 *e3 = new EnemigoNivel2(0, 640.0f, 460.0f,  492.0f, 756.0f,  3.0f, this);
    EnemigoNivel2 *e4 = new EnemigoNivel2(1, 50.0f,  520.0f,  460.0f, 720.0f,  2.8f, this);
    EnemigoNivel2 *e5 = new EnemigoNivel2(1, 1206.0f, 540.0f, 460.0f, 720.0f,  2.8f, this);
    EnemigoNivel2 *e6 = new EnemigoNivel2(990.0f, 260.0f, 70.0f, 0.035f, this);

    escena->addItem(e1);
    escena->addItem(e2);
    escena->addItem(e3);
    escena->addItem(e4);
    escena->addItem(e5);
    escena->addItem(e6);

    enemigos.append(e1);
    enemigos.append(e2);
    enemigos.append(e3);
    enemigos.append(e4);
    enemigos.append(e5);
    enemigos.append(e6);
}

void Nivel2::crearBonos() {
    Bono *bono1 = new Bono(424, 0, nullptr);
    Bono *bono2 = new Bono(484, 0, nullptr);
    Bono *bono3 = new Bono(424, 0, nullptr);

    bono1->detener();
    bono2->detener();
    bono3->detener();

    bono1->setX(330.0);
    bono2->setX(645.0);
    bono3->setX(965.0);

    bono1->setZValue(8);
    bono2->setZValue(8);
    bono3->setZValue(8);

    escena->addItem(bono1);
    escena->addItem(bono2);
    escena->addItem(bono3);

    bonos.append(bono1);
    bonos.append(bono2);
    bonos.append(bono3);
}

void Nivel2::verificarColisionBonos() {
    if (!marge || nivelCompletado) return;

    for (int i = 0; i < bonos.size(); ++i) {
        Bono *b = bonos[i];
        if (b != nullptr && marge->collidesWithItem(b)) {
            b->detener();
            escena->removeItem(b);
            delete b;
            bonos[i] = nullptr;

            marge->curar(20);
            actualizarBarraVidaMarge();
            marge->activarBoostVelocidad(5000);
        }
    }
}

void Nivel2::actualizarEnemigos() {
    if (nivelCompletado) return;

    for (int i = 0; i < enemigos.size(); ++i) {
        EnemigoNivel2 *enemigo = enemigos[i];
        if (enemigo != nullptr) {
            if (enemigo == enemigoEnCombate) {
                if (!(animacionActiva && !ataqueDeMarge)) {
                    enemigo->actualizarAnimacion();
                }
                continue;
            }
            enemigo->actualizarMovimiento();
            enemigo->actualizarAnimacion();
        }
    }
}

bool Nivel2::colisionaConEnemigo(EnemigoNivel2 *enemigo) const {
    if (!marge || !enemigo) return false;

    QRectF cuerpoMarge(
        marge->x() + 26.0f,
        marge->y() + 24.0f,
        48.0f,
        64.0f
        );

    QRectF cuerpoEnemigo;
    if (enemigo->getTieneVida()) {
        cuerpoEnemigo = QRectF(
            enemigo->x() + 26.0f,
            enemigo->y() + 22.0f,
            48.0f,
            66.0f
            );
    } else {
        cuerpoEnemigo = QRectF(
            enemigo->x() + 8.0f,
            enemigo->y() + 8.0f,
            48.0f,
            48.0f
            );
    }

    return cuerpoMarge.intersects(cuerpoEnemigo);
}

void Nivel2::verificarColisionEnemigos() {
    if (!marge || !marge->estaVivo() || nivelCompletado) return;

    if (cooldownRoca > 0) {
        cooldownRoca--;
    }

    if (enemigoEnCombate != nullptr) {
        marge->setEnCombate(true);
        return;
    }

    for (int i = 0; i < enemigos.size(); ++i) {
        EnemigoNivel2 *e = enemigos[i];
        if (e == nullptr || !e->estaVivo()) continue;

        if (colisionaConEnemigo(e)) {
            if (!e->getTieneVida()) {
                if (cooldownRoca == 0) {
                    marge->recibirDano(15);
                    actualizarBarraVidaMarge();
                    cooldownRoca = 45;
                }
                return;
            }

            enemigoEnCombate = e;
            marge->setEnCombate(true);
            nivelAtaqueAgente = 1;
            turnoDeMarge = true;
            contadorCooldownTurno = 0;
            break;
        }
    }
}

int Nivel2::decidirNivelAtaqueAgente() const {
    if (!marge || !enemigoEnCombate) return 1;

    if (marge->getVidaActual() <= 35 && enemigoEnCombate->getVidaActual() >= 30) {
        return 3;
    }

    return nivelAtaqueAgente;
}

int Nivel2::obtenerDanoAtaqueAgente(int nivel) const {
    if (nivel == 1) return 15;
    if (nivel == 2) return 25;
    return 35;
}

void Nivel2::cargarSpritesAtaque() {
    margeAtaqueDer.load(":/imagenes/MargeAtDe.png");
    margeAtaqueAbajo.load(":/imagenes/MargeAtFr.png");
    margeAtaqueArriba.load(":/imagenes/MargeAtBa.png");

    if (!margeAtaqueIzq.load(":/imagenes/MargeAtIz.png") && !margeAtaqueDer.isNull()) {
        margeAtaqueIzq = margeAtaqueDer.transformed(QTransform().scale(-1, 1));
    }

    enemigoAtaqueDer.load(":/imagenes/MoeAtDe.png");
    enemigoAtaqueAbajo.load(":/imagenes/MoeAtFr.png");
    enemigoAtaqueArriba.load(":/imagenes/MoeAtBa.png");

    if (!enemigoAtaqueIzq.load(":/imagenes/MoeAtIz.png") && !enemigoAtaqueDer.isNull()) {
        enemigoAtaqueIzq = enemigoAtaqueDer.transformed(QTransform().scale(-1, 1));
    }
}

int Nivel2::calcularDireccionAtaque(float origenX, float origenY, float destinoX, float destinoY) const {
    float dx = destinoX - origenX;
    float dy = destinoY - origenY;

    if (fabs(dx) >= fabs(dy)) {
        return (dx >= 0.0f) ? 0 : 1;
    }
    return (dy >= 0.0f) ? 2 : 3;
}

int Nivel2::obtenerTotalFramesAtaque(bool esMarge, int dir) const {
    if (!esMarge) {
        return 14;
    }
    if (dir == 0 || dir == 1) {
        return 9;
    }
    return 10;
}

QPixmap Nivel2::obtenerFrameAtaque(bool esMarge, int nivelAtaque, int dir, int frame) const {
    Q_UNUSED(nivelAtaque);
    QPixmap hoja;

    if (esMarge) {
        if (dir == 0) hoja = margeAtaqueDer;
        else if (dir == 1) {
            if (!margeAtaqueIzq.isNull()) hoja = margeAtaqueIzq;
            else if (!margeAtaqueDer.isNull()) hoja = margeAtaqueDer.transformed(QTransform().scale(-1, 1));
        }
        else if (dir == 2) hoja = margeAtaqueAbajo;
        else hoja = margeAtaqueArriba;
    } else {
        if (dir == 0) hoja = enemigoAtaqueDer;
        else if (dir == 1) {
            if (!enemigoAtaqueIzq.isNull()) hoja = enemigoAtaqueIzq;
            else if (!enemigoAtaqueDer.isNull()) hoja = enemigoAtaqueDer.transformed(QTransform().scale(-1, 1));
        }
        else if (dir == 2) hoja = enemigoAtaqueAbajo;
        else hoja = enemigoAtaqueArriba;
    }

    if (hoja.isNull() || anchoFrameAtaque <= 0) return QPixmap();

    int maxFramesHoja = hoja.width() / anchoFrameAtaque;
    if (maxFramesHoja <= 0) maxFramesHoja = 1;

    int frameSeguro = frame;
    if (frameSeguro < 0) frameSeguro = 0;
    if (frameSeguro >= maxFramesHoja) frameSeguro = maxFramesHoja - 1;

    int xRecorte = frameSeguro * anchoFrameAtaque;
    return hoja.copy(xRecorte, 0, anchoFrameAtaque, altoFrameAtaque);
}

void Nivel2::restaurarSpriteTrasAtaque() {
    if (ataqueDeMarge && marge != nullptr) {
        marge->setEnAtaque(false);

        QPixmap normal;
        if (dirAtaqueActual == 0) normal.load(":/imagenes/MargeRunDer.png");
        else if (dirAtaqueActual == 1) normal.load(":/imagenes/MargeRunIzq.png");
        else if (dirAtaqueActual == 2) normal.load(":/imagenes/MargeRunFront.png");
        else normal.load(":/imagenes/MargeRunBack.png");

        if (!normal.isNull()) {
            marge->setPixmap(normal.copy(0, 0, 100, 100));
        }
    } else if (!ataqueDeMarge && enemigoEnCombate != nullptr && enemigoEnCombate->getTieneVida()) {
        QPixmap normal;
        if (dirAtaqueActual == 0) normal.load(":/imagenes/MoeDer.png");
        else if (dirAtaqueActual == 1) normal.load(":/imagenes/MoeIzq.png");
        else if (dirAtaqueActual == 2) normal.load(":/imagenes/MoeFront.png");
        else normal.load(":/imagenes/MoeBack.png");

        if (!normal.isNull()) {
            enemigoEnCombate->setPixmap(normal.copy(0, 0, 100, 100));
        }
    }
}

void Nivel2::iniciarAnimacionAtaque(bool esMarge, int nivelAtaque, float origenX, float origenY, float destinoX, float destinoY) {
    if (marge != nullptr && marge->getEnAtaque() && !esMarge) {
        marge->setEnAtaque(false);
    }

    ataqueDeMarge = esMarge;
    dirAtaqueActual = calcularDireccionAtaque(origenX, origenY, destinoX, destinoY);
    totalFramesAtaqueActual = obtenerTotalFramesAtaque(esMarge, dirAtaqueActual);
    frameAtaqueActual = 0;
    ticksAnimAtaque = 0;
    animacionActiva = true;

    if (esMarge && marge != nullptr) {
        marge->setEnAtaque(true);
    }

    QPixmap primerFrame = obtenerFrameAtaque(esMarge, nivelAtaque, dirAtaqueActual, frameAtaqueActual);
    if (primerFrame.isNull()) {
        if (esMarge && marge != nullptr) marge->setEnAtaque(false);
        animacionActiva = false;
        return;
    }

    if (esMarge && marge != nullptr) {
        marge->setPixmap(primerFrame);
    } else if (!esMarge && enemigoEnCombate != nullptr && enemigoEnCombate->getTieneVida()) {
        enemigoEnCombate->setPixmap(primerFrame);
    }
}

void Nivel2::actualizarAnimacionAtaque() {
    if (!animacionActiva || nivelCompletado) return;

    if (ataqueDeMarge && marge == nullptr) {
        animacionActiva = false;
        return;
    }
    if (!ataqueDeMarge && enemigoEnCombate == nullptr) {
        animacionActiva = false;
        return;
    }

    int ticksPorFrame = ataqueDeMarge ? 8 : 5;

    ticksAnimAtaque++;
    if (ticksAnimAtaque < ticksPorFrame) return;
    ticksAnimAtaque = 0;

    if (frameAtaqueActual >= totalFramesAtaqueActual - 1) {
        restaurarSpriteTrasAtaque();
        animacionActiva = false;
        frameAtaqueActual = 0;
        totalFramesAtaqueActual = 0;
        return;
    }

    frameAtaqueActual++;

    int nivelActual = ataqueDeMarge ? nivelAtaqueAgente : 1;
    QPixmap siguiente = obtenerFrameAtaque(ataqueDeMarge, nivelActual, dirAtaqueActual, frameAtaqueActual);
    if (!siguiente.isNull()) {
        if (ataqueDeMarge && marge != nullptr) {
            marge->setPixmap(siguiente);
        } else if (!ataqueDeMarge && enemigoEnCombate != nullptr && enemigoEnCombate->getTieneVida()) {
            enemigoEnCombate->setPixmap(siguiente);
        }
    }
}

void Nivel2::finalizarCombate() {
    if (enemigoEnCombate != nullptr && !enemigoEnCombate->estaVivo()) {
        escena->removeItem(enemigoEnCombate);
        for (int i = 0; i < enemigos.size(); ++i) {
            if (enemigos[i] == enemigoEnCombate) {
                enemigos[i] = nullptr;
                break;
            }
        }
        delete enemigoEnCombate;
    }

    enemigoEnCombate = nullptr;
    if (marge) {
        marge->setEnAtaque(false);
        marge->setEnCombate(false);
    }
    nivelAtaqueAgente = 1;
    turnoDeMarge = true;
    contadorCooldownTurno = 0;
    animacionActiva = false;
}

void Nivel2::actualizarCombateAgente() {
    if (nivelCompletado) return;

    if (!marge || !marge->estaVivo()) {
        finalizarCombate();
        return;
    }

    if (enemigoEnCombate == nullptr) {
        return;
    }

    if (!enemigoEnCombate->estaVivo()) {
        finalizarCombate();
        return;
    }

    if (contadorCooldownTurno > 0) {
        contadorCooldownTurno--;
        return;
    }

    float mx = static_cast<float>(marge->x() + 50.0);
    float my = static_cast<float>(marge->y() + 50.0);
    float ex = static_cast<float>(enemigoEnCombate->x() + 50.0);
    float ey = static_cast<float>(enemigoEnCombate->y() + 50.0);

    if (turnoDeMarge) {
        int nivelUsado = decidirNivelAtaqueAgente();
        int dano = obtenerDanoAtaqueAgente(nivelUsado);
        iniciarAnimacionAtaque(true, nivelUsado, mx, my, ex, ey);
        enemigoEnCombate->recibirDano(dano);

        if (!enemigoEnCombate->estaVivo()) {
            finalizarCombate();
            return;
        }

        if (nivelAtaqueAgente < 3) {
            nivelAtaqueAgente++;
        }

        turnoDeMarge = false;
        contadorCooldownTurno = 45;
    } else {
        iniciarAnimacionAtaque(false, 1, ex, ey, mx, my);
        marge->recibirDano(12);
        actualizarBarraVidaMarge();

        if (!marge->estaVivo()) {
            finalizarCombate();
            return;
        }

        turnoDeMarge = true;
        contadorCooldownTurno = 75;
    }
}

void Nivel2::actualizarNivel() {
    if (nivelCompletado) return;

    actualizarEnemigos();
    actualizarCombateAgente();
    actualizarAnimacionAtaque();
    verificarColisionEnemigos();
    verificarColisionBonos();
    verificarColisionDonaciones();
    verificarLlegadaMeta();
}

void Nivel2::crearBarraProgreso() {
    donacionesActuales = 0;
    donacionesMeta = 5;
    anchoBarraTotal = 260;
    nivelCompletado = false;

    barraFondo = new QGraphicsRectItem(0, 0, anchoBarraTotal, 24);
    barraFondo->setPos(20, 20);
    barraFondo->setBrush(QBrush(QColor(35, 42, 52)));
    barraFondo->setPen(QPen(QColor(255, 255, 255), 2));
    barraFondo->setZValue(20);
    escena->addItem(barraFondo);

    barraProgreso = new QGraphicsRectItem(0, 0, 0, 24);
    barraProgreso->setPos(20, 20);
    barraProgreso->setBrush(QBrush(QColor(46, 204, 113)));
    barraProgreso->setPen(Qt::NoPen);
    barraProgreso->setZValue(21);
    escena->addItem(barraProgreso);

    textoProgreso = new QGraphicsSimpleTextItem("Meta");
    textoProgreso->setBrush(QBrush(Qt::white));
    textoProgreso->setPos(28, 24);
    textoProgreso->setZValue(22);
    escena->addItem(textoProgreso);
}

void Nivel2::actualizarBarraProgreso() {
    if (!barraProgreso || donacionesMeta <= 0) return;

    int actual = donacionesActuales;
    if (actual < 0) actual = 0;
    if (actual > donacionesMeta) actual = donacionesMeta;

    int nuevoAncho = (actual * anchoBarraTotal) / donacionesMeta;
    barraProgreso->setRect(0, 0, nuevoAncho, 24);
}

void Nivel2::crearBarraVidaMarge() {
    if (!escena || !marge) return;

    int xVida = 295;
    int yVida = 20;
    int anchoVidaTotal = 240;
    int altoVida = 24;

    barraVidaFondo = new QGraphicsRectItem(0, 0, anchoVidaTotal, altoVida);
    barraVidaFondo->setPos(xVida, yVida);
    barraVidaFondo->setBrush(QBrush(QColor(35, 42, 52)));
    barraVidaFondo->setPen(QPen(QColor(255, 255, 255), 2));
    barraVidaFondo->setZValue(20);
    escena->addItem(barraVidaFondo);

    barraVidaRelleno = new QGraphicsRectItem(0, 0, anchoVidaTotal, altoVida);
    barraVidaRelleno->setPos(xVida, yVida);
    barraVidaRelleno->setBrush(QBrush(QColor(46, 204, 113)));
    barraVidaRelleno->setPen(Qt::NoPen);
    barraVidaRelleno->setZValue(21);
    escena->addItem(barraVidaRelleno);

    textoVidaMarge = new QGraphicsSimpleTextItem("Vida");
    textoVidaMarge->setBrush(QBrush(Qt::white));
    textoVidaMarge->setPos(xVida + 8, yVida + 4);
    textoVidaMarge->setZValue(22);
    escena->addItem(textoVidaMarge);

    actualizarBarraVidaMarge();
}

void Nivel2::actualizarBarraVidaMarge() {
    if (!marge || !barraVidaRelleno) return;

    int actual = marge->getVidaActual();
    int maxima = marge->getVidaMaxima();
    if (maxima <= 0) maxima = 1;
    if (actual < 0) actual = 0;
    if (actual > maxima) actual = maxima;

    int anchoVidaTotal = 240;
    int altoVida = 24;
    int nuevoAncho = (actual * anchoVidaTotal) / maxima;
    barraVidaRelleno->setRect(0, 0, nuevoAncho, altoVida);
}

void Nivel2::crearDonaciones() {
    float coordsX[5] = { 140.0f, 585.0f, 1000.0f, 140.0f, 1160.0f };
    float coordsY[5] = { 200.0f, 140.0f,  264.0f, 774.0f, 774.0f };

    QPixmap spriteBase(":/imagenes/Money.png");
    QPixmap spriteEscala;
    if (!spriteBase.isNull()) {
        spriteEscala = spriteBase.scaled(45, 45, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }

    for (int i = 0; i < donacionesMeta; ++i) {
        QGraphicsPixmapItem *itemDonacion = new QGraphicsPixmapItem(spriteEscala);
        itemDonacion->setPos(coordsX[i], coordsY[i]);
        itemDonacion->setZValue(8);
        escena->addItem(itemDonacion);
        donaciones.append(itemDonacion);
    }
}

void Nivel2::verificarColisionDonaciones() {
    if (!marge || nivelCompletado || esperandoLlegarAMeta) return;

    for (int i = 0; i < donaciones.size(); ++i) {
        QGraphicsPixmapItem *d = donaciones[i];
        if (d != nullptr && marge->collidesWithItem(d)) {
            escena->removeItem(d);
            delete d;
            donaciones[i] = nullptr;

            donacionesActuales++;
            actualizarBarraProgreso();

            if (donacionesActuales >= donacionesMeta) {
                esperandoLlegarAMeta = true;
                crearZonaMeta();
                return;
            }
        }
    }
}

void Nivel2::crearZonaMeta() {
    if (!escena || zonaMeta != nullptr) return;

    zonaMeta = new QGraphicsRectItem(0, 0, areaMeta.width(), areaMeta.height());
    zonaMeta->setPos(areaMeta.x(), areaMeta.y());
    zonaMeta->setBrush(QBrush(QColor(46, 204, 113, 120)));
    zonaMeta->setPen(QPen(QColor(255, 215, 0), 3));
    zonaMeta->setZValue(12);
    escena->addItem(zonaMeta);

    etiquetaMeta = new QGraphicsSimpleTextItem("META");
    etiquetaMeta->setBrush(QBrush(Qt::white));
    etiquetaMeta->setPos(areaMeta.x() + 8, areaMeta.y() + 18);
    etiquetaMeta->setZValue(13);
    escena->addItem(etiquetaMeta);
}

void Nivel2::verificarLlegadaMeta() {
    if (!marge || !esperandoLlegarAMeta || nivelCompletado) return;

    QRectF cuerpoMarge(
        marge->x() + 26.0f,
        marge->y() + 24.0f,
        48.0f,
        64.0f
        );

    if (cuerpoMarge.intersects(areaMeta)) {
        ejecutarVictoria();
    }
}

void Nivel2::ejecutarVictoria() {
    if (nivelCompletado) return;
    nivelCompletado = true;
    esperandoLlegarAMeta = false;

    if (timer) {
        timer->stop();
    }

    if (marge) {
        marge->setEnAtaque(false);
        marge->setEnCombate(true);
    }

    enemigoEnCombate = nullptr;
    animacionActiva = false;

    for (int i = 0; i < bonos.size(); ++i) {
        if (bonos[i] != nullptr) {
            bonos[i]->detener();
        }
    }

    if (escena && textoVictoria == nullptr) {
        textoVictoria = new QGraphicsTextItem("¡NIVEL COMPLETADO!");
        textoVictoria->setFont(QFont("Arial", 45, QFont::Bold));
        textoVictoria->setDefaultTextColor(QColor(231, 76, 60));
        textoVictoria->setPos(390, 250);
        textoVictoria->setZValue(101);
        escena->addItem(textoVictoria);
    }

    emit nivelGanado();
    detenerMusicaFondo();
}

bool Nivel2::hayColisionConMuro(float nuevaX, float nuevaY) const {
    if (!plantillaMapa) return false;

    const float izq = nuevaX + 26.0f;
    const float der = nuevaX + 54.0f;
    const float arr = nuevaY + 80.0f;
    const float aba = nuevaY + 90.0f;

    float puntosX[4] = { izq, der, izq, der };
    float puntosY[4] = { arr, arr, aba, aba };

    for (int i = 0; i < 4; ++i) {
        if (puntosX[i] < 0.0f || puntosY[i] < 0.0f) {
            return true;
        }

        int col = static_cast<int>(puntosX[i]) / TAM_CELDA;
        int fila = static_cast<int>(puntosY[i]) / TAM_CELDA;

        if (fila < 0 || fila >= FILAS || col < 0 || col >= COLUMNAS) {
            return true;
        }

        if (plantillaMapa[fila][col] == 1) {
            return true;
        }
    }

    return false;
}

void Nivel2::iniciarMusicaFondo() {
    if (!musicaFondo) {
        musicaFondo = new QMediaPlayer(this);
        salidaAudio = new QAudioOutput(this);
        musicaFondo->setAudioOutput(salidaAudio);
        salidaAudio->setVolume(0.5f);
        musicaFondo->setLoops(QMediaPlayer::Infinite);

        QFile recurso(":/musica/Musica.mp3");
        tempMusica = new QTemporaryFile(this);
        tempMusica->setFileTemplate(QDir::tempPath() + "/simpsons_nivel2_XXXXXX.mp3");

        if (recurso.open(QIODevice::ReadOnly) && tempMusica->open()) {
            tempMusica->write(recurso.readAll());
            tempMusica->flush();
            musicaFondo->setSource(QUrl::fromLocalFile(tempMusica->fileName()));
        }
    }

    musicaFondo->play();
}

void Nivel2::detenerMusicaFondo() {
    if (musicaFondo) {
        musicaFondo->stop();
    }
}

void Nivel2::completarNivel() {
    ejecutarVictoria();
}

void Nivel2::iniciarNivel() {
    if (!escena) return;

    limpiarNivel();
    escena->setSceneRect(0, 0, 1376, 834);
    iniciarMusicaFondo();

    crearPlantillaMapa();
    cargarSpritesAtaque();
    crearMapa();
    crearEnemigos();
    crearBonos();
    crearDonaciones();

    marge = new PersonajeNivel2(this);
    marge->setZValue(10);
    marge->setPos(633.0f, 715.0f);
    escena->addItem(marge);
    marge->setFocus();
    escena->setFocusItem(marge);

    crearBarraProgreso();
    crearBarraVidaMarge();

    if (timer) {
        timer->start(16);
    }
}

void Nivel2::limpiarNivel() {
    detenerMusicaFondo();

    if (timer) {
        timer->stop();
    }

    if (marge != nullptr) {
        marge->setEnAtaque(false);
        marge->setEnCombate(false);
    }

    esperandoLlegarAMeta = false;
    zonaMeta = nullptr;
    etiquetaMeta = nullptr;
    textoVictoria = nullptr;

    enemigoEnCombate = nullptr;
    cooldownRoca = 0;
    nivelAtaqueAgente = 1;
    turnoDeMarge = true;
    contadorCooldownTurno = 0;
    frameAtaqueActual = 0;
    totalFramesAtaqueActual = 0;
    ticksAnimAtaque = 0;
    animacionActiva = false;

    if (escena) {
        for (int i = 0; i < bonos.size(); ++i) {
            if (bonos[i] != nullptr) {
                bonos[i]->detener();
            }
        }
        escena->clear();
        muros.clear();
    }

    destruirPlantillaMapa();

    bonos.clear();
    donaciones.clear();
    enemigos.clear();
    marge = nullptr;
    barraFondo = nullptr;
    barraProgreso = nullptr;
    textoProgreso = nullptr;
    barraVidaFondo = nullptr;
    barraVidaRelleno = nullptr;
    textoVidaMarge = nullptr;
}

Nivel2::~Nivel2() {
    limpiarNivel();
}