#include <iostream>
#include "disco.hpp"
#include "parametros.hpp"
#include "asignacion.hpp"
using namespace std;

int main(){
    Parametros params;
    if (!pedir_parametros(params)){
        cerr << "no se pudieron leer los parametros\n";
        return 1;
    }

    Disco disco;
    disco_init(disco, params.tam_disco_mb, params.tam_bloque_kb, params.mecanismo);

    cout << "\nsimulacion inicializada\n";
    mostrar_resumen_disco(disco);
    cout << "rango de archivos: " << params.min_archivo_kb << " kb a " << params.max_archivo_kb << " kb\n";

    // aca faltan los hilos periodicos de creacion, eliminacion y acceso

    disco_destruir(disco);
    return 0;
}
