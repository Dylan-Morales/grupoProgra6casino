#include "dylanBlackjack.h"
#include "melinaJugadores.h"
#include "dylanMesas.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>

using namespace std;

int generarAleatorio(int minimo, int maximo)
{
    int numero;
    numero = rand() % (maximo - minimo + 1) + minimo;
    return numero;
}

int obtenerSiguienteIdPartida()
{
    fstream archivo;
    int idActual = 0;
    ApuestaHistorial apuesta;
    archivo.open("apuestas.dat", ios::in | ios::binary);

    if (!archivo)
    {
        return 1;
    }
    else
    {
        while (archivo.read((char*)&apuesta, sizeof(ApuestaHistorial)))
        {
            idActual = apuesta.idPartida;
        }
        archivo.close();
    }

    return idActual + 1;
}

void crearYMezclarMazo(Carta mazo[cartas])
{
    char palos[4][15] = {"Corazones", "Diamantes", "Tréboles", "Picas"};
    char figuras[13][15] = {"As", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    int valores[13] = {11, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10};

    int indice = 0;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 13; j++)
        {
            strcpy(mazo[indice].palo, palos[i]);
            strcpy(mazo[indice].figura, figuras[j]);
            mazo[indice].valorNumerico = valores[j];
            indice++;
        }
    }

    for (int i = 0; i < cartas; i++)
    {
        int aleatorio = generarAleatorio(0, cartas - 1);
        Carta temporal = mazo[i];
        mazo[i] = mazo[aleatorio];
        mazo[aleatorio] = temporal;
    }
}

void calcularPuntajeMano(ManoJuego &mano)
{
    int suma = 0;
    int cantidadAses = 0;

    for (int i = 0; i < mano.cantidadCartas; i++)
    {
        suma = suma + mano.cartas[i].valorNumerico;
        if (strcmp(mano.cartas[i].figura, "As") == 0)
        {
            cantidadAses++;
        }
    }

    while (suma > 21 && cantidadAses > 0)
    {
        suma = suma - 10;
        cantidadAses--;
    }

    mano.puntajeTotal = suma;

    if (cantidadAses > 0)
    {
        mano.tieneAsFlexible = true;
    }
    else
    {
        mano.tieneAsFlexible = false;
    }

    if (mano.cantidadCartas == 2 && mano.puntajeTotal == 21)
    {
        mano.esBlackjackNatural = true;
    }
    else
    {
        mano.esBlackjackNatural = false;
    }
}

void agregarCartaAMano(ManoJuego &mano, Carta mazo[cartas], int &indiceMazo)
{
    if (mano.cantidadCartas < maximoEnMano && indiceMazo < cartas)
    {
        mano.cartas[mano.cantidadCartas] = mazo[indiceMazo];
        mano.cantidadCartas++;
        indiceMazo++;
        calcularPuntajeMano(mano);
    }
}

void mostrarMano(ManoJuego mano, bool ocultarSegundaCarta)
{
    for (int i = 0; i < mano.cantidadCartas; i++)
    {
        if (i == 1 && ocultarSegundaCarta == true)
        {
            cout << "[Carta Oculta] ";
        }
        else
        {
            cout << "[" << mano.cartas[i].figura << " de " << mano.cartas[i].palo << "] ";
        }
    }
    cout << endl;

    if (ocultarSegundaCarta == true)
    {
        cout << "Puntaje visible: " << mano.cartas[0].valorNumerico << endl;
    }
    else
    {
        cout << "Puntaje total: " << mano.puntajeTotal << endl;
    }
}

void jugarPartidaBlackjack()
{
    if (!existenJugadores())
    {
        cout << "No hay jugadores activos registrados." << endl;
        return;
    }

    inicializarMesas();
    char carnetBuscado[15];
    Jugador jugadorLeido;
    Jugador jugadorElegido;
    bool jugadorEncontrado = false;

    fstream archivoJugadores;
    archivoJugadores.open("jugadores.dat", ios::in | ios::binary);
    if (archivoJugadores)
    {
        cout << "Ingrese el carnet del jugador que va a jugar: " << endl;
        cin.ignore(1000, '\n');
        cin.getline(carnetBuscado, 15);
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }

        while (archivoJugadores.read((char*)&jugadorLeido, sizeof(Jugador)) && jugadorEncontrado == false)
        {
            if (strcmp(jugadorLeido.carnet, carnetBuscado) == 0 && jugadorLeido.activo == true)
            {
                jugadorEncontrado = true;
                jugadorElegido = jugadorLeido;
            }
        }
        archivoJugadores.close();
    }

    if (jugadorEncontrado == false)
    {
        cout << "El jugador buscado no está en la lista o está inhabilitado." << endl;
        return;
    }

    int matrizAsientos[mesas][asientos];
    fstream archivoAsientos;
    archivoAsientos.open("asientos.dat", ios::in | ios::binary);
    if (archivoAsientos)
    {
        archivoAsientos.read((char*)matrizAsientos, sizeof(matrizAsientos));
        archivoAsientos.close();
    }

    int idMesaAsignada = 0;
    for (int i = 0; i < mesas; i++)
    {
        for (int j = 0; j < asientos; j++)
        {
            if (matrizAsientos[i][j] == jugadorElegido.idJugador)
            {
                idMesaAsignada = i + 1;
            }
        }
    }

    if (idMesaAsignada == 0)
    {
        cout << "El jugador " << jugadorElegido.nombre << " no está sentado en ninguna mesa. Primero asígnele un asiento en Gestión de Mesas." << endl;
        return;
    }

    mesaBlackjack mesaLeida;
    mesaBlackjack mesaActual;
    bool mesaEncontrada = false;
    fstream archivoMesas;
    archivoMesas.open("mesas.dat", ios::in | ios::binary);
    if (archivoMesas)
    {
        while (archivoMesas.read((char*)&mesaLeida, sizeof(mesaBlackjack)) && mesaEncontrada == false)
        {
            if (mesaLeida.idMesa == idMesaAsignada)
            {
                mesaEncontrada = true;
                mesaActual = mesaLeida;
            }
        }
        archivoMesas.close();
    }

    if (mesaActual.estado == false)
    {
        cout << "La mesa donde está sentado el jugador (" << mesaActual.nombreMesa << ") se encuentra CERRADA." << endl;
        return;
    }

    if (jugadorElegido.saldoBs < mesaActual.apuestaMinima)
    {
        cout << "Saldo insuficiente para la apuesta mínima de esta mesa (" << mesaActual.apuestaMinima << " Bs)." << endl;
        cout << "Saldo actual de " << jugadorElegido.nombre << ": " << jugadorElegido.saldoBs << " Bs. Pase por Caja para comprar fichas." << endl;
        return;
    }

    cout << "\n=======================================" << endl;
    cout << "Mesa:           " << mesaActual.nombreMesa << " (" << mesaActual.tipo << ")" << endl;
    cout << "Jugador:        " << jugadorElegido.nombre << " | Carnet: " << jugadorElegido.carnet << endl;
    cout << "Fichas / Saldo: " << jugadorElegido.saldoBs << " Bs" << endl;
    cout << "Apuesta Mínima: " << mesaActual.apuestaMinima << " Bs" << endl;
    cout << "Apuesta Máxima: " << mesaActual.apuestaMaxima << " Bs" << endl;
    cout << "=======================================\n" << endl;

    float montoApostado;
    cout << "Ingrese el monto en fichas (Bs) a apostar: " << endl;
    cin >> montoApostado;

    while (montoApostado < mesaActual.apuestaMinima || montoApostado > mesaActual.apuestaMaxima || montoApostado > jugadorElegido.saldoBs)
    {
        cout << "ERROR. Ingrese una apuesta dentro de los límites de la mesa y menor o igual a su saldo (" << jugadorElegido.saldoBs << " Bs): " << endl;
        cin >> montoApostado;
    }

    Carta mazo[cartas];
    crearYMezclarMazo(mazo);
    int indiceMazo = 0;

    ManoJuego manoJugador;
    manoJugador.cantidadCartas = 0;
    manoJugador.puntajeTotal = 0;
    manoJugador.tieneAsFlexible = false;
    manoJugador.esBlackjackNatural = false;

    ManoJuego manoCrupier;
    manoCrupier.cantidadCartas = 0;
    manoCrupier.puntajeTotal = 0;
    manoCrupier.tieneAsFlexible = false;
    manoCrupier.esBlackjackNatural = false;

    agregarCartaAMano(manoJugador, mazo, indiceMazo);
    agregarCartaAMano(manoCrupier, mazo, indiceMazo);
    agregarCartaAMano(manoJugador, mazo, indiceMazo);
    agregarCartaAMano(manoCrupier, mazo, indiceMazo);

    bool turnoJugador = true;
    int decision;

    if (manoJugador.esBlackjackNatural == true || manoCrupier.esBlackjackNatural == true)
    {
        turnoJugador = false;
    }

    while (turnoJugador == true)
    {
        system("cls");
        cout << "=== MESA: " << mesaActual.nombreMesa << " | APUESTA: " << montoApostado << " Bs ===" << endl;
        cout << "\nMano del Crupier:" << endl;
        mostrarMano(manoCrupier, true);

        cout << "\nTu Mano (" << jugadorElegido.nombre << "):" << endl;
        mostrarMano(manoJugador, false);

        if (manoJugador.puntajeTotal >= 21)
        {
            turnoJugador = false;
        }
        else
        {
            cout << "\n1. Pedir carta (Hit) \n2. Plantarse (Stand)" << endl;
            cout << "Escoja una opción: " << endl;
            cin >> decision;

            while (decision < 1 || decision > 2)
            {
                cout << "ERROR. Escoja 1 o 2: " << endl;
                cin >> decision;
            }

            if (decision == 1)
            {
                agregarCartaAMano(manoJugador, mazo, indiceMazo);
            }
            else
            {
                turnoJugador = false;
            }
        }
    }

    if (manoJugador.puntajeTotal <= 21 && manoJugador.esBlackjackNatural == false)
    {
        while (manoCrupier.puntajeTotal < 17)
        {
            agregarCartaAMano(manoCrupier, mazo, indiceMazo);
        }
    }

    system("cls");
    cout << "=== RESULTADO FINAL DE LA PARTIDA ===" << endl;
    cout << "\nMano Final del Crupier:" << endl;
    mostrarMano(manoCrupier, false);

    cout << "\nTu Mano Final (" << jugadorElegido.nombre << "):" << endl;
    mostrarMano(manoJugador, false);
    cout << "\n=======================================" << endl;

    char resultadoTexto[15];
    float gananciaNeta = 0.0;

    if (manoJugador.esBlackjackNatural == true && manoCrupier.esBlackjackNatural == false)
    {
        strcpy(resultadoTexto, "Blackjack");
        gananciaNeta = montoApostado * 1.5;
        cout << "¡BLACKJACK NATURAL! Ganaste " << gananciaNeta << " Bs (pago 3:2)." << endl;
    }
    else if (manoJugador.puntajeTotal > 21)
    {
        strcpy(resultadoTexto, "Perdió");
        gananciaNeta = -montoApostado;
        cout << "Te pasaste de 21. Perdiste " << montoApostado << " Bs." << endl;
    }
    else if (manoCrupier.puntajeTotal > 21)
    {
        strcpy(resultadoTexto, "Ganó");
        gananciaNeta = montoApostado;
        cout << "¡El crupier se pasó de 21! Ganaste " << gananciaNeta << " Bs." << endl;
    }
    else if (manoJugador.puntajeTotal > manoCrupier.puntajeTotal)
    {
        strcpy(resultadoTexto, "Ganó");
        gananciaNeta = montoApostado;
        cout << "¡Ganaste la mano! Ganancia neta: +" << gananciaNeta << " Bs." << endl;
    }
    else if (manoJugador.puntajeTotal < manoCrupier.puntajeTotal)
    {
        strcpy(resultadoTexto, "Perdió");
        gananciaNeta = -montoApostado;
        cout << "La casa gana. Perdiste " << montoApostado << " Bs." << endl;
    }
    else
    {
        strcpy(resultadoTexto, "Empate");
        gananciaNeta = 0.0;
        cout << "Empate (Push). Recuperas tu apuesta de " << montoApostado << " Bs." << endl;
    }

    jugadorElegido.saldoBs = jugadorElegido.saldoBs + gananciaNeta;
    cout << "Nuevo saldo de " << jugadorElegido.nombre << ": " << jugadorElegido.saldoBs << " Bs" << endl;

    if (jugadorElegido.saldoBs >= 1000 && strcmp(jugadorElegido.categoria, "VIP") != 0)
    {
        strcpy(jugadorElegido.categoria, "VIP");
        cout << "¡Felicidades! Al superar los 1000 Bs de saldo, " << jugadorElegido.nombre << " ascendió a categoría VIP." << endl;
    }
    else if (jugadorElegido.saldoBs < 1000 && strcmp(jugadorElegido.categoria, "VIP") == 0)
    {
        strcpy(jugadorElegido.categoria, "Estándar");
        cout << "El saldo de " << jugadorElegido.nombre << " bajó de 1000 Bs. Su categoría volvió a Estándar." << endl;
    }

    int posicion = 0;
    bool actualizado = false;
    Jugador jugadorArchivo;
    archivoJugadores.open("jugadores.dat", ios::in | ios::out | ios::binary);
    if (archivoJugadores)
    {
        while (archivoJugadores.read((char*)&jugadorArchivo, sizeof(Jugador)) && actualizado == false)
        {
            if (jugadorArchivo.idJugador == jugadorElegido.idJugador)
            {
                actualizado = true;
                jugadorArchivo.saldoBs = jugadorElegido.saldoBs;
                strcpy(jugadorArchivo.categoria, jugadorElegido.categoria);
                archivoJugadores.seekp(posicion * sizeof(Jugador), ios::beg);
                archivoJugadores.write((char*)&jugadorArchivo, sizeof(Jugador));
            }
            posicion++;
        }
        archivoJugadores.close();
    }

    ApuestaHistorial nuevaApuesta;
    nuevaApuesta.idPartida = obtenerSiguienteIdPartida();
    nuevaApuesta.idJugador = jugadorElegido.idJugador;
    nuevaApuesta.idMesa = mesaActual.idMesa;
    nuevaApuesta.montoApostado = montoApostado;
    strcpy(nuevaApuesta.resultado, resultadoTexto);
    nuevaApuesta.gananciaNeta = gananciaNeta;

    cout << "\nIngrese la fecha de la partida (ej. 14/12/2026 20:30): " << endl;
    cin.ignore(1000, '\n');
    cin.getline(nuevaApuesta.fecha, 25);
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
    }

    fstream archivoApuestas;
    archivoApuestas.open("apuestas.dat", ios::app | ios::binary);
    if (archivoApuestas)
    {
        archivoApuestas.write((char*)&nuevaApuesta, sizeof(ApuestaHistorial));
        archivoApuestas.close();
        cout << "Partida registrada en el historial con ID #" << nuevaApuesta.idPartida << "." << endl;
    }
}

void listarHistorialApuestas()
{
    fstream archivo;
    ApuestaHistorial apuesta;
    bool hayRegistros = false;
    archivo.open("apuestas.dat", ios::in | ios::binary);

    if (archivo)
    {
        while (archivo.read((char*)&apuesta, sizeof(ApuestaHistorial)))
        {
            hayRegistros = true;
            cout << "ID Partida:      " << apuesta.idPartida << endl;
            cout << "ID Jugador:      " << apuesta.idJugador << endl;
            cout << "ID Mesa:         " << apuesta.idMesa << endl;
            cout << "Monto Apostado:  " << apuesta.montoApostado << " Bs" << endl;
            cout << "Resultado:       " << apuesta.resultado << endl;
            cout << "Ganancia Neta:   " << apuesta.gananciaNeta << " Bs" << endl;
            cout << "Fecha:           " << apuesta.fecha << endl;
            cout << "\n=======================================\n" << endl;
        }
        archivo.close();
    }

    if (hayRegistros == false)
    {
        cout << "Aún no hay partidas de Blackjack registradas." << endl;
    }
}

void mostrarReglasBlackjack()
{
    cout << "=== REGLAS BÁSICAS DEL BLACKJACK ===" << endl;
    cout << "1. El objetivo es sumar 21 puntos o acercarse lo más posible sin pasarse." << endl;
    cout << "2. Las cartas numéricas valen su número; J, Q y K valen 10 puntos." << endl;
    cout << "3. El As vale 11 puntos, pero baja automáticamente a 1 si la mano supera 21." << endl;
    cout << "4. Blackjack Natural (21 con las 2 primeras cartas) paga 3 a 2 (1.5x la apuesta)." << endl;
    cout << "5. El crupier está obligado a pedir carta hasta alcanzar al menos 17 puntos." << endl;
    cout << "====================================" << endl;
}

void menuBlackjack()
{
    srand(time(0));
    int contador = 0;
    int opcion;

    while (contador == 0)
    {
        system("cls");
        cout << "1. Jugar partida de Blackjack \n2. Ver historial de partidas \n3. Ver reglas del Blackjack \n4. Volver atrás" << endl;
        cout << "Escoja una opción: " << endl;
        cin >> opcion;

        while (opcion < 1 || opcion > 4)
        {
            cout << "ERROR. Escoja una opción: " << endl;
            cin >> opcion;
        }

        system("cls");

        switch (opcion)
        {
            case 1:
                jugarPartidaBlackjack();
                system("pause");
                break;
            case 2:
                listarHistorialApuestas();
                system("pause");
                break;
            case 3:
                mostrarReglasBlackjack();
                system("pause");
                break;
            case 4:
                contador = 1;
                break;
        }
    }
}