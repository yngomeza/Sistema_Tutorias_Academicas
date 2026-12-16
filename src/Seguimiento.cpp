#include "Seguimiento.h"
#include <iostream>
#include <string>
using namespace std;

Seguimiento::Seguimiento(){
    temaTratado = "";
    observaciones = "";
}

Seguimiento::Seguimiento(string tema, string obs){
    temaTratado = tema;
    observaciones = obs;
}

void Seguimiento::registrar(string tema, string obs){
    temaTratado = tema;
    observaciones = obs;
}

void Seguimiento::modificar(string tema, string obs){
    temaTratado = tema;
    observaciones = obs;
}

void Seguimiento::mostrar(){
    if(temaTratado.empty() && observaciones.empty()){
        cout << "No hay seguimiento registrado." << endl;
    }else{
        cout << "Tema tratado: " << temaTratado << endl;
        cout << "Observaciones: " << observaciones << endl;
    }
}

string Seguimiento::getTemaTratado(){
    return temaTratado;
}

string Seguimiento::getObservaciones(){
    return observaciones;
}

void Seguimiento::setTemaTratado(string nuevoTema){
    temaTratado = nuevoTema;
}

void Seguimiento::setObservaciones(string nuevaObs){
    observaciones = nuevaObs;
}