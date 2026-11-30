#ifndef NIVEL2_H
#define NIVEL2_H

#include <QObject>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsTextItem>
#include <QTimer>
#include <QVector>
#include <QPixmap>
#include <QRectF>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTemporaryFile>
#include "PersonajeNivel2.h"
#include "EnemigoNivel2.h"
#include "Bono.h"

class Nivel2 : public QObject {
    Q_OBJECT

private:
    QGraphicsScene *escena;
    PersonajeNivel2 *marge;

    QVector<EnemigoNivel2*> enemigos;
    QVector<Bono*> bonos;
    QVector<QGraphicsPixmapItem*> donaciones;

    QGraphicsRectItem *barraFondo;
    QGraphicsRectItem *barraProgreso;
    QGraphicsSimpleTextItem *textoProgreso;
    QGraphicsTextItem *textoVictoria;

    QTimer *timer;

    int donacionesActuales;
    int donacionesMeta;
    int anchoBarraTotal;
    bool nivelCompletado;

    bool esperandoLlegarAMeta;
    QGraphicsRectItem *zonaMeta;
    QGraphicsSimpleTextItem *etiquetaMeta;
    QRectF areaMeta;

    void crearZonaMeta();
    void verificarLlegadaMeta();
    void ejecutarVictoria();

    void crearEnemigos();
    void crearBonos();
    void crearBarraProgreso();
    void crearDonaciones();
    void actualizarEnemigos();
    void actualizarBarraProgreso();
    void verificarColisionBonos();
    void verificarColisionDonaciones();
    void completarNivel();
    void limpiarNivel();
    void finalizarCombate();

    static const int FILAS = 13;
    static const int COLUMNAS = 21;
    static const int TAM_CELDA = 64;

    int **plantillaMapa;
    void crearPlantillaMapa();
    void destruirPlantillaMapa();
    QVector<QGraphicsItem*> muros;

    void crearMapa();

    QGraphicsRectItem *barraVidaFondo;
    QGraphicsRectItem *barraVidaRelleno;
    QGraphicsSimpleTextItem *textoVidaMarge;
    void crearBarraVidaMarge();
    void actualizarBarraVidaMarge();

    EnemigoNivel2 *enemigoEnCombate;
    int cooldownRoca;
    int nivelAtaqueAgente;
    bool turnoDeMarge;
    int contadorCooldownTurno;

    bool colisionaConEnemigo(EnemigoNivel2 *enemigo) const;
    void verificarColisionEnemigos();
    int decidirNivelAtaqueAgente() const;
    int obtenerDanoAtaqueAgente(int nivel) const;
    void actualizarCombateAgente();

    QPixmap margeAtaqueDer;
    QPixmap margeAtaqueIzq;
    QPixmap margeAtaqueAbajo;
    QPixmap margeAtaqueArriba;

    QPixmap enemigoAtaqueDer;
    QPixmap enemigoAtaqueIzq;
    QPixmap enemigoAtaqueAbajo;
    QPixmap enemigoAtaqueArriba;

    int anchoFrameAtaque;
    int altoFrameAtaque;
    int frameAtaqueActual;
    int totalFramesAtaqueActual;
    int ticksAnimAtaque;
    int dirAtaqueActual;
    bool ataqueDeMarge;
    bool animacionActiva;

    void cargarSpritesAtaque();
    int calcularDireccionAtaque(float origenX, float origenY, float destinoX, float destinoY) const;
    int obtenerTotalFramesAtaque(bool esMarge, int dir) const;
    QPixmap obtenerFrameAtaque(bool esMarge, int nivelAtaque, int dir, int frame) const;
    void iniciarAnimacionAtaque(bool esMarge, int nivelAtaque, float origenX, float origenY, float destinoX, float destinoY);
    void actualizarAnimacionAtaque();
    void restaurarSpriteTrasAtaque();

    QMediaPlayer *musicaFondo;
    QAudioOutput *salidaAudio;
    QTemporaryFile *tempMusica;

    void iniciarMusicaFondo();
    void detenerMusicaFondo();

private slots:
    void actualizarNivel();

signals:
    void nivelGanado();

public:
    explicit Nivel2(QGraphicsScene *scene, QObject *parent = nullptr);
    bool hayColisionConMuro(float nuevaX, float nuevaY) const;
    bool estaNivelCompletado() const;
    void iniciarNivel();
    ~Nivel2();
};

#endif // NIVEL2_H