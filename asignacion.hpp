#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "disco.hpp"
using namespace std;

// calcula cuantos bloques de datos ocupa un archivo segun bytes utiles por bloke
inline int calcular_bloques_datos(int tam_archivo_kb, int bytes_utiles_bloque){
    long long bytes_archivo = (long long)tam_archivo_kb * 1024LL;
    return (int)((bytes_archivo + bytes_utiles_bloque - 1) / bytes_utiles_bloque);
}

// busca bloques seguidos libres usando primer ajuste
inline bool asignar_contigua(Disco& d, int tam_kb, Archivo& salida, string& motivo){
    int bytes_bloque = d.tam_bloque_kb * 1024;
    int necesarios= calcular_bloques_datos(tam_kb, bytes_bloque);

    if (necesarios > d.bloques_libres){
        motivo = "espacio insuficiente en el disco";
        return false;
    }

    int inicio = -1;
    int seguidos= 0;
    for (int i=0; i< d.total_bloques; i++){
        if (d.bloques[i].id_archivo == LIBRE){
            seguidos++;
            if (seguidos == necesarios){
                inicio = i - necesarios + 1;
                break;
            }
        }else{
            seguidos = 0;
        }
    }

    // si abia espacio total pero no junto es fragmentacion externa
    if (inicio == -1){
        motivo = "fragmentacion externa impide asignacion contigua";
        return false;
    }

    Archivo arch;
    arch.id = d.siguiente_id++;
    arch.tam_kb= tam_kb;
    arch.bloque_inicial = inicio;
    arch.cantidad_bloques = necesarios;
    arch.bloque_indice = -1;

    for (int b = inicio; b < inicio + necesarios; b++){
        d.bloques[b].id_archivo = arch.id;
        d.bloques[b].siguiente = FIN_CADENA;
        arch.bloques_datos.push_back(b);
    }

    d.bloques_libres -= necesarios;
    d.creados++;
    d.archivos.push_back(arch);
    salida = arch;
    return true;
}

// en enlazada cada bloke pierde 4 bytes por el puntero al sigiente
inline bool asignar_enlazada(Disco& d, int tam_kb, Archivo& salida, string& motivo){
    int bytes_utiles= (d.tam_bloque_kb * 1024) - TAM_PUNTERO;
    if (bytes_utiles <= 0){
        motivo = "tamano de bloque muy chico para guardar punteros";
        return false;
    }
    int necesarios = calcular_bloques_datos(tam_kb, bytes_utiles);
    if (necesarios > d.bloques_libres){
        motivo= "espacio insuficiente en el disco";
        return false;
    }

    // recorre el disco juntando blokes libres donde sea que esten
    vector<int> elegidos;
    for (int i=0; i < d.total_bloques && (int)elegidos.size() < necesarios; i++){
        if (d.bloques[i].id_archivo == LIBRE){
            elegidos.push_back(i);
        }
    }

    Archivo arch;
    arch.id = d.siguiente_id++;
    arch.tam_kb = tam_kb;
    arch.bloque_inicial= elegidos[0];
    arch.cantidad_bloques = necesarios;
    arch.bloque_indice = -1;

    // enlasa cada bloque con el que sige y el ultimo queda en -1
    for (int k = 0; k < necesarios; k++){
        int actual = elegidos[k];
        d.bloques[actual].id_archivo = arch.id;
        if (k + 1 < necesarios) d.bloques[actual].siguiente = elegidos[k + 1];
        else d.bloques[actual].siguiente= FIN_CADENA;
        arch.bloques_datos.push_back(actual);
    }

    d.bloques_libres -= necesarios;
    d.creados++;
    d.archivos.push_back(arch);
    salida = arch;
    return true;
}

// libera todos los blokes que tenia el archivo y lo saca de la lista
inline bool eliminar_archivo_en_posicion(Disco& d, int pos_vector, Archivo& eliminado){
    if (pos_vector < 0 || pos_vector >= (int)d.archivos.size()) return false;

    Archivo arch = d.archivos[pos_vector];
    if (arch.bloque_indice != -1){
        limpiar_bloque(d.bloques[arch.bloque_indice]);
        d.bloques_libres++;
    }
    for (int b : arch.bloques_datos){
        limpiar_bloque(d.bloques[b]);
        d.bloques_libres++;
    }

    d.archivos.erase(d.archivos.begin() + pos_vector);
    d.eliminados++;
    eliminado = arch;
    return true;
}

inline bool eliminar_archivo_id(Disco& d, int id_buscar, Archivo& eliminado){
    for (int i = 0; i < (int)d.archivos.size(); i++){
        if (d.archivos[i].id == id_buscar){
            return eliminar_archivo_en_posicion(d, i, eliminado);
        }
    }
    return false;
}

inline bool crear_archivo(Disco& d, int tam_kb, Archivo& creado, string& motivo){
    if (d.mecanismo == CONTIGUA){
        return asignar_contigua(d, tam_kb, creado, motivo);
    }
    if (d.mecanismo== ENLAZADA){
        return asignar_enlazada(d, tam_kb, creado, motivo);
    }
    // falta agregar indexada
    motivo = "mecanismo aun no implementado";
    return false;
}

inline void mostrar_cadena_enlazada(const Disco& d, const Archivo& a){
    cout << "cadena archivo " << a.id << ": ";
    int actual = a.bloque_inicial;
    while (actual != FIN_CADENA){
        cout << actual;
        actual = d.bloques[actual].siguiente;
        if (actual != FIN_CADENA) cout << " -> ";
    }
    cout << " -> fin\n";
}

inline void mostrar_archivo(const Archivo& a){
    cout << "archivo " << a.id << " (" << a.tam_kb << " kb), bloques usados: " << a.cantidad_bloques << ", ubicacion: ";
    if (a.bloque_indice != -1){
        cout << "indice en " << a.bloque_indice << ", datos en ";
    }
    for (size_t i = 0; i < a.bloques_datos.size(); i++){
        if (i > 0) cout << " ";
        cout << a.bloques_datos[i];
    }
    cout << "\n";
}
