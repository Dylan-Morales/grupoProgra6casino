#include "valeriaCaja.h"
#include "melinaJugadores.h"
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

int obtenerSiguienteIdTransaccion()
{
    fstream archivo;
    int idActual = 0;
    TransaccionCaja transaccion;
    archivo.open("transacciones.dat", ios::in | ios::binary);

    if (!archivo)
    {
        return 1;
    }
    else
    {
        while (archivo.read((char*)&transaccion, sizeof(TransaccionCaja)))
        {
            idActual = transaccion.idTransaccion;
        }
        archivo.close();
    }

    return idActual + 1;
}

void emitirComprobanteOficialTxt(TransaccionCaja transaccion, Jugador jugador)
{
    fstream archivoTxt;
    archivoTxt.open("comprobantes_caja.txt", ios::app);

    if (archivoTxt)
    {
        archivoTxt << "==========================================" << endl;
        archivoTxt << "      CASINO  - COMPROBANTE         " << endl;
        archivoTxt << "==========================================" << endl;
        archivoTxt << "Nro. Comprobante:   #" << transaccion.idTransaccion << endl;
        archivoTxt << "Fecha y Hora:       " << transaccion.fechaHora << endl;
        archivoTxt << "Operación:          " << transaccion.tipoOperacion << endl;
        archivoTxt << "------------------------------------------" << endl;
        archivoTxt << "ID Jugador:         " << jugador.idJugador << endl;
        archivoTxt << "Nombre:             " << jugador.nombre << endl;
        archivoTxt << "Carnet:             " << jugador.carnet << endl;
        archivoTxt << "Categoría:          " << jugador.categoria << endl;
        archivoTxt << "------------------------------------------" << endl;
        archivoTxt << "Monto en Bs:        " << transaccion.montoBs << " Bs" << endl;
        archivoTxt << "Fichas Equivalentes:" << transaccion.fichasEquivalentes << " fichas" << endl;
        archivoTxt << "Saldo Actualizado:  " << jugador.saldoBs << " Bs" << endl;
        archivoTxt << "==========================================\n" << endl;
        archivoTxt.close();
    }
}

void depositarSaldo()
{
    if (!existenJugadores())
    {
        cout << "No hay jugadores activos registrados." << endl;
    }
    else
    {
        Jugador jugadorLeido;
        Jugador jugadorElegido;
        char carnetBuscado[15];
        fstream archivo;
        bool encontrado = false;
        int posicion = 0;
        int posicionEncontrada = -1;

        archivo.open("jugadores.dat", ios::in | ios::out | ios::binary);

        if (archivo)
        {
            cout << "Ingrese el carnet del jugador para comprar fichas: " << endl;
            cin.ignore(1000, '\n');
            cin.getline(carnetBuscado, 15);
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            while (archivo.read((char*)&jugadorLeido, sizeof(Jugador)) && encontrado == false)
            {
                if (strcmp(jugadorLeido.carnet, carnetBuscado) == 0 && jugadorLeido.activo == true)
                {
                    encontrado = true;
                    jugadorElegido = jugadorLeido;
                    posicionEncontrada = posicion;
                }
                posicion++;
            }

            if (encontrado == true)
            {
                float monto;
                cout << "Jugador: " << jugadorElegido.nombre << endl;
                cout << "Saldo actual: " << jugadorElegido.saldoBs << " Bs (" << static_cast<int>(jugadorElegido.saldoBs) << " fichas)" << endl;
                cout << "Tasa de cambio: 1 Bs = 1 ficha" << endl;
                cout << "Ingrese el monto en Bs a depositar: " << endl;
                cin >> monto;

                while (monto <= 0)
                {
                    cout << "ERROR. Ingrese un monto mayor a 0: " << endl;
                    cin >> monto;
                }

                jugadorElegido.saldoBs = jugadorElegido.saldoBs + monto;

                if (jugadorElegido.saldoBs >= 1000)
                {
                    strcpy(jugadorElegido.categoria, "VIP");
                }

                archivo.clear();
                archivo.seekp(posicionEncontrada * sizeof(Jugador), ios::beg);
                archivo.write((char*)&jugadorElegido, sizeof(Jugador));

                TransaccionCaja nuevaTransaccion;
                nuevaTransaccion.idTransaccion = obtenerSiguienteIdTransaccion();
                nuevaTransaccion.idJugador = jugadorElegido.idJugador;
                strcpy(nuevaTransaccion.tipoOperacion, "Compra Fichas");
                nuevaTransaccion.montoBs = monto;
                nuevaTransaccion.fichasEquivalentes = static_cast<int>(monto);

                cout << "Ingrese la fecha y hora (ej. 14/12/2026 20:00): " << endl;
                cin.ignore(1000, '\n');
                cin.getline(nuevaTransaccion.fechaHora, 25);
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                }

                fstream archivoTransacciones;
                archivoTransacciones.open("transacciones.dat", ios::app | ios::binary);
                if (archivoTransacciones)
                {
                    archivoTransacciones.write((char*)&nuevaTransaccion, sizeof(TransaccionCaja));
                    archivoTransacciones.close();
                }

                emitirComprobanteOficialTxt(nuevaTransaccion, jugadorElegido);

                cout << "Compra de fichas realizada con éxito." << endl;
                cout << "Fichas acreditadas: " << nuevaTransaccion.fichasEquivalentes << " fichas" << endl;
                cout << "Nuevo saldo: " << jugadorElegido.saldoBs << " Bs (" << static_cast<int>(jugadorElegido.saldoBs) << " fichas)" << endl;
                cout << "Categoría actual: " << jugadorElegido.categoria << endl;
                cout << "Comprobante oficial emitido en 'comprobantes_caja.txt'." << endl;
            }

            archivo.close();
        }
        else
        {
            cout << "No se pudo abrir el archivo de jugadores." << endl;
        }

        if (encontrado == false)
        {
            cout << "El jugador buscado no está en la lista o está inhabilitado." << endl;
        }
    }
}

void retirarSaldo()
{
    if (!existenJugadores())
    {
        cout << "No hay jugadores activos registrados." << endl;
    }
    else
    {
        Jugador jugadorLeido;
        Jugador jugadorElegido;
        char carnetBuscado[15];
        fstream archivo;
        bool encontrado = false;
        int posicion = 0;
        int posicionEncontrada = -1;

        archivo.open("jugadores.dat", ios::in | ios::out | ios::binary);

        if (archivo)
        {
            cout << "Ingrese el carnet del jugador para canjear fichas: " << endl;
            cin.ignore(1000, '\n');
            cin.getline(carnetBuscado, 15);
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            while (archivo.read((char*)&jugadorLeido, sizeof(Jugador)) && encontrado == false)
            {
                if (strcmp(jugadorLeido.carnet, carnetBuscado) == 0 && jugadorLeido.activo == true)
                {
                    encontrado = true;
                    jugadorElegido = jugadorLeido;
                    posicionEncontrada = posicion;
                }
                posicion++;
            }

            if (encontrado == true)
            {
                if (jugadorElegido.saldoBs <= 0)
                {
                    cout << "El jugador no tiene fichas ni saldo disponible para retirar." << endl;
                }
                else
                {
                    float monto;
                    cout << "Jugador: " << jugadorElegido.nombre << endl;
                    cout << "Disponible: " << static_cast<int>(jugadorElegido.saldoBs) << " fichas (" << jugadorElegido.saldoBs << " Bs)" << endl;
                    cout << "Ingrese la cantidad de fichas a canjear por Bs: " << endl;
                    cin >> monto;

                    while (monto <= 0 || monto > jugadorElegido.saldoBs)
                    {
                        cout << "ERROR. Ingrese una cantidad válida (mayor a 0 y menor o igual a sus fichas): " << endl;
                        cin >> monto;
                    }

                    jugadorElegido.saldoBs = jugadorElegido.saldoBs - monto;

                    if (jugadorElegido.saldoBs < 1000 && strcmp(jugadorElegido.categoria, "VIP") == 0)
                    {
                        strcpy(jugadorElegido.categoria, "Estándar");
                        cout << "Al bajar de 1000 Bs, la categoría del jugador volvió a Estándar." << endl;
                    }

                    archivo.clear();
                    archivo.seekp(posicionEncontrada * sizeof(Jugador), ios::beg);
                    archivo.write((char*)&jugadorElegido, sizeof(Jugador));

                    TransaccionCaja nuevaTransaccion;
                    nuevaTransaccion.idTransaccion = obtenerSiguienteIdTransaccion();
                    nuevaTransaccion.idJugador = jugadorElegido.idJugador;
                    strcpy(nuevaTransaccion.tipoOperacion, "Canje Fichas");
                    nuevaTransaccion.montoBs = monto;
                    nuevaTransaccion.fichasEquivalentes = static_cast<int>(monto);

                    cout << "Ingrese la fecha y hora (ej. 14/12/2026 20:00): " << endl;
                    cin.ignore(1000, '\n');
                    cin.getline(nuevaTransaccion.fechaHora, 25);
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    fstream archivoTransacciones;
                    archivoTransacciones.open("transacciones.dat", ios::app | ios::binary);
                    if (archivoTransacciones)
                    {
                        archivoTransacciones.write((char*)&nuevaTransaccion, sizeof(TransaccionCaja));
                        archivoTransacciones.close();
                    }

                    emitirComprobanteOficialTxt(nuevaTransaccion, jugadorElegido);

                    cout << "Canje realizado con éxito. Entregado: " << monto << " Bs." << endl;
                    cout << "Saldo restante: " << jugadorElegido.saldoBs << " Bs (" << static_cast<int>(jugadorElegido.saldoBs) << " fichas)" << endl;
                    cout << "Categoría actual: " << jugadorElegido.categoria << endl;
                    cout << "Comprobante oficial emitido en 'comprobantes_caja.txt'." << endl;
                }
            }

            archivo.close();
        }
        else
        {
            cout << "No se pudo abrir el archivo de jugadores." << endl;
        }

        if (encontrado == false)
        {
            cout << "El jugador buscado no está en la lista o está inhabilitado." << endl;
        }
    }
}

void consultarMovimientosJugador()
{
    if (!existenJugadores())
    {
        cout << "No hay jugadores activos registrados." << endl;
    }
    else
    {
        Jugador jugadorLeido;
        Jugador jugadorElegido;
        char carnetBuscado[15];
        fstream archivo;
        bool encontrado = false;
        archivo.open("jugadores.dat", ios::in | ios::binary);

        if (archivo)
        {
            cout << "Ingrese el carnet del jugador: " << endl;
            cin.ignore(1000, '\n');
            cin.getline(carnetBuscado, 15);
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            while (archivo.read((char*)&jugadorLeido, sizeof(Jugador)) && encontrado == false)
            {
                if (strcmp(jugadorLeido.carnet, carnetBuscado) == 0 && jugadorLeido.activo == true)
                {
                    encontrado = true;
                    jugadorElegido = jugadorLeido;
                    cout << "\n=======================================\n" << endl;
                    cout << "Jugador:            " << jugadorElegido.nombre << endl;
                    cout << "Saldo Bs:           " << jugadorElegido.saldoBs << " Bs" << endl;
                    cout << "Fichas disponibles: " << static_cast<int>(jugadorElegido.saldoBs) << " fichas" << endl;
                    cout << "Categoría:          " << jugadorElegido.categoria << endl;
                    cout << "\n=======================================\n" << endl;
                }
            }
            archivo.close();
        }

        if (encontrado == false)
        {
            cout << "El jugador buscado no está en la lista o está inhabilitado." << endl;
        }
        else
        {
            fstream archivoTransacciones;
            TransaccionCaja transaccion;
            bool tieneMovimientos = false;
            archivoTransacciones.open("transacciones.dat", ios::in | ios::binary);

            if (archivoTransacciones)
            {
                while (archivoTransacciones.read((char*)&transaccion, sizeof(TransaccionCaja)))
                {
                    if (transaccion.idJugador == jugadorElegido.idJugador)
                    {
                        tieneMovimientos = true;
                        cout << "ID Transacción: " << transaccion.idTransaccion << endl;
                        cout << "Operación:      " << transaccion.tipoOperacion << endl;
                        cout << "Monto Bs:       " << transaccion.montoBs << " Bs" << endl;
                        cout << "Fichas:         " << transaccion.fichasEquivalentes << " fichas" << endl;
                        cout << "Fecha y hora:   " << transaccion.fechaHora << endl;
                        cout << "---------------------------------------" << endl;
                    }
                }
                archivoTransacciones.close();
            }

            if (tieneMovimientos == false)
            {
                cout << "Este jugador aún no tiene movimientos en caja." << endl;
            }
        }
    }
}

void menuCaja()
{
    int contador = 0;
    int opcion;

    while (contador == 0)
    {
        system("cls");
        cout << "1. Comprar fichas (Depositar Bs) \n2. Canjear fichas por dinero (Retirar Bs) \n3. Consultar saldo, fichas y movimientos \n4. Volver atrás" << endl;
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
                depositarSaldo();
                system("pause");
                break;
            case 2:
                retirarSaldo();
                system("pause");
                break;
            case 3:
                consultarMovimientosJugador();
                system("pause");
                break;
            case 4:
                contador = 1;
                break;
        }
    }
}
