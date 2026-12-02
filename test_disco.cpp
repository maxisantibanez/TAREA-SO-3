#include <iostream>
#include "disco.hpp"
#include "asignacion.hpp"
using namespace std;

int main(){
    cout << "prueba contigua\n";
    Disco d;
    // 1 mb con bloques de 128 kb da 8 bloques en total
    disco_init(d, 1, 128, CONTIGUA);
    mostrar_resumen_disco(d);

    Archivo a1, a2, a3, borrado;
    string motivo;

    if (crear_archivo(d, 256, a1, motivo)) mostrar_archivo(a1); // ocupa 0 1
    if (crear_archivo(d, 384, a2, motivo)) mostrar_archivo(a2); // ocupa 2 3 4
    if (crear_archivo(d, 256, a3, motivo)) mostrar_archivo(a3); // ocupa 5 6

    cout << "eliminando archivo " << a2.id << "\n";
    eliminar_archivo_id(d, a2.id, borrado);

    // quedan 4 bloques libres (2,3,4 y 7) pero no seguidos
    Archivo a4;
    if (!crear_archivo(d, 512, a4, motivo)){
        cout << "fallo esperado al pedir 512 kb: " << motivo << "\n";
    }
    disco_destruir(d);

    cout << "\nprueba enlazada\n";
    Disco d2;
    disco_init(d2, 1, 128, ENLAZADA);

    Archivo e1, e2, e3, e4;
    // 256 kb exactos ahora ocupa 3 bloques por los 4 bytes del puntero
    if (crear_archivo(d2, 256, e1, motivo)) mostrar_cadena_enlazada(d2, e1); // 0 -> 1 -> 2
    if (crear_archivo(d2, 200, e2, motivo)) mostrar_cadena_enlazada(d2, e2); // 3 -> 4
    if (crear_archivo(d2, 200, e3, motivo)) mostrar_cadena_enlazada(d2, e3); // 5 -> 6

    cout << "eliminando archivo " << e2.id << "\n";
    eliminar_archivo_id(d2, e2.id, borrado);

    // pide 3 bloques y junta los libres saltando 5 y 6 (3 -> 4 -> 7)
    if (crear_archivo(d2, 300, e4, motivo)) mostrar_cadena_enlazada(d2, e4);
    mostrar_resumen_disco(d2);
    disco_destruir(d2);
}
