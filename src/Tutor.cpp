#include "Tutor.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>

Tutor::Tutor()
    : Persona("", "", "", ""), telefono(""), especialidad(""), maxHorasSemana(0), activo(true) {}

Tutor::Tutor(string co, string no, string ap, string cor,
             string tel, string esp, int horas, bool act)
    : Persona(co, no, ap, cor), telefono(tel), especialidad(esp), maxHorasSemana(horas), activo(act) {}

string Tutor::getTelefono() {
    return telefono;
}

void Tutor::setTelefono(string nuevoTelefono) {
    telefono = nuevoTelefono;
}

string Tutor::getEspecialidad() {
    return especialidad;
}

void Tutor::setEspecialidad(string nuevaEspecialidad) {
    especialidad = nuevaEspecialidad;
}

int Tutor::getMaxHorasSemana() {
    return maxHorasSemana;
}

void Tutor::setMaxHorasSemana(int nuevasHoras) {
    maxHorasSemana = nuevasHoras;
}

bool Tutor::isActivo() {
    return activo;
}

void Tutor::setActivo(bool nuevoEstado) {
    activo = nuevoEstado;
}

void Tutor::mostrarDatos() {
    string nombreCompleto = getNombres() + " " + getApellidos();
    cout << left
         << setw(10) << getCodigo()
         << setw(22) << nombreCompleto
         << setw(25) << getCorreo()
         << setw(13) << telefono
         << setw(22) << especialidad
         << setw(8)  << maxHorasSemana
         << setw(10) << (activo ? "Activo" : "Inactivo") << "\n";
}

static vector<Tutor> cargarTutoresDesdeArchivo() {
    vector<Tutor> lista;
    ifstream archivo("data/tutores.txt");
    if (!archivo.is_open()) return lista;

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string cod, nom, ape, corr, tel, esp, horasStr, actStr;

        getline(ss, cod, '|');
        getline(ss, nom, '|');
        getline(ss, ape, '|');
        getline(ss, corr, '|');
        getline(ss, tel, '|');
        getline(ss, esp, '|');
        getline(ss, horasStr, '|');
        getline(ss, actStr, '|');

        int horas = 0;
        if (!horasStr.empty()) {
            try { horas = stoi(horasStr); } catch (...) { horas = 0; }
        }
        bool act = (actStr == "1" || actStr == "true" || actStr == "Activo");

        lista.push_back(Tutor(cod, nom, ape, corr, tel, esp, horas, act));
    }
    archivo.close();
    return lista;
}

static void guardarTutoresEnArchivo(vector<Tutor>& lista) {
    ofstream archivo("data/tutores.txt");
    for (size_t i = 0; i < lista.size(); ++i) {
        string cod = lista[i].getCodigo();
        string nom = lista[i].getNombres();
        string ape = lista[i].getApellidos();
        string corr = lista[i].getCorreo();

        archivo << cod << "|"
                << nom << "|"
                << ape << "|"
                << corr << "|"
                << lista[i].getTelefono() << "|"
                << lista[i].getEspecialidad() << "|"
                << lista[i].getMaxHorasSemana() << "|"
                << (lista[i].isActivo() ? "1" : "0") << "\n";
    }
    archivo.close();
}

void Tutor::agregarTutor() {
    string cod, nom, ape, corr, tel, esp;
    int horas;

    cout << "\n--- AGREGAR TUTOR ---\n";
    cout << "Codigo: ";
    cin >> cod;

    vector<Tutor> tutores = cargarTutoresDesdeArchivo();
    for (size_t i = 0; i < tutores.size(); ++i) {
        if (tutores[i].getCodigo() == cod) {
            cout << "Ya existe un tutor con ese codigo.\n";
            return;
        }
    }

    cin.ignore();
    cout << "Nombres: ";
    getline(cin, nom);
    cout << "Apellidos: ";
    getline(cin, ape);
    cout << "Correo: ";
    getline(cin, corr);
    cout << "Telefono: ";
    getline(cin, tel);
    cout << "Especialidad: ";
    getline(cin, esp);
    cout << "Maximo de horas semanales: ";
    cin >> horas;

    tutores.push_back(Tutor(cod, nom, ape, corr, tel, esp, horas, true));
    guardarTutoresEnArchivo(tutores);
    cout << "Tutor registrado correctamente.\n";
}

void Tutor::listarTutores() {
    vector<Tutor> tutores = cargarTutoresDesdeArchivo();
    if (tutores.empty()) {
        cout << "\nNo hay tutores registrados.\n";
        return;
    }

    cout << "\n--- LISTADO DE TUTORES ---\n";
    cout << left
         << setw(10) << "Codigo"
         << setw(22) << "Nombre completo"
         << setw(25) << "Correo"
         << setw(13) << "Telefono"
         << setw(22) << "Especialidad"
         << setw(8)  << "Horas"
         << setw(10) << "Estado" << "\n";
    cout << string(112, '-') << "\n";

    for (size_t i = 0; i < tutores.size(); ++i) {
        tutores[i].mostrarDatos();
    }
}

void Tutor::buscarTutor() {
    string cod;
    cout << "\nIngrese codigo del tutor: ";
    cin >> cod;

    vector<Tutor> tutores = cargarTutoresDesdeArchivo();
    for (size_t i = 0; i < tutores.size(); ++i) {
        if (tutores[i].getCodigo() == cod) {
            cout << "\nTutor encontrado:\n";
            cout << "Codigo: " << tutores[i].getCodigo() << "\n";
            cout << "Nombre: " << tutores[i].getNombres() << " " << tutores[i].getApellidos() << "\n";
            cout << "Correo: " << tutores[i].getCorreo() << "\n";
            cout << "Telefono: " << tutores[i].getTelefono() << "\n";
            cout << "Especialidad: " << tutores[i].getEspecialidad() << "\n";
            cout << "Max. horas semanales: " << tutores[i].getMaxHorasSemana() << "\n";
            cout << "Estado: " << (tutores[i].isActivo() ? "Activo" : "Inactivo") << "\n";
            return;
        }
    }
    cout << "No se encontro ningun tutor con ese codigo.\n";
}

void Tutor::modificarTutor() {
    string cod;
    cout << "\nIngrese codigo del tutor a modificar: ";
    cin >> cod;

    vector<Tutor> tutores = cargarTutoresDesdeArchivo();
    for (size_t i = 0; i < tutores.size(); ++i) {
        if (tutores[i].getCodigo() == cod) {
            string nom, ape, corr, tel, esp;
            int horas;

            cin.ignore();
            cout << "Nuevos nombres (" << tutores[i].getNombres() << "): ";
            getline(cin, nom);
            cout << "Nuevos apellidos (" << tutores[i].getApellidos() << "): ";
            getline(cin, ape);
            cout << "Nuevo correo (" << tutores[i].getCorreo() << "): ";
            getline(cin, corr);
            cout << "Nuevo telefono (" << tutores[i].getTelefono() << "): ";
            getline(cin, tel);
            cout << "Nueva especialidad (" << tutores[i].getEspecialidad() << "): ";
            getline(cin, esp);
            cout << "Nuevas horas semanales (" << tutores[i].getMaxHorasSemana() << "): ";
            cin >> horas;

            if (!nom.empty()) tutores[i].setNombres(nom);
            if (!ape.empty()) tutores[i].setApellidos(ape);
            if (!corr.empty()) tutores[i].setCorreo(corr);
            if (!tel.empty()) tutores[i].setTelefono(tel);
            if (!esp.empty()) tutores[i].setEspecialidad(esp);
            if (horas > 0) tutores[i].setMaxHorasSemana(horas);

            guardarTutoresEnArchivo(tutores);
            cout << "Tutor actualizado correctamente.\n";
            return;
        }
    }
    cout << "No se encontro ningun tutor con ese codigo.\n";
}

void Tutor::eliminarTutor() {
    string cod;
    cout << "\nIngrese codigo del tutor a desactivar: ";
    cin >> cod;

    vector<Tutor> tutores = cargarTutoresDesdeArchivo();
    for (size_t i = 0; i < tutores.size(); ++i) {
        if (tutores[i].getCodigo() == cod) {
            tutores[i].setActivo(false);
            guardarTutoresEnArchivo(tutores);
            cout << "Tutor marcado como inactivo.\n";
            return;
        }
    }
    cout << "No se encontro ningun tutor con ese codigo.\n";
}

void Tutor::menuTutores() {
    int opcion;
    do {
        cout << "\n==============================\n";
        cout << "       SUBMENU DE TUTORES     \n";
        cout << "==============================\n";
        cout << "1. Agregar tutor\n";
        cout << "2. Listar tutores\n";
        cout << "3. Buscar tutor\n";
        cout << "4. Modificar tutor\n";
        cout << "5. Desactivar tutor\n";
        cout << "6. Volver\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: agregarTutor(); break;
            case 2: listarTutores(); break;
            case 3: buscarTutor(); break;
            case 4: modificarTutor(); break;
            case 5: eliminarTutor(); break;
            case 6: break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 6);
}