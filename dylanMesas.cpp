#include "dylanMesas.h"
#include "melinaJugadores.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>

using namespace std;

void inicializarAsientos()
{
    fstream archivo;
    archivo.open("asientos.dat", ios::in | ios::binary);

    if (!archivo)
    {
        int matrizAsientos[mesas][asientos];
        for (int i = 0; i < mesas; i++)
        {
            for (int j = 0; j < asientos; j++)
            {
                matrizAsientos[i][j] = 0;
            }
        }

        archivo.open("asientos.dat", ios::out | ios::binary);
        if (archivo)
        {
            archivo.write((char*)matrizAsientos, sizeof(matrizAsientos));
            archivo.close();
        }
    }
    else
    {
        archivo.close();
    }
}

void inicializarMesas()
{
    inicializarAsientos();
    fstream archivo;
    archivo.open("mesas.dat", ios::in | ios::binary);

    if (!archivo)
    {
        archivo.open("mesas.dat", ios::out | ios::binary);
        if (archivo)
        {
            mesaBlackjack listaMesas[mesas];

            listaMesas[0].idMesa = 1;
            strcpy(listaMesas[0].nombreMesa, "Mesa Blackjack Clásica 1");
            strcpy(listaMesas[0].tipo, "Estándar");
            listaMesas[0].apuestaMinima = 10.0;
            listaMesas[0].apuestaMaxima = 500.0;
            listaMesas[0].capacidadAsientos = asientos;
            listaMesas[0].estado = true;

            listaMesas[1].idMesa = 2;
            strcpy(listaMesas[1].nombreMesa, "Mesa Blackjack Clásica 2");
            strcpy(listaMesas[1].tipo, "Estándar");
            listaMesas[1].apuestaMinima = 20.0;
            listaMesas[1].apuestaMaxima = 800.0;
            listaMesas[1].capacidadAsientos = asientos;
            listaMesas[1].estado = true;

            listaMesas[2].idMesa = 3;
            strcpy(listaMesas[2].nombreMesa, "Mesa Blackjack VIP Oro");
            strcpy(listaMesas[2].tipo, "VIP");
            listaMesas[2].apuestaMinima = 100.0;
            listaMesas[2].apuestaMaxima = 5000.0;
            listaMesas[2].capacidadAsientos = asientos;
            listaMesas[2].estado = true;

            listaMesas[3].idMesa = 4;
            strcpy(listaMesas[3].nombreMesa, "Mesa Blackjack VIP Diamante");
            strcpy(listaMesas[3].tipo, "VIP");
            listaMesas[3].apuestaMinima = 250.0;
            listaMesas[3].apuestaMaxima = 10000.0;
            listaMesas[3].capacidadAsientos = asientos;
            listaMesas[3].estado = true;

            for (int i = 0; i < mesas; i++)
            {
                archivo.write((char*)&listaMesas[i], sizeof(mesaBlackjack));
            }

            archivo.close();
        }
    }
    else
    {
        archivo.close();
    }
}

void listarMesasYAsientos()
{
    inicializarMesas();
    int matrizAsientos[mesas][asientos];

    fstream archivoAsientos;
    archivoAsientos.open("asientos.dat", ios::in | ios::binary);
    if (archivoAsientos)
    {
        archivoAsientos.read((char*)matrizAsientos, sizeof(matrizAsientos));
        archivoAsientos.close();
    }

    fstream archivo;
    mesaBlackjack mesa;
    archivo.open("mesas.dat", ios::in | ios::binary);

    if (archivo)
    {
        int fila = 0;
        while (archivo.read((char*)&mesa, sizeof(mesaBlackjack)))
        {
            cout << "ID Mesa:            " << mesa.idMesa << endl;
            cout << "Nombre:             " << mesa.nombreMesa << endl;
            cout << "Tipo:               " << mesa.tipo << endl;
            cout << "Apuesta Mínima Bs:  " << mesa.apuestaMinima << endl;
            cout << "Apuesta Máxima Bs:  " << mesa.apuestaMaxima << endl;
            if (mesa.estado == true)
            {
                cout << "Estado:             Abierta" << endl;
            }
            else
            {
                cout << "Estado:             Cerrada" << endl;
            }

            cout << "Asientos:           ";
            for (int j = 0; j < asientos; j++)
            {
                if (matrizAsientos[fila][j] == 0)
                {
                    cout << "[A" << j + 1 << ": Libre] ";
                }
                else
                {
                    cout << "[A" << j + 1 << ": ID " << matrizAsientos[fila][j] << "] ";
                }
            }
            cout << "\n=======================================\n" << endl;
            fila++;
        }
        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo de mesas." << endl;
    }
}

void sentarJugadorEnMesa()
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
        cout << "Ingrese el carnet del jugador que desea sentar: " << endl;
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

    bool yaSentado = false;
    for (int i = 0; i < mesas; i++)
    {
        for (int j = 0; j < asientos; j++)
        {
            if (matrizAsientos[i][j] == jugadorElegido.idJugador)
            {
                yaSentado = true;
            }
        }
    }

    if (yaSentado == true)
    {
        cout << "Este jugador ya está sentado en una mesa." << endl;
        return;
    }

    int numMesa, numAsiento;
    cout << "Jugador: " << jugadorElegido.nombre << " | Carnet: " << jugadorElegido.carnet << " (Categoría: " << jugadorElegido.categoria << ")" << endl;
    cout << "Ingrese el número de mesa (1 - 4): " << endl;
    cin >> numMesa;
    while (numMesa < 1 || numMesa > mesas)
    {
        cout << "ERROR. Ingrese una mesa válida (1 - 4): " << endl;
        cin >> numMesa;
    }

    mesaBlackjack mesaElegida;
    bool mesaEncontrada = false;
    fstream archivoMesas;
    archivoMesas.open("mesas.dat", ios::in | ios::binary);
    if (archivoMesas)
    {
        while (archivoMesas.read((char*)&mesaElegida, sizeof(mesaBlackjack)) && mesaEncontrada == false)
        {
            if (mesaElegida.idMesa == numMesa)
            {
                mesaEncontrada = true;
            }
        }
        archivoMesas.close();
    }

    if (mesaElegida.estado == false)
    {
        cout << "Esa mesa se encuentra CERRADA." << endl;
        return;
    }

    if (strcmp(mesaElegida.tipo, "VIP") == 0 && strcmp(jugadorElegido.categoria, "VIP") != 0)
    {
        cout << "Acceso denegado. Esta mesa es exclusiva para jugadores VIP." << endl;
        return;
    }

    cout << "Ingrese el número de asiento (1 - 5): " << endl;
    cin >> numAsiento;
    while (numAsiento < 1 || numAsiento > asientos)
    {
        cout << "ERROR. Ingrese un asiento válido (1 - 5): " << endl;
        cin >> numAsiento;
    }

    if (matrizAsientos[numMesa - 1][numAsiento - 1] != 0)
    {
        cout << "Ese asiento ya está ocupado por otro jugador." << endl;
    }
    else
    {
        matrizAsientos[numMesa - 1][numAsiento - 1] = jugadorElegido.idJugador;
        archivoAsientos.open("asientos.dat", ios::out | ios::binary);
        if (archivoAsientos)
        {
            archivoAsientos.write((char*)matrizAsientos, sizeof(matrizAsientos));
            archivoAsientos.close();
        }
        cout << "Jugador sentado correctamente en la Mesa " << numMesa << ", Asiento " << numAsiento << "." << endl;
    }
}

void liberarAsiento()
{
    inicializarMesas();
    int numMesa, numAsiento;

    cout << "Ingrese el número de mesa (1 - 4): " << endl;
    cin >> numMesa;
    while (numMesa < 1 || numMesa > mesas)
    {
        cout << "ERROR. Ingrese una mesa válida (1 - 4): " << endl;
        cin >> numMesa;
    }

    cout << "Ingrese el número de asiento a liberar (1 - 5): " << endl;
    cin >> numAsiento;
    while (numAsiento < 1 || numAsiento > asientos)
    {
        cout << "ERROR. Ingrese un asiento válido (1 - 5): " << endl;
        cin >> numAsiento;
    }

    int matrizAsientos[mesas][asientos];
    fstream archivoAsientos;
    archivoAsientos.open("asientos.dat", ios::in | ios::binary);
    if (archivoAsientos)
    {
        archivoAsientos.read((char*)matrizAsientos, sizeof(matrizAsientos));
        archivoAsientos.close();
    }

    if (matrizAsientos[numMesa - 1][numAsiento - 1] == 0)
    {
        cout << "Ese asiento ya estaba libre." << endl;
    }
    else
    {
        matrizAsientos[numMesa - 1][numAsiento - 1] = 0;
        archivoAsientos.open("asientos.dat", ios::out | ios::binary);
        if (archivoAsientos)
        {
            archivoAsientos.write((char*)matrizAsientos, sizeof(matrizAsientos));
            archivoAsientos.close();
        }
        cout << "Asiento liberado correctamente." << endl;
    }
}

void cambiarEstadoMesa()
{
    inicializarMesas();
    int idBuscado;
    bool encontrado = false;
    mesaBlackjack mesa;
    fstream archivo;
    archivo.open("mesas.dat", ios::in | ios::out | ios::binary);

    if (archivo)
    {
        cout << "Ingrese el ID de la mesa (1 - 4): " << endl;
        cin >> idBuscado;

        while (archivo.read((char*)&mesa, sizeof(mesaBlackjack)) && encontrado == false)
        {
            if (mesa.idMesa == idBuscado)
            {
                encontrado = true;
                if (mesa.estado == true)
                {
                    mesa.estado = false;
                    cout << "La mesa " << mesa.nombreMesa << " ahora está CERRADA." << endl;
                }
                else
                {
                    mesa.estado = true;
                    cout << "La mesa " << mesa.nombreMesa << " ahora está ABIERTA." << endl;
                }

                archivo.seekp(-static_cast<int>(sizeof(mesaBlackjack)), ios::cur);
                archivo.write((char*)&mesa, sizeof(mesaBlackjack));
            }
        }
        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo de mesas." << endl;
    }

    if (encontrado == false)
    {
        cout << "No se encontró ninguna mesa con ese ID." << endl;
    }
}

void modificarLimitesMesa()
{
    inicializarMesas();
    int idBuscado;
    bool encontrado = false;
    mesaBlackjack mesa;
    fstream archivo;
    archivo.open("mesas.dat", ios::in | ios::out | ios::binary);

    if (archivo)
    {
        cout << "Ingrese el ID de la mesa a modificar (1 - 4): " << endl;
        cin >> idBuscado;

        while (archivo.read((char*)&mesa, sizeof(mesaBlackjack)) && encontrado == false)
        {
            if (mesa.idMesa == idBuscado)
            {
                encontrado = true;
                cout << "Mesa seleccionada: " << mesa.nombreMesa << " (" << mesa.tipo << ")" << endl;
                cout << "Límites actuales: Min " << mesa.apuestaMinima << " Bs | Max " << mesa.apuestaMaxima << " Bs" << endl;

                cout << "Ingrese la nueva apuesta mínima en Bs: " << endl;
                cin >> mesa.apuestaMinima;
                while (mesa.apuestaMinima <= 0)
                {
                    cout << "ERROR. Ingrese un monto mayor a 0: " << endl;
                    cin >> mesa.apuestaMinima;
                }

                cout << "Ingrese la nueva apuesta máxima en Bs: " << endl;
                cin >> mesa.apuestaMaxima;
                while (mesa.apuestaMaxima <= mesa.apuestaMinima)
                {
                    cout << "ERROR. La apuesta máxima debe ser mayor a la mínima: " << endl;
                    cin >> mesa.apuestaMaxima;
                }

                archivo.seekp(-static_cast<int>(sizeof(mesaBlackjack)), ios::cur);
                archivo.write((char*)&mesa, sizeof(mesaBlackjack));
                cout << "Límites actualizados correctamente." << endl;
            }
        }
        archivo.close();
    }
    else
    {
        cout << "No se pudo abrir el archivo de mesas." << endl;
    }

    if (encontrado == false)
    {
        cout << "No se encontró ninguna mesa con ese ID." << endl;
    }
}

void menuMesas()
{
    inicializarMesas();
    int contador = 0;
    int opcion;

    while (contador == 0)
    {
        system("cls");
        cout << "1. Ver mesas y matriz de asientos \n2. Sentar jugador en mesa \n3. Liberar asiento \n4. Abrir / Cerrar mesa \n5. Modificar límites de apuesta \n6. Volver atrás" << endl;
        cout << "Escoja una opción: " << endl;
        cin >> opcion;

        while (opcion < 1 || opcion > 6)
        {
            cout << "ERROR. Escoja una opción: " << endl;
            cin >> opcion;
        }

        system("cls");

        switch (opcion)
        {
            case 1:
                listarMesasYAsientos();
                system("pause");
                break;
            case 2:
                sentarJugadorEnMesa();
                system("pause");
                break;
            case 3:
                liberarAsiento();
                system("pause");
                break;
            case 4:
                cambiarEstadoMesa();
                system("pause");
                break;
            case 5:
                modificarLimitesMesa();
                system("pause");
                break;
            case 6:
                contador = 1;
                break;
        }
    }
}