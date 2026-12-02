#pragma once
#include <pthread.h>
#include <iostream>
#include <vector>
#include <string>
using namespace std;

//conestantes del disco
const int LIBRE= -1;
const int FIN_CADENA = -1;
const int TAM_PUNTERO=4; // 4 bytes por puntero a bloke

const int CONTIGUA = 1;
const int ENLAZADA = 2;
const int INDEXADA= 3;


struct Bloque{
    int id_archivo; // -1 si esta libre
    int siguiente; // sigiente bloque en enlazada
    bool es_indice; // para saver si funciona como bloque indice
    vector<int> tabla; // direcciones fisicas cuando es indice
};

struct Archivo {
    int id;
    int tam_kb;
    int bloque_inicial; // primer bloque en contigua o enlazada
    int cantidad_bloques; // total de bloques ocupados
    int bloque_indice; // ubicacion del indice (-1 si no usa)
    vector<int> bloques_datos; // registro de los bloques del archivo
};

struct Disco{
    int tam_disco_mb;
    int tam_bloque_kb;
    int mecanismo;
    int total_bloques;
    int bloques_libres;
    vector<Bloque> bloques;
    vector<Archivo> archivos;
    int siguiente_id;
    int creados;
    int eliminados;
    long long total_accesos;
    int consultas_acceso;
    bool terminado;
    pthread_mutex_t mtx; // proteje todo lo anterior para los hilos
};

inline string nombre_mecanismo(int m){
    if (m == CONTIGUA) return "contigua";
    if (m== ENLAZADA) return "enlazada";
    if (m == INDEXADA) return "indexada";
    return "desconocido";
}
inline void limpiar_bloque(Bloque& b){
    b.id_archivo = LIBRE;
    b.siguiente= FIN_CADENA;
    b.es_indice = false;
    b.tabla.clear();
}

inline void disco_init(Disco& d, int tam_mb, int tam_bloque_kb, int mecanismo){
    d.tam_disco_mb = tam_mb;
    d.tam_bloque_kb= tam_bloque_kb;
    d.mecanismo = mecanismo;
    d.total_bloques = (tam_mb * 1024) / tam_bloque_kb;
    d.bloques_libres = d.total_bloques;

    d.bloques.resize(d.total_bloques);
    for (int i=0; i < d.total_bloques; i++){
        limpiar_bloque(d.bloques[i]);
    }
    d.archivos.clear();
    d.siguiente_id = 1;
    d.creados= 0;
    d.eliminados = 0;
    d.total_accesos = 0;
    d.consultas_acceso = 0;
    d.terminado = false;
    pthread_mutex_init(&d.mtx, nullptr);
}
inline void disco_destruir(Disco& d){
    pthread_mutex_destroy(&d.mtx);
}

// muestra como va el disco en consola
inline void mostrar_resumen_disco(const Disco& d){
    int ocupados = d.total_bloques - d.bloques_libres;
    cout << "disco: " << d.tam_disco_mb << " mb, bloque: " << d.tam_bloque_kb << " kb\n";
    cout << "mecanismo: " << nombre_mecanismo(d.mecanismo) << "\n";
    cout << "bloques totales: " << d.total_bloques << ", libres: " << d.bloques_libres << ", ocupados: " << ocupados << "\n";
    cout << "archivos activos: " << d.archivos.size() << "\n";
}
