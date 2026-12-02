#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <cerrno>
#include <cctype>
#include "disco.hpp"
using namespace std;

// parametros que ingresa el usario al partir
struct Parametros{
    int tam_disco_mb=0;
    int tam_bloque_kb= 0;
    int mecanismo = 0;
    int min_archivo_kb=0;
    int max_archivo_kb = 0;
};

// combierte texto a entero positivo igual que antes
inline bool leer_entero_positivo(const string& texto, int& salida){
    if (texto.empty()) return false;
    char* fin = nullptr;
    errno=0;
    long v = strtol(texto.c_str(), &fin, 10);
    if (errno != 0 || fin == texto.c_str() || *fin != '\0' || v <= 0 || v > 1000000) return false;
    salida = (int)v;
    return true;
}

inline int parsear_mecanismo(string texto){
    string limpio;
    for (char c : texto){
        if (!isspace((unsigned char)c)) limpio += (char)tolower((unsigned char)c);
    }
    if (limpio == "1" || limpio == "contigua" || limpio == "contiguo") return CONTIGUA;
    if (limpio== "2" || limpio == "enlazada" || limpio == "enlazado") return ENLAZADA;
    if (limpio == "3" || limpio == "indexada" || limpio == "indexado") return INDEXADA;
    return 0;
}

// revisa que todos los balores tengan sentido logico
inline bool validar_parametros(const Parametros& p, string& error){
    if (p.tam_disco_mb <= 0){
        error = "el tamano del disco debe ser mayor a 0";
        return false;
    }
    if(p.tam_bloque_kb <= 0){
        error= "el tamano de bloque debe ser mayor a 0";
        return false;
    }
    long long disco_kb = (long long)p.tam_disco_mb * 1024LL;
    if (disco_kb < p.tam_bloque_kb){
        error = "el tamano de bloque supera el tamano total del disco";
        return false;
    }
    if (p.mecanismo != CONTIGUA && p.mecanismo != ENLAZADA && p.mecanismo != INDEXADA){
        error = "mecanismo invalido, debe ser contigua, enlazada o indexada";
        return false;
    }
    if (p.min_archivo_kb <= 0 || p.max_archivo_kb <= 0){
        error = "los tamanos de archivo deben ser mayores a 0";
        return false;
    }
    if (p.min_archivo_kb > p.max_archivo_kb){
        error= "el tamano minimo de archivo no puede ser mayor al maximo";
        return false;
    }
    if (p.max_archivo_kb > disco_kb){
        error = "el tamano maximo de archivo no cabe en el disco";
        return false;
    }
    if (p.mecanismo == INDEXADA && disco_kb < (long long)p.tam_bloque_kb * 2){
        error = "en indexada el disco necesita al menos 2 bloques";
        return false;
    }
    return true;
}

// pide un numero por consola asta que sea valido
inline bool pedir_entero(const string& mensaje, int& destino){
    string linea;
    while (true){
        cout << mensaje;
        if (!getline(cin, linea)) return false;
        // quitar espacios de los bordes
        size_t ini = linea.find_first_not_of(" \t\r\n");
        if (ini != string::npos){
            size_t fin = linea.find_last_not_of(" \t\r\n");
            linea = linea.substr(ini, fin - ini + 1);
        } else {
            linea = "";
        }
        if (leer_entero_positivo(linea, destino)) return true;
        cout << "entrada invalida, ingrese un entero mayor a 0\n";
    }
}

inline bool pedir_parametros(Parametros& p){
    while(true){
        if (!pedir_entero("ingrese tamano del disco (mb): ", p.tam_disco_mb)) return false;
        if (!pedir_entero("ingrese tamano de bloque (kb): ", p.tam_bloque_kb)) return false;

        while (true){
            cout << "ingrese mecanismo de asignacion (contigua, enlazada, indexada): ";
            string mec;
            if (!getline(cin, mec)) return false;
            p.mecanismo = parsear_mecanismo(mec);
            if (p.mecanismo != 0) break;
            cout << "mecanismo no reconocido, escriba contigua, enlazada o indexada\n";
        }

        if (!pedir_entero("ingrese tamano minimo de archivo (kb): ", p.min_archivo_kb)) return false;
        if (!pedir_entero("ingrese tamano maximo de archivo (kb): ", p.max_archivo_kb)) return false;

        string err;
        if (validar_parametros(p, err)){
            return true;
        }
        cout << "error en parametros: " << err << "\n\n";
    }
}
