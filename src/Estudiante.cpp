#include "Estudiante.h"
#include <iostream>
#include <string>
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

