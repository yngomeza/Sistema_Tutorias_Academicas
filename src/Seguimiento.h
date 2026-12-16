#ifndef SEGUIMIENTO_H
#define SEGUIMIENTO_H
#include <iostream>
#include <string>
using namespace std;

class Seguimiento{
    private:
        string temaTratado;
        string observaciones;

    public:
        Seguimiento();
        Seguimiento(string tema, string obs);

        void registrar(string tema, string obs);
        void modificar(string tema, string obs);
        void mostrar();

        string getTemaTratado();
        string getObservaciones();

        void setTemaTratado(string nuevoTema);
        void setObservaciones(string nuevaObs);
};
#endif