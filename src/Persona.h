#ifndef PERSONA_H
#define PERSONA_H
#include <iostream>
#include <string>
using namespace std;

class Persona{
	protected:
		string codigo;
		string nombres;
		string apellidos;
		string correo;
		
	public:
		Persona(string co, string no, string ap, string cor);
		virtual void mostrarDatos() = 0;
		bool operator==(Persona& otra);
		string getCodigo();
		string getNombres();
		string getApellidos();
		string getCorreo();
		void setCodigo(string &nuevoCodigo);
		void setNombres(string &nuevoNombres);
		void setApellidos(string &nuevoApellidos);
		void setCorreo(string &nuevoCorreo);
};
#endif
