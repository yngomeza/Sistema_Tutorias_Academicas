#include "SesionTutoria.h"
#include <iostream>
#include <string>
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
        cout << "No se puede modificar esta sesion." << end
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

// Getters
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

// Setters
void SesionTutoria::setFecha(string nuevaFecha){
    modificarDatos(nuevaFecha, hora);
}

void SesionTutoria::setHora(string nuevaHora){
    modificarDatos(fecha, nuevaHora);
}