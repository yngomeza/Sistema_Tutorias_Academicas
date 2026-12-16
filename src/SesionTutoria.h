#ifndef SESIONTUTORIA_H
#define SESIONTUTORIA_H

#include <iostream>
#include <string>
#include "Seguimiento.h"

using namespace std;

class SesionTutoria{
    private:
        string codigoSesion;
        string codigoEstudiante;
        string codigoTutor;
        string fecha;
        string hora;
        string estado;
        Seguimiento seguimiento;

    public:
        SesionTutoria();
        SesionTutoria(string cs, string ce, string ct,
                      string f, string h);

        void modificarDatos(string f, string h);
        void cancelar();
        void mostrarInformacion();
        void registrarSeguimiento(string tema, string obs);
        void consultarSeguimiento();

        string getCodigoSesion();
        string getCodigoEstudiante();
        string getCodigoTutor();
        string getFecha();
        string getHora();
        string getEstado();
        Seguimiento getSeguimiento();

        void setFecha(string nuevaFecha);
        void setHora(string nuevaHora);
        
		void programarSesion();
		void listarSesiones();
		void buscarSesion();
		void modificarSesion();
		void cancelarSesion();

		void registrarSeguimientoSesion();
		void consultarSeguimientoSesion();

		bool existeEstudiante(string codEst);
		bool existeTutor(string codTut);
		bool existeSesion(string codSes);

		void menuTutorias();
};

#endif