#include "valeriaMenu.h"
#include <iostream>
#include <windows.h>
#include "dylanBlackjack.h"
#include "dylanMesas.h"
#include "melinaJugadores.h"
#include "melinaReportes.h"
#include "valeriaCaja.h"

using namespace std;


void menu ()
{
    SetConsoleOutputCP(65001);
    int contador = 0;
    int opcion;
    while (contador == 0)
    {
        system("cls");
        cout << "=================== MENÚ =====================" << endl;
        cout << "1. Gestión de jugadores \n2. Caja y Fichas \n3. Administración de mesas\n4. Mesa de juego Blacjack \n5. Repordes de auditoría y ranking \n6. Salir" << endl;
        cout << "Ingrese una opción " << endl;
        cin >> opcion;

        while (opcion < 1 || opcion > 6)
        {
            cout << "ERROR. Ingrese una opción válida " << endl;
            cin >> opcion;
        }

        system("cls");

        switch (opcion)
        {
            case 1:
                menuJugadores();
                break;
            
            case 2:
                menuCaja();
                break;
            
            case 3:
                menuMesas();
                break;
            
            case 4:
                menuBlackjack();
                break;
            
            case 5:
                menuReportes();
                break;

            case 6:
                contador = 1;
                cout << "========== SALIENDO DEL MENÚ ============" << endl;
                break;
        }
    }
}