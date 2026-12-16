#include "ConsultasReportes.h"
#include "SesionTutoria.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>

static vector<SesionTutoria> cargarSesionesDesdeArchivo() {
    vector<SesionTutoria> sesiones;
    ifstream archivo("data/sesiones.txt");
    if (!archivo.is_open()) return sesiones;

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string codSes, codEst, codTut, fecha, hora, estado, tema, obs;

        getline(ss, codSes, '|');
        getline(ss, codEst, '|');
        getline(ss, codTut, '|');
        getline(ss, fecha, '|');
        getline(ss, hora, '|');
        getline(ss, estado, '|');
        getline(ss, tema, '|');
        getline(ss, obs, '|');

        SesionTutoria s(codSes, codEst, codTut, fecha, hora);
        if (estado == "Cancelada") {
            s.cancelar();
        } else if (!tema.empty() || !obs.empty()) {
            s.registrarSeguimiento(tema, obs);
        }
        sesiones.push_back(s);
    }
    archivo.close();
    return sesiones;
}

void ConsultasReportes::consultarSesionesPorTutor() {
    string codTutor;
    cout << "\nIngrese codigo del tutor: ";
    cin >> codTutor;

    vector<SesionTutoria> sesiones = cargarSesionesDesdeArchivo();
    if (sesiones.empty()) {
        cout << "No hay sesiones registradas o no existe data/sesiones.txt.\n";
        return;
    }

    int encontradas = 0;
    for (size_t i = 0; i < sesiones.size(); ++i) {
        if (sesiones[i].getCodigoTutor() == codTutor) {
            cout << "-----------------------------\n";
            sesiones[i].mostrarInformacion();
            sesiones[i].consultarSeguimiento();
            encontradas++;
        }
    }

    if (encontradas == 0) {
        cout << "No se encontraron sesiones para el tutor " << codTutor << ".\n";
    }
}

void ConsultasReportes::consultarSesionesPorFecha() {
    string fechaBuscada;
    cout << "\nIngrese fecha (DD/MM/AAAA): ";
    cin >> fechaBuscada;

    vector<SesionTutoria> sesiones = cargarSesionesDesdeArchivo();
    if (sesiones.empty()) {
        cout << "No hay sesiones registradas o no existe data/sesiones.txt.\n";
        return;
    }

    int encontradas = 0;
    for (size_t i = 0; i < sesiones.size(); ++i) {
        if (sesiones[i].getFecha() == fechaBuscada) {
            cout << "-----------------------------\n";
            sesiones[i].mostrarInformacion();
            sesiones[i].consultarSeguimiento();
            encontradas++;
        }
    }

    if (encontradas == 0) {
        cout << "No se encontraron sesiones en la fecha " << fechaBuscada << ".\n";
    }
}

void ConsultasReportes::generarReporteGeneral() {
    vector<SesionTutoria> sesiones = cargarSesionesDesdeArchivo();
    ofstream out("reportes/reporte_general.txt");
    if (!out.is_open()) {
        cout << "No se pudo crear reportes/reporte_general.txt.\n";
        return;
    }

    int programadas = 0, realizadas = 0, canceladas = 0;

    out << "=========================================================\n";
    out << "               REPORTE GENERAL DE TUTORIAS               \n";
    out << "=========================================================\n\n";
    out << left
        << setw(10) << "Sesion"
        << setw(12) << "Estudiante"
        << setw(10) << "Tutor"
        << setw(12) << "Fecha"
        << setw(8)  << "Hora"
        << setw(12) << "Estado"
        << setw(22) << "Tema tratado" << "\n";
    out << string(86, '-') << "\n";

    for (size_t i = 0; i < sesiones.size(); ++i) {
        string est = sesiones[i].getEstado();
        string tema = sesiones[i].getSeguimiento().getTemaTratado();

        out << left
            << setw(10) << sesiones[i].getCodigoSesion()
            << setw(12) << sesiones[i].getCodigoEstudiante()
            << setw(10) << sesiones[i].getCodigoTutor()
            << setw(12) << sesiones[i].getFecha()
            << setw(8)  << sesiones[i].getHora()
            << setw(12) << est
            << setw(22) << tema << "\n";

        if (est == "Realizada") realizadas++;
        else if (est == "Cancelada") canceladas++;
        else programadas++;
    }

    out << "\n" << string(86, '-') << "\n";
    out << "Total de sesiones: " << sesiones.size() << "\n";
    out << "Programadas:       " << programadas << "\n";
    out << "Realizadas:        " << realizadas << "\n";
    out << "Canceladas:        " << canceladas << "\n";
    out.close();

    cout << "Reporte general guardado en reportes/reporte_general.txt.\n";
}

void ConsultasReportes::conectarHistorialEstudiante() {
    string codigoEstudiante;
    cout << "\nIngrese codigo del estudiante: ";
    cin >> codigoEstudiante;

    string ruta = "reportes/reporte_estudiante_" + codigoEstudiante + ".txt";
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        cout << "No existe el reporte individual en " << ruta << ".\n";
        return;
    }

    cout << "\n--- HISTORIAL DEL ESTUDIANTE (" << ruta << ") ---\n";
    string linea;
    while (getline(archivo, linea)) {
        cout << linea << "\n";
    }
    archivo.close();
}

void ConsultasReportes::menuConsultasReportes() {
    int opcion;
    do {
        cout << "\n========================================\n";
        cout << "      CONSULTAS Y REPORTES GENERALES    \n";
        cout << "========================================\n";
        cout << "1. Consultar sesiones por tutor\n";
        cout << "2. Consultar sesiones por fecha\n";
        cout << "3. Generar reporte general\n";
        cout << "4. Ver historial por estudiante\n";
        cout << "5. Volver\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: consultarSesionesPorTutor(); break;
            case 2: consultarSesionesPorFecha(); break;
            case 3: generarReporteGeneral(); break;
            case 4: conectarHistorialEstudiante(); break;
            case 5: break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 5);
}