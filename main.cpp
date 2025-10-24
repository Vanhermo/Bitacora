#include "Bitacora.h"
#include <iostream>
using namespace std;

int main() {
    cout << "=== SISTEMA DE BITACORA ===" << endl;
    
    Bitacora bitacora;
    int opcion;
    
    // Inicializar la bitácora con campos y clave
    string campos[5] = {"Mes", "Dia", "Hora", "IP", "Razon"};
    string clave[2] = {"Mes", "Dia"};
    bitacora.Crear(campos, clave);
    
    do {
        cout << "\n1. Ingresar Evento Manual" << endl;
        cout << "2. Cargar Eventos desde Archivo" << endl;
        cout << "3. Consultar Eventos por Fecha" << endl;
        cout << "4. Ordenar Eventos" << endl;
        cout << "5. Mostrar Todos los Eventos" << endl;
        cout << "6. Limpiar Bitacora" << endl;
        cout << "7. Verificar si esta Vacia" << endl;
        cout << "8. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();
        
        switch(opcion) {
            case 1: {
                TipoEvento evento;
                string mes, dia, hora, ip, razon;
                
                cout << "Mes: ";
                getline(cin, mes);
                cout << "Dia: ";
                getline(cin, dia);
                cout << "Hora: ";
                getline(cin, hora);
                cout << "IP: ";
                getline(cin, ip);
                cout << "Razon: ";
                getline(cin, razon);
                
                evento.campos[0] = mes;
                evento.campos[1] = dia;
                evento.campos[2] = hora;
                evento.campos[3] = ip;
                evento.campos[4] = razon;
                
                bitacora.IngresarEvento(evento);
                break;
            }
            case 2: {
                string nombreArchivo;
                cout << "Nombre del archivo: ";
                getline(cin, nombreArchivo);
                bitacora.IngresarEventosPorLote(nombreArchivo);
                break;
            }
            case 3: {
                string fechaInicio, fechaFin;
                cout << "Fecha inicio (ej: Aug 1): ";
                getline(cin, fechaInicio);
                cout << "Fecha fin (ej: Aug 5): ";
                getline(cin, fechaFin);
                
                bitacora.ConsultarEventos(fechaInicio, fechaFin);
                break;
            }
            case 4: {
                string nombreArchivo;
                cout << "Nombre del archivo de salida: ";
                getline(cin, nombreArchivo);
                bitacora.OrdenarEventos(nombreArchivo);
                break;
            }
            case 5:
                bitacora.Mostrar();
                break;
            case 6:
                bitacora.Limpiar();
                break;
            case 7:
                if (bitacora.Vacia()) {
                    cout << "La bitacora esta VACIA" << endl;
                } else {
                    cout << "La bitacora NO esta vacia" << endl;
                }
                break;
            case 8:
                cout << "Hasta luego!" << endl;
                break;
            default:
                cout << "Opcion invalida!" << endl;
        }
    } while (opcion != 8);
    
    return 0;
}
