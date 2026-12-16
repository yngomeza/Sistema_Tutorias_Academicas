#include "SesionTutoria.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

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