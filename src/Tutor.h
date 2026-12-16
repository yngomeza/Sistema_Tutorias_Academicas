#ifndef TUTOR_H
#define TUTOR_H

#include "Persona.h"
#include <string>
#include <iostream>

using namespace std;

class Tutor : public Persona {
private:
    string telefono;
    string especialidad;
    int maxHorasSemana;
    bool activo;

public:
    Tutor();

    Tutor(string co, string no, string ap, string cor,
          string tel, string esp, int horas, bool act);

    string getTelefono();
    void setTelefono(string nuevoTelefono);

    string getEspecialidad();
    void setEspecialidad(string nuevaEspecialidad);

    int getMaxHorasSemana();
    void setMaxHorasSemana(int nuevasHoras);

    bool isActivo();
    void setActivo(bool nuevoEstado);

    void mostrarDatos() override;

    void agregarTutor();
    void listarTutores();
    void buscarTutor();
    void modificarTutor();
    void eliminarTutor();
    void menuTutores();
};

#endif
