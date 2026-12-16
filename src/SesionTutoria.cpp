#include "SesionTutoria.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

bool reemplazarArchivo();

SesionTutoria::SesionTutoria()
    : codigoSesion(""), codigoEstudiante(""), codigoTutor(""),
      fecha(""), hora(""), estado("Programada"){
}

SesionTutoria::SesionTutoria(string cs, string ce, string ct,
                             string f, string h)
    : codigoSesion(cs), codigoEstudiante(ce), codigoTutor(ct),
      fecha(f), hora(h), estado("Programada"){
}

void SesionTutoria::modificarDatos(string f, string h){
    if(estado == "Programada"){
        fecha = f;
        hora = h;
    }else{
        cout << "No se puede modificar esta sesion." << endl;
	}
}

void SesionTutoria::cancelar(){
    if(estado == "Programada"){
        estado = "Cancelada";
    }else{
        cout << "No se puede cancelar esta sesion." << endl;
    }
}

void SesionTutoria::mostrarInformacion(){
    cout << "Codigo de sesion: " << codigoSesion << endl;
    cout << "Codigo de estudiante: " << codigoEstudiante << endl;
    cout << "Codigo de tutor: " << codigoTutor << endl;
    cout << "Fecha: " << fecha << endl;
    cout << "Hora: " << hora << endl;
    cout << "Estado: " << estado << endl;
}

void SesionTutoria::registrarSeguimiento(string tema, string obs){
    if(estado == "Cancelada"){
        cout << "La sesion esta cancelada." << endl;
        return;
    }

    if(tema.empty() || obs.empty()){
        cout << "Complete el tema y las observaciones." << endl;
        return;
    }

    if(estado == "Programada"){
        seguimiento.registrar(tema, obs);
        estado = "Realizada";
    }else{
        seguimiento.modificar(tema, obs);
    }
}

void SesionTutoria::consultarSeguimiento(){
    seguimiento.mostrar();
}


string SesionTutoria::getCodigoSesion(){
    return codigoSesion;
}

string SesionTutoria::getCodigoEstudiante(){
    return codigoEstudiante;
}

string SesionTutoria::getCodigoTutor(){
    return codigoTutor;
}

string SesionTutoria::getFecha(){
    return fecha;
}

string SesionTutoria::getHora(){
    return hora;
}

string SesionTutoria::getEstado(){
    return estado;
}

Seguimiento SesionTutoria::getSeguimiento(){
    return seguimiento;
}


void SesionTutoria::setFecha(string nuevaFecha){
    modificarDatos(nuevaFecha, hora);
}

void SesionTutoria::setHora(string nuevaHora){
    modificarDatos(fecha, nuevaHora);
}

bool SesionTutoria::existeEstudiante(string codEst){
    ifstream archivo("data/estudiantes.txt");
    string linea, codigo;

    while(getline(archivo, linea)){
        stringstream ss(linea);
        getline(ss, codigo, '|');

        if(codigo == codEst){
            return true;
        }
    }
    return false;
}

bool SesionTutoria::existeTutor(string codTut){
    ifstream archivo("data/tutores.txt");
    string linea, codigo;

    while(getline(archivo, linea)){
        stringstream ss(linea);
        getline(ss, codigo, '|');

        if(codigo == codTut){
            return true;
        }
    }

    return false;
}

bool SesionTutoria::existeSesion(string codSes){
    ifstream archivo("data/sesiones.txt");
    string linea, codigo;

    while(getline(archivo, linea)){
        stringstream ss(linea);
        getline(ss, codigo, '|');

        if(codigo == codSes){
            return true;
        }
    }

    return false;
}

void SesionTutoria::programarSesion(){
    string codSes, codEst, codTut, f, h;

    cout << "\n===== PROGRAMAR SESION =====" << endl;

    cout << "Ingrese codigo de sesion: ";
    cin >> codSes;

    if(existeSesion(codSes)){
        cout << "El codigo de sesion ya existe." << endl;
        return;
    }

    cout << "Ingrese codigo de estudiante: ";
    cin >> codEst;

    if(!existeEstudiante(codEst)){
        cout << "El estudiante no existe." << endl;
        return;
    }

    cout << "Ingrese codigo de tutor: ";
    cin >> codTut;

    if(!existeTutor(codTut)){
        cout << "El tutor no existe." << endl;
        return;
    }

    cout << "Ingrese fecha (DD/MM/AAAA): ";
    cin >> f;

    cout << "Ingrese hora (HH:MM): ";
    cin >> h;

    if(codSes.find('|') != string::npos ||
       f.find('|') != string::npos ||
       h.find('|') != string::npos){
        cout << "Los datos contienen caracteres invalidos." << endl;
        return;
    }

    SesionTutoria sesion(codSes, codEst, codTut, f, h);

    ofstream archivo("data/sesiones.txt", ios::app);

    if(!archivo.is_open()){
        cout << "Error al abrir el archivo." << endl;
        return;
    }

    archivo << sesion.getCodigoSesion() << "|"
            << sesion.getCodigoEstudiante() << "|"
            << sesion.getCodigoTutor() << "|"
            << sesion.getFecha() << "|"
            << sesion.getHora() << "|"
            << sesion.getEstado() << "|"
            << "-|-" << endl;

    archivo.close();

    if(!archivo){
        cout << "Error al guardar la sesion." << endl;
        return;
    }

    cout << "Sesion programada correctamente." << endl;
}

void SesionTutoria::listarSesiones(){
    ifstream archivo("data/sesiones.txt");
    string linea;
    string codSes, codEst, codTut, f, h, est, tema, obs;
    bool encontrado = false;

    cout << "\n===== LISTA DE SESIONES =====" << endl;

    if(!archivo.is_open()){
        cout << "No se pudo abrir el archivo." << endl;
        return;
    }

    while(getline(archivo, linea)){
        if(linea.empty()){
            continue;
        }

        stringstream ss(linea);

        getline(ss, codSes, '|');
        getline(ss, codEst, '|');
        getline(ss, codTut, '|');
        getline(ss, f, '|');
        getline(ss, h, '|');
        getline(ss, est, '|');
        getline(ss, tema, '|');
        getline(ss, obs);

        cout << "----------------------------" << endl;
        cout << "Codigo de sesion: " << codSes << endl;
        cout << "Codigo de estudiante: " << codEst << endl;
        cout << "Codigo de tutor: " << codTut << endl;
        cout << "Fecha: " << f << endl;
        cout << "Hora: " << h << endl;
        cout << "Estado: " << est << endl;

        encontrado = true;
    }

    if(!encontrado){
        cout << "No hay sesiones registradas." << endl;
    }

    archivo.close();
}

void SesionTutoria::buscarSesion(){
    ifstream archivo("data/sesiones.txt");
    string linea, buscar;
    string codSes, codEst, codTut, f, h, est, tema, obs;
    bool encontrado = false;

    cout << "\n===== BUSCAR SESION =====" << endl;

    if(!archivo.is_open()){
        cout << "No se pudo abrir el archivo." << endl;
        return;
    }

    cout << "Ingrese codigo de sesion: ";
    cin >> buscar;

    while(getline(archivo, linea)){
        stringstream ss(linea);

        getline(ss, codSes, '|');
        getline(ss, codEst, '|');
        getline(ss, codTut, '|');
        getline(ss, f, '|');
        getline(ss, h, '|');
        getline(ss, est, '|');
        getline(ss, tema, '|');
        getline(ss, obs);

        if(codSes == buscar){
            cout << "Codigo de sesion: " << codSes << endl;
            cout << "Codigo de estudiante: " << codEst << endl;
            cout << "Codigo de tutor: " << codTut << endl;
            cout << "Fecha: " << f << endl;
            cout << "Hora: " << h << endl;
            cout << "Estado: " << est << endl;

            encontrado = true;
            break;
        }
    }

    if(!encontrado){
        cout << "Sesion no encontrada." << endl;
    }

    archivo.close();
}

void SesionTutoria::modificarSesion(){
    ifstream archivo("data/sesiones.txt");
    ofstream temporal("data/temporal.txt");

    string linea, buscar;
    string codSes, codEst, codTut, f, h, est, tema, obs;
    bool encontrado = false;
    bool modificado = false;

    cout << "\n===== MODIFICAR SESION =====" << endl;

    if(!archivo.is_open() || !temporal.is_open()){
        cout << "Error al abrir los archivos." << endl;
        return;
    }

    cout << "Ingrese codigo de sesion: ";
    cin >> buscar;

    while(getline(archivo, linea)){
        stringstream ss(linea);

        getline(ss, codSes, '|');
        getline(ss, codEst, '|');
        getline(ss, codTut, '|');
        getline(ss, f, '|');
        getline(ss, h, '|');
        getline(ss, est, '|');
        getline(ss, tema, '|');
        getline(ss, obs);

        if(codSes == buscar){
            encontrado = true;

            if(est == "Programada"){
                cout << "Ingrese nueva fecha (DD/MM/AAAA): ";
                cin >> f;

                cout << "Ingrese nueva hora (HH:MM): ";
                cin >> h;

                if(!cin || f.find('|') != string::npos ||
                   h.find('|') != string::npos){
                    cout << "Datos invalidos." << endl;
                    archivo.close();
                    temporal.close();
                    remove("data/temporal.txt");
                    return;
                }

                temporal << codSes << "|" << codEst << "|"
                         << codTut << "|" << f << "|"
                         << h << "|" << est << "|"
                         << tema << "|" << obs << endl;

                modificado = true;
            }else{
                cout << "No se puede modificar esta sesion." << endl;
                temporal << linea << endl;
            }
        }else{
            temporal << linea << endl;
        }
    }

    bool errorLectura = archivo.bad();

    archivo.close();
    temporal.close();

    if(errorLectura || !temporal){
        cout << "Error al procesar los archivos." << endl;
        remove("data/temporal.txt");
        return;
    }

    if(!encontrado){
        cout << "Sesion no encontrada." << endl;
    }

    if(modificado){
        if(reemplazarArchivo()){
            cout << "Sesion modificada correctamente." << endl;
        }
    }else{
        remove("data/temporal.txt");
    }
}

void SesionTutoria::cancelarSesion(){
    ifstream archivo("data/sesiones.txt");
    ofstream temporal("data/temporal.txt");

    string linea, buscar;
    string codSes, codEst, codTut, f, h, est, tema, obs;
    bool encontrado = false;
    bool cancelado = false;

    cout << "\n===== CANCELAR SESION =====" << endl;

    if(!archivo.is_open() || !temporal.is_open()){
        cout << "Error al abrir los archivos." << endl;
        return;
    }

    cout << "Ingrese codigo de sesion: ";
    cin >> buscar;

    while(getline(archivo, linea)){
        stringstream ss(linea);

        getline(ss, codSes, '|');
        getline(ss, codEst, '|');
        getline(ss, codTut, '|');
        getline(ss, f, '|');
        getline(ss, h, '|');
        getline(ss, est, '|');
        getline(ss, tema, '|');
        getline(ss, obs);

        if(codSes == buscar){
            encontrado = true;

            if(est == "Programada"){
                est = "Cancelada";

                temporal << codSes << "|" << codEst << "|"
                         << codTut << "|" << f << "|"
                         << h << "|" << est << "|"
                         << tema << "|" << obs << endl;

                cancelado = true;
            }else{
                cout << "No se puede cancelar esta sesion." << endl;
                temporal << linea << endl;
            }
        }else{
            temporal << linea << endl;
        }
    }

    bool errorLectura = archivo.bad();

    archivo.close();
    temporal.close();

    if(errorLectura || !temporal){
        cout << "Error al procesar los archivos." << endl;
        remove("data/temporal.txt");
        return;
    }

    if(!encontrado){
        cout << "Sesion no encontrada." << endl;
    }

    if(cancelado){
        if(reemplazarArchivo()){
            cout << "Sesion cancelada correctamente." << endl;
        }
    }else{
        remove("data/temporal.txt");
    }
}
bool reemplazarArchivo(){
    if(rename("data/sesiones.txt", "data/respaldo.txt") != 0){
        cout << "Error al crear el respaldo." << endl;
        return false;
    }

    if(rename("data/temporal.txt", "data/sesiones.txt") != 0){
        cout << "Error al actualizar el archivo." << endl;

        if(rename("data/respaldo.txt", "data/sesiones.txt") != 0){
            cout << "Los datos originales estan en respaldo.txt."
                 << endl;
        }

        return false;
    }

    remove("data/respaldo.txt");
    return true;
}

void SesionTutoria::registrarSeguimientoSesion(){
    ifstream archivo("data/sesiones.txt");
    ofstream temporal("data/temporal.txt");

    string linea, buscar;
    string codSes, codEst, codTut, f, h, est, tema, obs;
    bool encontrado = false;
    bool registrado = false;

    cout << "\n===== REGISTRAR SEGUIMIENTO =====" << endl;

    if(!archivo.is_open() || !temporal.is_open()){
        cout << "Error al abrir los archivos." << endl;
        return;
    }

    cout << "Ingrese codigo de sesion: ";
    cin >> buscar;

    while(getline(archivo, linea)){
        stringstream ss(linea);

        getline(ss, codSes, '|');
        getline(ss, codEst, '|');
        getline(ss, codTut, '|');
        getline(ss, f, '|');
        getline(ss, h, '|');
        getline(ss, est, '|');
        getline(ss, tema, '|');
        getline(ss, obs);

        if(codSes == buscar){
            encontrado = true;

            if(est == "Cancelada"){
                cout << "La sesion esta cancelada." << endl;
                temporal << linea << endl;
            }else{
                if(est == "Realizada"){
                    cout << "Tema actual: " << tema << endl;
                    cout << "Observaciones actuales: " << obs << endl;
                }

                cout << "Ingrese tema tratado: ";
                getline(cin >> ws, tema);

                cout << "Ingrese observaciones: ";
                getline(cin, obs);

                if(tema.empty() || obs.empty() ||
                   tema.find('|') != string::npos ||
                   obs.find('|') != string::npos){

                    cout << "Datos invalidos." << endl;
                    archivo.close();
                    temporal.close();
                    remove("data/temporal.txt");
                    return;
                }

                SesionTutoria sesion(codSes, codEst, codTut, f, h);
                sesion.registrarSeguimiento(tema, obs);

                Seguimiento seg = sesion.getSeguimiento();

                temporal << codSes << "|" << codEst << "|"
                         << codTut << "|" << f << "|"
                         << h << "|" << sesion.getEstado() << "|"
                         << seg.getTemaTratado() << "|"
                         << seg.getObservaciones() << endl;

                registrado = true;
            }
        }else{
            temporal << linea << endl;
        }
    }

    bool errorLectura = archivo.bad();

    archivo.close();
    temporal.close();

    if(errorLectura || !temporal){
        cout << "Error al procesar los archivos." << endl;
        remove("data/temporal.txt");
        return;
    }

    if(!encontrado){
        cout << "Sesion no encontrada." << endl;
    }

    if(registrado){
        if(reemplazarArchivo()){
            cout << "Seguimiento registrado correctamente." << endl;
        }
    }else{
        remove("data/temporal.txt");
    }
}

void SesionTutoria::consultarSeguimientoSesion(){
    ifstream archivo("data/sesiones.txt");

    string linea, buscar;
    string codSes, codEst, codTut, f, h, est, tema, obs;
    bool encontrado = false;

    cout << "\n===== CONSULTAR SEGUIMIENTO =====" << endl;

    if(!archivo.is_open()){
        cout << "No se pudo abrir el archivo." << endl;
        return;
    }

    cout << "Ingrese codigo de sesion: ";
    cin >> buscar;

    while(getline(archivo, linea)){
        stringstream ss(linea);

        getline(ss, codSes, '|');
        getline(ss, codEst, '|');
        getline(ss, codTut, '|');
        getline(ss, f, '|');
        getline(ss, h, '|');
        getline(ss, est, '|');
        getline(ss, tema, '|');
        getline(ss, obs);

        if(codSes == buscar){
            encontrado = true;

            cout << "Codigo de sesion: " << codSes << endl;
            cout << "Codigo de estudiante: " << codEst << endl;
            cout << "Codigo de tutor: " << codTut << endl;
            cout << "Fecha: " << f << endl;
            cout << "Hora: " << h << endl;
            cout << "Estado: " << est << endl;

            if(est == "Realizada"){
                Seguimiento seg(tema, obs);
                seg.mostrar();
            }else{
                cout << "No hay seguimiento registrado." << endl;
            }

            break;
        }
    }

    if(!encontrado){
        cout << "Sesion no encontrada." << endl;
    }

    archivo.close();
}

void SesionTutoria::menuTutorias(){
    int opcion;

    do{
        cout << "\n==================================" << endl;
        cout << "       GESTION DE TUTORIAS" << endl;
        cout << "==================================" << endl;
        cout << "1. Programar sesion" << endl;
        cout << "2. Listar sesiones" << endl;
        cout << "3. Buscar sesion" << endl;
        cout << "4. Modificar sesion" << endl;
        cout << "5. Cancelar sesion" << endl;
        cout << "6. Registrar seguimiento" << endl;
        cout << "7. Consultar seguimiento" << endl;
        cout << "8. Volver al menu principal" << endl;
        cout << "Seleccione una opcion: ";

        if(!(cin >> opcion)){
            if(cin.eof()){
                return;
            }

            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ingrese un numero valido." << endl;
            opcion = 0;
            continue;
        }

        switch(opcion){
            case 1:
                programarSesion();
                break;

            case 2:
                listarSesiones();
                break;

            case 3:
                buscarSesion();
                break;

            case 4:
                modificarSesion();
                break;

            case 5:
                cancelarSesion();
                break;

            case 6:
                registrarSeguimientoSesion();
                break;

            case 7:
                consultarSeguimientoSesion();
                break;

            case 8:
                cout << "Volviendo al menu principal..." << endl;
                break;

            default:
                cout << "Opcion invalida." << endl;
        }

    }while(opcion != 8);
}