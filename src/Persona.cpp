#include "Persona.h"
#include <iostream>
#include <string>
using namespace std;

Persona::Persona(string co, string no, string ap, string cor)
    : codigo(co), nombres(no), apellidos(ap), correo(cor) {
}

bool Persona::operator==(Persona& otra) {
    return codigo == otra.codigo;
}

string Persona::getCodigo() {
    return codigo;
}

string Persona::getNombres() {
    return nombres;
}

string Persona::getApellidos() {
    return apellidos;
}

string Persona::getCorreo() {
    return correo;
}

void Persona::setCodigo(string &nuevoCodigo) {
    codigo = nuevoCodigo;
}

void Persona::setNombres(string &nuevoNombres) {
    nombres = nuevoNombres;
}

void Persona::setApellidos(string &nuevosApellidos) {
    apellidos = nuevosApellidos;
}

void Persona::setCorreo(string &nuevoCorreo) {
    correo = nuevoCorreo;
}
