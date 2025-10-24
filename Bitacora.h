#ifndef BITACORA_H
#define BITACORA_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

const int MAX_EVENTOS = 20000;
const int MAX_CAMPOS = 5;

struct TipoEvento {
    string campos[MAX_CAMPOS];  
};

class Bitacora {
private:
    string Campos[MAX_CAMPOS];     
    string Clave[2];               
    TipoEvento Eventos[MAX_EVENTOS]; 
    int numEventos;                
    int capacidad;                 

public:
    Bitacora();
    
    void Crear(string ca[], string c[]);
    void IngresarEvento(TipoEvento e);
    void IngresarEventosPorLote(string nombreArchivo);
    void ConsultarEventos(string fechaInicio, string fechaFin);
    void OrdenarEventos(string nombreArchivo);
    void Limpiar();
    bool Vacia();
    bool Llena();
    void Mostrar();
    
    void MostrarEvento(TipoEvento e);
    string ObtenerClave(TipoEvento e);
};

#endif
