#include "Estudiante.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
using namespace std;

Estudiante::Estudiante(string co, string no, string ap, string cor, string car, int ci)
    : Persona(co, no, ap, cor), carrera(car), ciclo(ci) {
}

void Estudiante::mostrarDatos() {
    cout << "Codigo: " << codigo << endl;
    cout << "Nombres: " << nombres << endl;
    cout << "Apellidos: " << apellidos << endl;
    cout << "Correo: " << correo << endl;
    cout << "Carrera: " << carrera << endl;
    cout << "Ciclo: " << ciclo << endl;
}

string Estudiante::getCarrera() {
    return carrera;
}

int Estudiante::getCiclo() {
    return ciclo;
}

void Estudiante::setCarrera(string &nuevaCarrera) {
    carrera = nuevaCarrera;
}

void Estudiante::setCiclo(int nuevoCiclo) {
    ciclo = nuevoCiclo;
}

static vector<Estudiante> cargarEstudiantes() {
    vector<Estudiante> lista;
    ifstream archivo("data/estudiantes.txt");

    if (!archivo.is_open()) {
        return lista;
    }

    string linea;

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);

        string cod, nom, ape, corr, car, cicloStr;

        getline(ss, cod, '|');
        getline(ss, nom, '|');
        getline(ss, ape, '|');
        getline(ss, corr, '|');
        getline(ss, car, '|');
        getline(ss, cicloStr);

        try {
            int ciclo = stoi(cicloStr);

            lista.push_back(
                Estudiante(cod, nom, ape, corr, car, ciclo)
            );
        }
        catch (...) {
            cout << "Registro invalido encontrado en el archivo.\n";
        }
    }

    archivo.close();
    return lista;
}

static void guardarEstudiantes(vector<Estudiante> lista) {
    ofstream archivo("data/estudiantes.txt");

    if (!archivo.is_open()) {
        cout << "Error al guardar los estudiantes.\n";
        return;
    }

    for (size_t i = 0; i < lista.size(); i++) {
        archivo << lista[i].getCodigo() << "|"
                << lista[i].getNombres() << "|"
                << lista[i].getApellidos() << "|"
                << lista[i].getCorreo() << "|"
                << lista[i].getCarrera() << "|"
                << lista[i].getCiclo() << "\n";
    }

    archivo.close();
}

void Estudiante::agregarEstudiante() {
    vector<Estudiante> lista = cargarEstudiantes();

    string co, no, ap, cor, car;
    int ci;

    cout << "\n===== REGISTRAR ESTUDIANTE =====\n";

    cout << "Codigo: ";
    cin >> co;

    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == co) {
            cout << "Ya existe un estudiante con ese codigo.\n";
            return;
        }
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nombres: ";
    getline(cin, no);

    cout << "Apellidos: ";
    getline(cin, ap);

    cout << "Correo: ";
    getline(cin, cor);

    cout << "Carrera: ";
    getline(cin, car);

    cout << "Ciclo (1-14): ";
    cin >> ci;

    if (ci < 1 || ci > 14) {
        cout << "Ciclo invalido.\n";
        return;
    }

    lista.push_back(Estudiante(co, no, ap, cor, car, ci));

    guardarEstudiantes(lista);

    cout << "\nEstudiante registrado correctamente.\n";
}

void Estudiante::listarEstudiantes() {
    vector<Estudiante> lista = cargarEstudiantes();

    if (lista.empty()) {
        cout << "\nNo hay estudiantes registrados.\n";
        return;
    }

    cout << "\n===== LISTA DE ESTUDIANTES =====\n";

    for (size_t i = 0; i < lista.size(); i++) {
        cout << "\nEstudiante " << i + 1 << endl;
        cout << "--------------------------\n";
        lista[i].mostrarDatos();
    }
}

void Estudiante::buscarEstudiante() {
    vector<Estudiante> lista = cargarEstudiantes();

    string co;

    cout << "\n===== BUSCAR ESTUDIANTE =====\n";
    cout << "Ingrese el codigo: ";
    cin >> co;

    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == co) {
            cout << "\nEstudiante encontrado:\n";
            lista[i].mostrarDatos();
            return;
        }
    }

    cout << "\nNo se encontro el estudiante.\n";
}

void Estudiante::modificarEstudiante() {
    vector<Estudiante> lista = cargarEstudiantes();

    string co;

    cout << "\n===== MODIFICAR ESTUDIANTE =====\n";
    cout << "Ingrese el codigo: ";
    cin >> co;

    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == co) {
            string no, ap, cor, car;
            int ci;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nuevos nombres: ";
            getline(cin, no);

            cout << "Nuevos apellidos: ";
            getline(cin, ap);

            cout << "Nuevo correo: ";
            getline(cin, cor);

            cout << "Nueva carrera: ";
            getline(cin, car);

            cout << "Nuevo ciclo (1-14): ";
            cin >> ci;

            if (ci < 1 || ci > 14) {
                cout << "Ciclo invalido. No se realizaron cambios.\n";
                return;
            }

            lista[i].setNombres(no);
            lista[i].setApellidos(ap);
            lista[i].setCorreo(cor);
            lista[i].setCarrera(car);
            lista[i].setCiclo(ci);

            guardarEstudiantes(lista);

            cout << "\nEstudiante modificado correctamente.\n";
            return;
        }
    }

    cout << "\nNo se encontro el estudiante.\n";
}

void Estudiante::eliminarEstudiante() {
    vector<Estudiante> lista = cargarEstudiantes();

    string co;

    cout << "\n===== ELIMINAR ESTUDIANTE =====\n";
    cout << "Ingrese el codigo: ";
    cin >> co;

    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == co) {
            lista.erase(lista.begin() + i);

            guardarEstudiantes(lista);

            cout << "\nEstudiante eliminado correctamente.\n";
            return;
        }
    }

    cout << "\nNo se encontro el estudiante.\n";
}

void Estudiante::menuEstudiantes() {
    int opcion;

    do {
        cout << "\n================================\n";
        cout << "    GESTION DE ESTUDIANTES\n";
        cout << "================================\n";
        cout << "1. Registrar estudiante\n";
        cout << "2. Listar estudiantes\n";
        cout << "3. Buscar estudiante\n";
        cout << "4. Modificar estudiante\n";
        cout << "5. Eliminar estudiante\n";
        cout << "6. Volver\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                agregarEstudiante();
                break;

            case 2:
                listarEstudiantes();
                break;

            case 3:
                buscarEstudiante();
                break;

            case 4:
                modificarEstudiante();
                break;

            case 5:
                eliminarEstudiante();
                break;

            case 6:
                cout << "Volviendo al menu principal...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
        }

    } while (opcion != 6);
}


