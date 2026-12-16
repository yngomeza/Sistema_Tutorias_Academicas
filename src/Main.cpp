#include <iostream>
#include "Tutor.h"
#include "SesionTutoria.h"
#include "ConsultasReportes.h"

using namespace std;

int main(){
    int opcion;

    do{
        cout << "\n====================================\n";
        cout << "    SISTEMA DE TUTORIAS ACADEMICAS\n";
        cout << "====================================\n";
        cout << "1. Gestionar tutores\n";
        cout << "2. Gestionar tutorias\n";
        cout << "3. Consultas y reportes\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch(opcion){
            case 1: {
                Tutor tutor;
                tutor.menuTutores();
                break;
            }

            case 2: {
                SesionTutoria sesion;
                sesion.menuTutorias();
                break;
            }

            case 3:
                ConsultasReportes::menuConsultasReportes();
                break;

            case 4:
                cout << "Saliendo del sistema...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
        }

    }while(opcion != 4);

    return 0;
}