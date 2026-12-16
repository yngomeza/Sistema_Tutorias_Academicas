#include <iostream>
#include "Tutor.h"
#include "ConsultasReportes.h"

using namespace std;

int main() {
    int opcion;

    do {
        cout << "\n====================================\n";
        cout << "    SISTEMA DE TUTORIAS ACADEMICAS\n";
        cout << "====================================\n";
        cout << "1. Gestionar tutores\n";
        cout << "2. Consultas y reportes\n";
        cout << "3. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

		switch (opcion) {
		    case 1: {
		        Tutor tutor;
		        tutor.menuTutores();
		        break;
		    }
		
		    case 2:
		        ConsultasReportes::menuConsultasReportes();
		        break;
		
		    case 3:
		        cout << "Saliendo del sistema...\n";
		        break;
		
		    default:
		        cout << "Opcion invalida.\n";
		}
    } while (opcion != 3);

    return 0;
}
