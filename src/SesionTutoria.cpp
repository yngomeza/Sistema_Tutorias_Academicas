#include "SesionTutoria.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdio>
#include <cerrno>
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


string SesionTutoria::getCodigoSesion(){ return codigoSesion; }

string SesionTutoria::getCodigoEstudiante(){ return codigoEstudiante; }

string SesionTutoria::getCodigoTutor(){ return codigoTutor; }

string SesionTutoria::getFecha(){ return fecha; }

string SesionTutoria::getHora(){ return hora; }

string SesionTutoria::getEstado(){ return estado; }

Seguimiento SesionTutoria::getSeguimiento(){ return seguimiento; }


void SesionTutoria::setFecha(string nuevaFecha){
    modificarDatos(nuevaFecha, hora);
}

void SesionTutoria::setHora(string nuevaHora){
    modificarDatos(fecha, nuevaHora);
}

namespace {
const string ruta = "data/sesiones.txt";

bool existeCodigo(string archivo, string codigo){
    ifstream entrada(archivo);
    string linea;
    while(getline(entrada, linea)){
        if(linea.substr(0, linea.find('|')) == codigo) return true;
    }
    return false;
}

bool cargar(vector<SesionTutoria> &sesiones){
    sesiones.clear();
    errno = 0;
    ifstream archivo(ruta);
    if(!archivo){
        if(errno == ENOENT) return true;
        cout << "No se pudo leer sesiones.txt.\n";
        return false;
    }

    string linea;
    while(getline(archivo, linea)){
        if(!linea.empty() && linea.back() == '\r') linea.pop_back();
        if(linea.empty()) continue;
        stringstream fila(linea);
        string cs, ce, ct, fecha, hora, estado, tema, obs;
        if(!getline(fila, cs, '|') || !getline(fila, ce, '|') ||
           !getline(fila, ct, '|') || !getline(fila, fecha, '|') ||
           !getline(fila, hora, '|') || !getline(fila, estado, '|') ||
           !getline(fila, tema, '|') || !getline(fila, obs) ||
           obs.find('|') != string::npos || cs.empty() || ce.empty() ||
           ct.empty() || fecha.empty() || hora.empty()){
            cout << "Registro incompleto o invalido en sesiones.txt.\n";
            return false;
        }

        SesionTutoria sesion(cs, ce, ct, fecha, hora);
        if(estado == "Realizada" && !tema.empty() && !obs.empty()){
            sesion.registrarSeguimiento(tema, obs);
        }else if(estado == "Cancelada"){
            sesion.cancelar();
        }else if(estado != "Programada"){
            cout << "Estado o seguimiento invalido en " << cs << endl;
            return false;
        }
        sesiones.push_back(sesion);
    }
    if(archivo.bad()) cout << "Error de lectura.\n";
    return !archivo.bad();
}

bool guardar(vector<SesionTutoria> &sesiones){
    const char *temporal = "data/sesiones.tmp";
    const char *respaldo = "data/sesiones.bak";
    if(ifstream(respaldo).good()){
        cout << "Revise el respaldo pendiente sesiones.bak.\n";
        return false;
    }
    ofstream salida(temporal);
    if(!salida) return false;
    for(SesionTutoria &s : sesiones){
        Seguimiento seg = s.getSeguimiento();
        salida << s.getCodigoSesion() << "|" << s.getCodigoEstudiante()
               << "|" << s.getCodigoTutor() << "|" << s.getFecha()
               << "|" << s.getHora() << "|" << s.getEstado() << "|";
        if(s.getEstado() == "Realizada"){
            salida << seg.getTemaTratado() << "|" << seg.getObservaciones();
        }else{
            salida << "-|-";
        }
        salida << '\n';
    }
    salida.close();
    if(!salida) return false;

    bool hayOriginal = rename(ruta.c_str(), respaldo) == 0;
    if(!hayOriginal && errno != ENOENT) return false;
    if(rename(temporal, ruta.c_str()) != 0){
        if(hayOriginal && rename(respaldo, ruta.c_str()) != 0)
            cout << "Recupere los datos desde sesiones.bak.\n";
        return false;
    }
    if(hayOriginal) remove(respaldo);
    return true;
}

int seleccionar(vector<SesionTutoria> &sesiones){
    if(!cargar(sesiones)) return -1;
    string codigo;
    cout << "Codigo de sesion: ";
    cin >> codigo;
    for(int i = 0; i < (int)sesiones.size(); i++){
        if(sesiones[i].getCodigoSesion() == codigo) return i;
    }
    cout << "Sesion no encontrada.\n";
    return -1;
}

bool horarioValido(string f, string h){
    if(f.size() != 10 || f[2] != '/' || f[5] != '/' ||
       h.size() != 5 || h[2] != ':') return false;

    string cifras = f.substr(0,2) + f.substr(3,2) + f.substr(6)
                  + h.substr(0,2) + h.substr(3);
    if(cifras.find_first_not_of("0123456789") != string::npos) return false;

    int dia = stoi(f.substr(0,2));
    int mes = stoi(f.substr(3,2));
    int anio = stoi(f.substr(6));
    if(mes < 1 || mes > 12 || anio == 0) return false;
    int dias[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if(anio % 400 == 0 || (anio % 4 == 0 && anio % 100 != 0)) dias[2] = 29;
    return dia >= 1 && dia <= dias[mes] &&
           stoi(h.substr(0,2)) < 24 && stoi(h.substr(3)) < 60;
}

bool pedirHorario(string &fecha, string &hora){
    cout << "Fecha (DD/MM/AAAA): ";
    cin >> fecha;
    cout << "Hora (HH:MM): ";
    cin >> hora;
    if(!cin || !horarioValido(fecha, hora)){
        cout << "Horario invalido.\n";
        return false;
    }
    return true;
}

void confirmar(vector<SesionTutoria> &sesiones){
    if(guardar(sesiones)) cout << "Cambios guardados.\n";
    else cout << "Error al guardar las sesiones.\n";
}
}

bool SesionTutoria::existeEstudiante(string codEst){
    return existeCodigo("data/estudiantes.txt", codEst);
}

bool SesionTutoria::existeTutor(string codTut){
    return existeCodigo("data/tutores.txt", codTut);
}

bool SesionTutoria::existeSesion(string codSes){
    return existeCodigo(ruta, codSes);
}

void SesionTutoria::programarSesion(){
    vector<SesionTutoria> sesiones;
    if(!cargar(sesiones)) return;
    string cs, ce, ct, f, h;
    cout << "Codigo de sesion: ";
    cin >> cs;
    if(cs.empty() || cs.find('|') != string::npos || existeSesion(cs)){
        cout << "Codigo invalido o duplicado.\n";
        return;
    }
    cout << "Codigo de estudiante: ";
    cin >> ce;
    if(!existeEstudiante(ce)){
        cout << "Estudiante no encontrado.\n";
        return;
    }
    cout << "Codigo de tutor: ";
    cin >> ct;
    if(!existeTutor(ct)){
        cout << "Tutor no encontrado.\n";
        return;
    }
    if(!pedirHorario(f, h)) return;
    sesiones.push_back(SesionTutoria(cs, ce, ct, f, h));
    confirmar(sesiones);
}

void SesionTutoria::listarSesiones(){
    vector<SesionTutoria> sesiones;
    if(!cargar(sesiones)) return;
    if(sesiones.empty()) cout << "No hay sesiones registradas.\n";
    for(SesionTutoria &s : sesiones){
        cout << "------------------------\n";
        s.mostrarInformacion();
    }
}

void SesionTutoria::buscarSesion(){
    vector<SesionTutoria> sesiones;
    int i = seleccionar(sesiones);
    if(i != -1) sesiones[i].mostrarInformacion();
}

void SesionTutoria::modificarSesion(){
    vector<SesionTutoria> sesiones;
    int i = seleccionar(sesiones);
    if(i == -1) return;
    if(sesiones[i].getEstado() != "Programada"){
        cout << "Solo se modifican sesiones programadas.\n";
        return;
    }
    string f, h;
    if(!pedirHorario(f, h)) return;
    sesiones[i].modificarDatos(f, h);
    confirmar(sesiones);
}

void SesionTutoria::cancelarSesion(){
    vector<SesionTutoria> sesiones;
    int i = seleccionar(sesiones);
    if(i == -1) return;
    if(sesiones[i].getEstado() != "Programada"){
        cout << "Solo se cancelan sesiones programadas.\n";
        return;
    }
    sesiones[i].cancelar();
    confirmar(sesiones);
}

void SesionTutoria::registrarSeguimientoSesion(){
    vector<SesionTutoria> sesiones;
    int i = seleccionar(sesiones);
    if(i == -1) return;
    if(sesiones[i].getEstado() == "Cancelada"){
        cout << "Sesion cancelada.\n";
        return;
    }
    if(sesiones[i].getEstado() == "Realizada") sesiones[i].consultarSeguimiento();
    string tema, obs;
    cin.ignore(10000, '\n');
    cout << "Tema tratado: ";
    getline(cin, tema);
    cout << "Observaciones: ";
    getline(cin, obs);
    if(tema.empty() || obs.empty() || tema.find('|') != string::npos ||
       obs.find('|') != string::npos){
        cout << "Seguimiento invalido.\n";
        return;
    }
    sesiones[i].registrarSeguimiento(tema, obs);
    confirmar(sesiones);
}

void SesionTutoria::consultarSeguimientoSesion(){
    vector<SesionTutoria> sesiones;
    int i = seleccionar(sesiones);
    if(i == -1) return;
    sesiones[i].mostrarInformacion();
    sesiones[i].consultarSeguimiento();
}

void SesionTutoria::menuTutorias(){
    string opcion;
    do{
        cout << "\n===== GESTION DE TUTORIAS =====\n"
             << "1. Programar sesion\n2. Listar sesiones\n3. Buscar sesion\n"
             << "4. Modificar sesion\n5. Cancelar sesion\n"
             << "6. Registrar seguimiento\n7. Consultar seguimiento\n"
             << "8. Volver al menu principal\nOpcion: ";
        if(!(cin >> opcion)) return;
        if(opcion == "1") programarSesion();
        else if(opcion == "2") listarSesiones();
        else if(opcion == "3") buscarSesion();
        else if(opcion == "4") modificarSesion();
        else if(opcion == "5") cancelarSesion();
        else if(opcion == "6") registrarSeguimientoSesion();
        else if(opcion == "7") consultarSeguimientoSesion();
        else if(opcion != "8") cout << "Opcion invalida.\n";
    }while(opcion != "8");
}
