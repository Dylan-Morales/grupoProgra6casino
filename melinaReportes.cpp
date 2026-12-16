#include "melinaReportes.h"
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>

using namespace std;

void reporteBalanceGeneralCasino()
{
    float totalCompradoBs = 0.0;
    float totalCanjeadoBs = 0.0;
    int cantidadDepositos = 0;
    int cantidadRetiros = 0;

    fstream archivoTransacciones;
    TransaccionCaja transaccion;
    archivoTransacciones.open("transacciones.dat", ios::in | ios::binary);

    if (archivoTransacciones)
    {
        while (archivoTransacciones.read((char*)&transaccion, sizeof(TransaccionCaja)))
        {
            if (strcmp(transaccion.tipoOperacion, "Compra Fichas") == 0 || strcmp(transaccion.tipoOperacion, "Deposito") == 0 || strcmp(transaccion.tipoOperacion, "Depósito") == 0)
            {
                totalCompradoBs = totalCompradoBs + transaccion.montoBs;
                cantidadDepositos++;
            }
            else if (strcmp(transaccion.tipoOperacion, "Canje Fichas") == 0 || strcmp(transaccion.tipoOperacion, "Retiro") == 0)
            {
                totalCanjeadoBs = totalCanjeadoBs + transaccion.montoBs;
                cantidadRetiros++;
            }
        }
        archivoTransacciones.close();
    }

    int totalPartidas = 0;
    int partidasGanadasJugadores = 0;
    int partidasPerdidasJugadores = 0;
    int partidasEmpatadas = 0;
    float totalApostadoBs = 0.0;
    float gananciaNetaCasa = 0.0;

    fstream archivoApuestas;
    ApuestaHistorial apuesta;
    archivoApuestas.open("apuestas.dat", ios::in | ios::binary);

    if (archivoApuestas)
    {
        while (archivoApuestas.read((char*)&apuesta, sizeof(ApuestaHistorial)))
        {
            totalPartidas++;
            totalApostadoBs = totalApostadoBs + apuesta.montoApostado;
            gananciaNetaCasa = gananciaNetaCasa - apuesta.gananciaNeta;

            if (strcmp(apuesta.resultado, "Ganó") == 0 || strcmp(apuesta.resultado, "Blackjack") == 0)
            {
                partidasGanadasJugadores++;
            }
            else if (strcmp(apuesta.resultado, "Perdió") == 0)
            {
                partidasPerdidasJugadores++;
            }
            else
            {
                partidasEmpatadas++;
            }
        }
        archivoApuestas.close();
    }

    float saldoEnFichasCirculando = 0.0;
    int jugadoresActivos = 0;
    int jugadoresVip = 0;

    fstream archivoJugadores;
    Jugador jugador;
    archivoJugadores.open("jugadores.dat", ios::in | ios::binary);

    if (archivoJugadores)
    {
        while (archivoJugadores.read((char*)&jugador, sizeof(Jugador)))
        {
            if (jugador.activo == true)
            {
                jugadoresActivos++;
                saldoEnFichasCirculando = saldoEnFichasCirculando + jugador.saldoBs;
                if (strcmp(jugador.categoria, "VIP") == 0)
                {
                    jugadoresVip++;
                }
            }
        }
        archivoJugadores.close();
    }

    cout << "=== REPORTE GENERAL DEL CASINO ===" << endl;
    cout << "\n--- Resumen de Jugadores ---" << endl;
    cout << "Jugadores activos:              " << jugadoresActivos << endl;
    cout << "Jugadores categoría VIP:        " << jugadoresVip << endl;
    cout << "Fichas en poder de jugadores:   " << saldoEnFichasCirculando << " Bs" << endl;

    cout << "\n--- Resumen de Caja y Fichas ---" << endl;
    cout << "Total compras de fichas (" << cantidadDepositos << "):   " << totalCompradoBs << " Bs" << endl;
    cout << "Total canjes de fichas (" << cantidadRetiros << "):    " << totalCanjeadoBs << " Bs" << endl;
    cout << "Flujo neto en caja:             " << (totalCompradoBs - totalCanjeadoBs) << " Bs" << endl;

    cout << "\n--- Rendimiento en Mesas de Blackjack ---" << endl;
    cout << "Total de partidas jugadas:      " << totalPartidas << endl;
    cout << "Ganadas por jugadores:          " << partidasGanadasJugadores << endl;
    cout << "Ganadas por la casa:            " << partidasPerdidasJugadores << endl;
    cout << "Empates (Push):                 " << partidasEmpatadas << endl;
    cout << "Volumen total apostado:         " << totalApostadoBs << " Bs" << endl;
    cout << "Utilidad neta de la casa:       " << gananciaNetaCasa << " Bs" << endl;
    cout << "==================================" << endl;
}

void reporteEstadisticasJugadores()
{
    fstream archivoJugadores;
    Jugador jugador;
    bool hayJugadores = false;
    archivoJugadores.open("jugadores.dat", ios::in | ios::binary);

    if (!archivoJugadores)
    {
        cout << "No hay registros de jugadores disponibles." << endl;
        return;
    }

    Jugador jugadorMayorSaldo;
    jugadorMayorSaldo.saldoBs = -1.0;

    cout << "=== REPORTE DETALLADO POR JUGADOR ===" << endl;

    while (archivoJugadores.read((char*)&jugador, sizeof(Jugador)))
    {
        if (jugador.activo == true)
        {
            hayJugadores = true;

            if (jugador.saldoBs > jugadorMayorSaldo.saldoBs)
            {
                jugadorMayorSaldo = jugador;
            }

            int partidasJugador = 0;
            int ganadas = 0;
            int perdidas = 0;
            float totalApostado = 0.0;
            float balanceNeto = 0.0;

            fstream archivoApuestas;
            ApuestaHistorial apuesta;
            archivoApuestas.open("apuestas.dat", ios::in | ios::binary);

            if (archivoApuestas)
            {
                while (archivoApuestas.read((char*)&apuesta, sizeof(ApuestaHistorial)))
                {
                    if (apuesta.idJugador == jugador.idJugador)
                    {
                        partidasJugador++;
                        totalApostado = totalApostado + apuesta.montoApostado;
                        balanceNeto = balanceNeto + apuesta.gananciaNeta;

                        if (strcmp(apuesta.resultado, "Ganó") == 0 || strcmp(apuesta.resultado, "Blackjack") == 0)
                        {
                            ganadas++;
                        }
                        else if (strcmp(apuesta.resultado, "Perdió") == 0)
                        {
                            perdidas++;
                        }
                    }
                }
                archivoApuestas.close();
            }

            cout << "ID: " << jugador.idJugador << " | " << jugador.nombre << " (Carnet: " << jugador.carnet << ")" << endl;
            cout << "Categoría:        " << jugador.categoria << endl;
            cout << "Saldo / Fichas:   " << jugador.saldoBs << " Bs" << endl;
            cout << "Partidas jugadas: " << partidasJugador << " (Ganadas: " << ganadas << " | Perdidas: " << perdidas << ")" << endl;
            cout << "Total apostado:   " << totalApostado << " Bs" << endl;
            cout << "Balance en juego: " << balanceNeto << " Bs" << endl;
            cout << "-------------------------------------" << endl;
        }
    }

    archivoJugadores.close();

    if (hayJugadores == false)
    {
        cout << "No hay jugadores activos registrados." << endl;
    }
    else
    {
        cout << "\nJugador con mayor saldo actual: " << jugadorMayorSaldo.nombre << " (" << jugadorMayorSaldo.saldoBs << " Bs)" << endl;
    }
}

void reporteRendimientoMesas()
{
    fstream archivoMesas;
    mesaBlackjack mesa;
    archivoMesas.open("mesas.dat", ios::in | ios::binary);

    if (!archivoMesas)
    {
        cout << "Aún no se han inicializado las mesas del casino." << endl;
        return;
    }

    int matrizAsientos[mesas][asientos];
    bool tieneMatriz = false;
    fstream archivoAsientos;
    archivoAsientos.open("asientos.dat", ios::in | ios::binary);
    if (archivoAsientos)
    {
        archivoAsientos.read((char*)matrizAsientos, sizeof(matrizAsientos));
        archivoAsientos.close();
        tieneMatriz = true;
    }

    cout << "=== REPORTE DE RENDIMIENTO POR MESA ===" << endl;

    int fila = 0;
    while (archivoMesas.read((char*)&mesa, sizeof(mesaBlackjack)))
    {
        int ocupados = 0;
        if (tieneMatriz == true && fila < mesas)
        {
            for (int j = 0; j < asientos; j++)
            {
                if (matrizAsientos[fila][j] != 0)
                {
                    ocupados++;
                }
            }
        }

        int partidasMesa = 0;
        float apostadoMesa = 0.0;
        float gananciaCasaMesa = 0.0;

        fstream archivoApuestas;
        ApuestaHistorial apuesta;
        archivoApuestas.open("apuestas.dat", ios::in | ios::binary);

        if (archivoApuestas)
        {
            while (archivoApuestas.read((char*)&apuesta, sizeof(ApuestaHistorial)))
            {
                if (apuesta.idMesa == mesa.idMesa)
                {
                    partidasMesa++;
                    apostadoMesa = apostadoMesa + apuesta.montoApostado;
                    gananciaCasaMesa = gananciaCasaMesa - apuesta.gananciaNeta;
                }
            }
            archivoApuestas.close();
        }

        cout << "Mesa #" << mesa.idMesa << ": " << mesa.nombreMesa << " (" << mesa.tipo << ")" << endl;
        cout << "Ocupación actual:       " << ocupados << " / " << mesa.capacidadAsientos << " asientos" << endl;
        cout << "Partidas disputadas:    " << partidasMesa << endl;
        cout << "Total apostado en mesa: " << apostadoMesa << " Bs" << endl;
        cout << "Ganancia neta casa:     " << gananciaCasaMesa << " Bs" << endl;
        cout << "---------------------------------------" << endl;
        fila++;
    }

    archivoMesas.close();
}

void reporteHistorialGeneralCaja()
{
    fstream archivoTransacciones;
    TransaccionCaja transaccion;
    bool hayMovimientos = false;
    archivoTransacciones.open("transacciones.dat", ios::in | ios::binary);

    if (!archivoTransacciones)
    {
        cout << "Aún no hay movimientos registrados en caja." << endl;
        return;
    }

    cout << "=== HISTORIAL GENERAL DE CAJA Y FICHAS ===" << endl;

    while (archivoTransacciones.read((char*)&transaccion, sizeof(TransaccionCaja)))
    {
        hayMovimientos = true;

        char nombreJugador[50];
        strcpy(nombreJugador, "Desconocido");
        bool encontrado = false;
        Jugador jugador;

        fstream archivoJugadores;
        archivoJugadores.open("jugadores.dat", ios::in | ios::binary);
        if (archivoJugadores)
        {
            while (archivoJugadores.read((char*)&jugador, sizeof(Jugador)) && encontrado == false)
            {
                if (jugador.idJugador == transaccion.idJugador)
                {
                    encontrado = true;
                    strcpy(nombreJugador, jugador.nombre);
                }
            }
            archivoJugadores.close();
        }

        cout << "ID Transacción: " << transaccion.idTransaccion << endl;
        cout << "Jugador:        " << nombreJugador << " (ID: " << transaccion.idJugador << ")" << endl;
        cout << "Operación:      " << transaccion.tipoOperacion << endl;
        cout << "Monto Bs:       " << transaccion.montoBs << " Bs" << endl;
        cout << "Fichas:         " << transaccion.fichasEquivalentes << " fichas" << endl;
        cout << "Fecha y hora:   " << transaccion.fechaHora << endl;
        cout << "------------------------------------------" << endl;
    }

    archivoTransacciones.close();

    if (hayMovimientos == false)
    {
        cout << "No se encontraron transacciones registradas." << endl;
    }
}

void exportarLogYAuditoriaTxt()
{
    fstream archivoLog;
    archivoLog.open("auditoria_casino.txt", ios::out);

    if (!archivoLog)
    {
        cout << "No se pudo crear el archivo 'auditoria_casino.txt'." << endl;
        return;
    }

    archivoLog << "==========================================================" << endl;
    archivoLog << "     LOG CRONOLÓGICO DE MOVIMIENTOS Y AUDITORÍA (.TXT)    " << endl;
    archivoLog << "==========================================================" << endl;

    archivoLog << "\n[1] REGISTRO CRONOLÓGICO DE CAJA Y FICHAS" << endl;
    archivoLog << "----------------------------------------------------------" << endl;

    fstream archivoTransacciones;
    TransaccionCaja transaccion;
    bool hayTransacciones = false;
    archivoTransacciones.open("transacciones.dat", ios::in | ios::binary);

    if (archivoTransacciones)
    {
        while (archivoTransacciones.read((char*)&transaccion, sizeof(TransaccionCaja)))
        {
            hayTransacciones = true;
            char nombreJugador[50];
            strcpy(nombreJugador, "Desconocido");
            bool encontrado = false;
            Jugador jugador;

            fstream archivoJugadores;
            archivoJugadores.open("jugadores.dat", ios::in | ios::binary);
            if (archivoJugadores)
            {
                while (archivoJugadores.read((char*)&jugador, sizeof(Jugador)) && encontrado == false)
                {
                    if (jugador.idJugador == transaccion.idJugador)
                    {
                        encontrado = true;
                        strcpy(nombreJugador, jugador.nombre);
                    }
                }
                archivoJugadores.close();
            }

            archivoLog << "TX #" << transaccion.idTransaccion
                       << " | Fecha: " << transaccion.fechaHora
                       << " | Jugador: " << nombreJugador << " (ID " << transaccion.idJugador << ")"
                       << " | Operación: " << transaccion.tipoOperacion
                       << " | Monto: " << transaccion.montoBs << " Bs (" << transaccion.fichasEquivalentes << " fichas)" << endl;
        }
        archivoTransacciones.close();
    }

    if (hayTransacciones == false)
    {
        archivoLog << "Sin movimientos de caja registrados." << endl;
    }

    archivoLog << "\n[2] AUDITORÍA CRONOLÓGICA DE PARTIDAS DE BLACKJACK" << endl;
    archivoLog << "----------------------------------------------------------" << endl;

    fstream archivoApuestas;
    ApuestaHistorial apuesta;
    bool hayApuestas = false;
    float gananciaNetaCasa = 0.0;
    archivoApuestas.open("apuestas.dat", ios::in | ios::binary);

    if (archivoApuestas)
    {
        while (archivoApuestas.read((char*)&apuesta, sizeof(ApuestaHistorial)))
        {
            hayApuestas = true;
            gananciaNetaCasa = gananciaNetaCasa - apuesta.gananciaNeta;

            char nombreJugador[50];
            strcpy(nombreJugador, "Desconocido");
            bool encontrado = false;
            Jugador jugador;

            fstream archivoJugadores;
            archivoJugadores.open("jugadores.dat", ios::in | ios::binary);
            if (archivoJugadores)
            {
                while (archivoJugadores.read((char*)&jugador, sizeof(Jugador)) && encontrado == false)
                {
                    if (jugador.idJugador == apuesta.idJugador)
                    {
                        encontrado = true;
                        strcpy(nombreJugador, jugador.nombre);
                    }
                }
                archivoJugadores.close();
            }

            archivoLog << "Partida #" << apuesta.idPartida
                       << " | Fecha: " << apuesta.fecha
                       << " | Mesa #" << apuesta.idMesa
                       << " | Jugador: " << nombreJugador << " (ID " << apuesta.idJugador << ")"
                       << " | Apuesta: " << apuesta.montoApostado << " Bs"
                       << " | Resultado: " << apuesta.resultado
                       << " | Ganancia Jugador: " << apuesta.gananciaNeta << " Bs" << endl;
        }
        archivoApuestas.close();
    }

    if (hayApuestas == false)
    {
        archivoLog << "Sin partidas de Blackjack registradas." << endl;
    }

    archivoLog << "\n----------------------------------------------------------" << endl;
    archivoLog << "UTILIDAD NETA AUDITADA DE LA CASA: " << gananciaNetaCasa << " Bs" << endl;
    archivoLog << "==========================================================" << endl;
    archivoLog.close();

    cout << "Auditoría y log cronológico exportados con éxito al archivo 'auditoria_casino.txt'." << endl;
}

void menuReportes()
{
    int contador = 0;
    int opcion;

    while (contador == 0)
    {
        system("cls");
        cout << "1. Balance general del casino \n2. Estadísticas y ranking de jugadores \n3. Rendimiento por mesa de Blackjack \n4. Historial general de caja y fichas \n5. Exportar log y auditoría a archivo (.txt) \n6. Volver atrás" << endl;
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
                reporteBalanceGeneralCasino();
                system("pause");
                break;
            case 2:
                reporteEstadisticasJugadores();
                system("pause");
                break;
            case 3:
                reporteRendimientoMesas();
                system("pause");
                break;
            case 4:
                reporteHistorialGeneralCaja();
                system("pause");
                break;
            case 5:
                exportarLogYAuditoriaTxt();
                system("pause");
                break;
            case 6:
                contador = 1;
                break;
        }
    }
}
