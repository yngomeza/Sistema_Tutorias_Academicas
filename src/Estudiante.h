#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H
#include "Persona.h"
#include <iostream>
#include <string>
using namespace std;

class Estudiante : public Persona {
private:
    string carrera;
    int ciclo;

public:
    Estudiante(string co, string no, string ap, string cor, string car, int ci);

    void mostrarDatos() override;

    string getCarrera();
    int getCiclo();

    void setCarrera(string &nuevaCarrera);
    void setCiclo(int nuevoCiclo);

    void agregarEstudiante();
    void listarEstudiantes();
    void buscarEstudiante();
    void modificarEstudiante();
    void eliminarEstudiante();
    void menuEstudiantes();
};

#endif

