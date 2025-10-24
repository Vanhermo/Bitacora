#include "Bitacora.h"

// Constructor
// Complejidad: O(1)
Bitacora::Bitacora() {
    numEventos = 0;
    capacidad = MAX_EVENTOS;
}

// Crear bitácora con campos y clave
// Complejidad: O(1)
void Bitacora::Crear(string ca[], string c[]) {
    for (int i = 0; i < MAX_CAMPOS; i++) {
        Campos[i] = ca[i];
    }
    
    for (int i = 0; i < 2; i++) {
        Clave[i] = c[i];
    }
    
    numEventos = 0;
}

// Ingresar un evento
// Complejidad: O(1)
void Bitacora::IngresarEvento(TipoEvento e) {
    if (Llena()) {
        cout << "Error: La bitacora esta llena!" << endl;
        return;
    }
    
    Eventos[numEventos] = e;
    numEventos++;
    cout << "Evento agregado exitosamente!" << endl;
}

// Cargar eventos desde archivo
// Complejidad: O(n) donde n es el número de líneas en el archivo
void Bitacora::IngresarEventosPorLote(string nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
        return;
    }

    string linea;
    int eventosCargados = 0;
    
    while (getline(archivo, linea) && !Llena()) {
        stringstream ss(linea);
        TipoEvento e;
        
        // Leer los 5 campos
        ss >> e.campos[0] >> e.campos[1] >> e.campos[2] >> e.campos[3];
        getline(ss, e.campos[4]);
        e.campos[4] = e.campos[4].substr(1); // Quitar el espacio inicial
        
        Eventos[numEventos] = e;
        numEventos++;
        eventosCargados++;
    }
    
    archivo.close();
    cout << "Se cargaron " << eventosCargados << " eventos desde " << nombreArchivo << endl;
}

// Consultar eventos por rango de fechas
// Complejidad: O(n) donde n es el número de eventos en la bitácora
void Bitacora::ConsultarEventos(string fechaInicio, string fechaFin) {
    cout << "\n=== EVENTOS ENCONTRADOS ===" << endl;
    int encontrados = 0;
    
    for (int i = 0; i < numEventos; i++) {
        string clave = ObtenerClave(Eventos[i]);
        if (clave >= fechaInicio && clave <= fechaFin) {
            MostrarEvento(Eventos[i]);
            encontrados++;
        }
    }
    
    cout << "Total encontrados: " << encontrados << endl;
}

// Ordenar eventos y guardar en archivo
// Complejidad: O(n²) ordenamiento burbuja
void Bitacora::OrdenarEventos(string nombreArchivo) {
    for (int i = 0; i < numEventos - 1; i++) {
        for (int j = 0; j < numEventos - i - 1; j++) {
            string clave1 = ObtenerClave(Eventos[j]);
            string clave2 = ObtenerClave(Eventos[j + 1]);
            
            if (clave1 > clave2) {
                TipoEvento temp = Eventos[j];
                Eventos[j] = Eventos[j + 1];
                Eventos[j + 1] = temp;
            }
        }
    }
    
    // Guardar en archivo
    ofstream salida(nombreArchivo);
    for (int i = 0; i < numEventos; i++) {
        for (int j = 0; j < MAX_CAMPOS; j++) {
            salida << Eventos[i].campos[j];
            if (j < MAX_CAMPOS - 1) salida << " ";
        }
        salida << endl;
    }
    salida.close();
    
    cout << "Eventos ordenados y guardados en " << nombreArchivo << endl;
}

// Limpiar bitácora
// Complejidad: O(1)
void Bitacora::Limpiar() {
    numEventos = 0;
    cout << "Bitacora limpiada!" << endl;
}

// Verificar si está vacía
// Complejidad: O(1)
bool Bitacora::Vacia() {
    return numEventos == 0;
}

// Verificar si está llena
// Complejidad: O(1)
bool Bitacora::Llena() {
    return numEventos >= capacidad;
}

// Mostrar todos los eventos
// Complejidad: O(n) donde n es el número de eventos en la bitácora
void Bitacora::Mostrar() {
    cout << "\n=== TODOS LOS EVENTOS ===" << endl;
    if (Vacia()) {
        cout << "La bitacora esta vacia." << endl;
        return;
    }
    
    for (int i = 0; i < numEventos; i++) {
        cout << (i + 1) << ". ";
        MostrarEvento(Eventos[i]);
    }
}

// Mostrar un evento individual
// Complejidad: O(1)
void Bitacora::MostrarEvento(TipoEvento e) {
    for (int i = 0; i < MAX_CAMPOS; i++) {
        cout << e.campos[i] << " ";
    }
    cout << endl;
}

// Obtener clave de un evento (Mes + Día)
// Complejidad: O(1)
string Bitacora::ObtenerClave(TipoEvento e) {
    return e.campos[0] + " " + e.campos[1];
}
