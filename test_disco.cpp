#include <iostream>
#include "disco.hpp"
#include "asignacion.hpp"
using namespace std;

int main(){
    Disco d;
    // 1 mb con bloques de 128 kb da 8 bloques en total
    disco_init(d, 1, 128, CONTIGUA);
    mostrar_resumen_disco(d);

    Archivo a1, a2, a3, borrado;
    string motivo;

    if (crear_archivo(d, 256, a1, motivo)) mostrar_archivo(a1); // ocupa 0 1
    if (crear_archivo(d, 384, a2, motivo)) mostrar_archivo(a2); // ocupa 2 3 4
    if (crear_archivo(d, 256, a3, motivo)) mostrar_archivo(a3); // ocupa 5 6

    cout << "\neliminando archivo " << a2.id << "\n";
    eliminar_archivo_id(d, a2.id, borrado);
    mostrar_resumen_disco(d);

    // quedan 4 bloques libres en total (2,3,4 y 7) pero ninguno de 4 seguidos
    Archivo a4;
    if (!crear_archivo(d, 512, a4, motivo)){
        cout << "fallo esperado al pedir 512 kb: " << motivo << "\n";
    }

    disco_destruir(d);
}
