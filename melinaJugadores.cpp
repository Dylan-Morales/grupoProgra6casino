#include "melinaJugadores.h"
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

bool existenJugadores()
{
    fstream archivo;
    Jugador jugador;
    bool activos = false;
    archivo.open("jugadores.dat", ios::in | ios::binary);

    if (!archivo)
    {
        return false;
    }
    else
    {
        while (archivo.read((char*)&jugador, sizeof(Jugador)) && activos == false)
        {
            if (jugador.activo == true)
            {
                activos = true;
            }
        }
        archivo.close();
    }

    return activos;
}

int obtenerSiguienteIdJugador()
{
    fstream archivo;
    int idActual = 0;
    Jugador jugador;
    archivo.open("jugadores.dat", ios::in | ios::binary);

    if (!archivo)
    {
        return 1;
    }
    else
    {
        while (archivo.read((char*)&jugador, sizeof(Jugador)))
        {
            idActual = jugador.idJugador;
        }
        archivo.close();
    }

    return idActual + 1;
}

void registrarJugador()
{
    Jugador nuevoJugador;
    Jugador jugadorLeido;
    bool encontrado = false;

    cin.ignore();
    cout << "Ingrese el nombre del jugador: " << endl;
    cin.getline(nuevoJugador.nombre, 50);
    cout << "Ingrese el carnet del jugador: " << endl;
    cin.getline(nuevoJugador.carnet, 15);

    fstream archivo;
    archivo.open("jugadores.dat", ios::in | ios::binary);

    if (archivo)
    {
        while (archivo.read((char*)&jugadorLeido, sizeof(Jugador)) && encontrado == false)
        {
            if (strcmp(jugadorLeido.carnet, nuevoJugador.carnet) == 0 && jugadorLeido.activo == true)
            {
                encontrado = true;
            }
        }
        archivo.close();
    }

    if (encontrado == true)
    {
        cout << "Ya hay un jugador registrado con ese carnet." << endl;
    }
    else
    {
        nuevoJugador.idJugador = obtenerSiguienteIdJugador();
        nuevoJugador.saldoBs = 0.0;
        strcpy(nuevoJugador.categoria, "Estandar");
        nuevoJugador.activo = true;

        archivo.open("jugadores.dat", ios::app | ios::binary);
        if (archivo)
        {
            archivo.write((char*)&nuevoJugador, sizeof(Jugador));
            archivo.close();
            cout << "Se registro al jugador correctamente. ID asignado: " << nuevoJugador.idJugador << endl;
        }
        else
        {
            cout << "No se pudo abrir el archivo para guardar el registro." << endl;
        }
    }
}

void listarJugadores()
{
    if (!existenJugadores())
    {
        cout << "No hay jugadores activos registrados." << endl;
    }
    else
    {
        fstream archivo;
        Jugador jugador;
        archivo.open("jugadores.dat", ios::in | ios::binary);

        if (archivo)
        {
            while (archivo.read((char*)&jugador, sizeof(Jugador)))
            {
                if (jugador.activo == true)
                {
                    cout << "ID:           " << jugador.idJugador << endl;
                    cout << "Nombre:       " << jugador.nombre << endl;
                    cout << "Carnet:       " << jugador.carnet << endl;
                    cout << "Saldo Bs:     " << jugador.saldoBs << endl;
                    cout << "Categoria:    " << jugador.categoria << endl;
                    cout << "\n=======================================\n" << endl;
                }
            }
            archivo.close();
        }
        else
        {
            cout << "No se pudo abrir el archivo de jugadores." << endl;
        }
    }
}

void buscarJugadorPorCarnet()
{
    if (!existenJugadores())
    {
        cout << "No hay jugadores activos registrados." << endl;
    }
    else
    {
        bool encontrado = false;
        Jugador jugador;
        fstream archivo;
        archivo.open("jugadores.dat", ios::in | ios::binary);

        if (archivo)
        {
            char carnetJugadorBuscado[15];
            cout << "Ingrese un carnet para buscarlo: " << endl;
            cin.ignore();
            cin.getline(carnetJugadorBuscado, 15);

            while (archivo.read((char*)&jugador, sizeof(Jugador)) && encontrado == false)
            {
                if (strcmp(jugador.carnet, carnetJugadorBuscado) == 0 && jugador.activo == true)
                {
                    encontrado = true;
                    cout << "ID:           " << jugador.idJugador << endl;
                    cout << "Nombre:       " << jugador.nombre << endl;
                    cout << "Carnet:       " << jugador.carnet << endl;
                    cout << "Saldo Bs:     " << jugador.saldoBs << endl;
                    cout << "Categoria:    " << jugador.categoria << endl;
                    cout << "\n=======================================\n" << endl;
                    cout << "Jugador encontrado con exito." << endl;
                }
            }
            archivo.close();
        }
        else
        {
            cout << "No se pudo abrir el archivo." << endl;
        }

        if (encontrado == false)
        {
            cout << "El jugador buscado no esta en la lista o esta inhabilitado." << endl;
        }
    }
}

void inhabilitarJugador()
{
    if (!existenJugadores())
    {
        cout << "No hay jugadores activos registrados." << endl;
    }
    else
    {
        Jugador jugador;
        char carnetBuscado[15];
        fstream archivo;
        bool encontrado = false;
        archivo.open("jugadores.dat", ios::in | ios::out | ios::binary);

        if (archivo)
        {
            cout << "Ingrese el carnet de la persona que quiere inhabilitar: " << endl;
            cin.ignore();
            cin.getline(carnetBuscado, 15);

            while (archivo.read((char*)&jugador, sizeof(Jugador)) && encontrado == false)
            {
                if (strcmp(jugador.carnet, carnetBuscado) == 0 && jugador.activo == true)
                {
                    jugador.activo = false;
                    archivo.seekp(-static_cast<int>(sizeof(Jugador)), ios::cur);
                    archivo.write((char*)&jugador, sizeof(Jugador));
                    encontrado = true;
                    cout << "Jugador inhabilitado correctamente." << endl;
                }
            }
            archivo.close();
        }
        else
        {
            cout << "No se pudo abrir el archivo." << endl;
        }

        if (encontrado == false)
        {
            cout << "El jugador buscado no esta en la lista o ya esta inhabilitado." << endl;
        }
    }
}

void menuJugadores()
{
    int contador = 0;
    int opcion;
    while (contador == 0)
    {

        system("cls");
        cout << "1. Registrar jugador \n2. Mostrar jugadores \n3. Buscar jugador por carnet \n4. Inhabilitar jugador por carnet \n5. Volver atrás" << endl;
        cout << "Escoja una opción " << endl;
        cin >> opcion;
        while (opcion < 1 || opcion > 5)
        {
            cout << "ERROR. Escoja una opción " << endl;
            cin >> opcion;
        }

        system("cls");
        switch (opcion)
        {
            case 1:
                registrarJugador();
                system("pause");
                break;
            case 2:
                listarJugadores();
                system("pause");
                break;
            case 3:
                buscarJugadorPorCarnet();
                system("pause");
                break;
            case 4:
                inhabilitarJugador();
                system("pause");
                break;
            case 5:
                contador = 1;
                break;
        }
    }
}