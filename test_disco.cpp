#include <iostream>
#include "disco.hpp"
using namespace std;

int main(){
    Disco d;
    disco_init(d, 2, 4, CONTIGUA);
    mostrar_resumen_disco(d);
    disco_destruir(d);
}
