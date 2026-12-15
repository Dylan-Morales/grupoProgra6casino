#ifndef estructuras_h
#define estructuras_h

const int mesas = 4;
const int asientos= 5;
const int cartas = 52;
const int maximoEnMano = 12;

struct Jugador
{
    int idJugador;
    char nombre[50];
    char carnet [15];
    float saldoBs;
    char categoria [15];
    bool activo;
};

struct mesaBlackjack
{
    int idMesa;
    char nombreMesa [30];
    char tipo [15];
    float apuestaMinima;
    float apuestaMaxima;
    int capacidadAsientos;
    bool estado;
};

struct TransaccionCaja
{
    int idTransaccion;
    int idJugador;
    char tipoOperacion [15];
    float montoBs;
    int fichasEquivalentes;
    char fechaHora [25];
};

struct Carta 
{
    char palo [15];
    char figura [15];
    int valorNumerico;
};

struct ManoJuego
{
    Carta cartas [maximoEnMano];
    int cantidadCartas;
    int puntajeTotal;
    bool tieneAsFlexible;
    bool esBlackjackNatural;
};

struct ApuestaHistorial
{
    int idPartida;
    int idJugador;
    int idMesa;
    float montoApostado;
    char resultado [15];
    float gananciaNeta; 
    char fecha [25];
};

#endif