#include <iostream>
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/NodoCola.h"
#include "BibliotecaCola/funcionesCola.h"
using namespace std;

void revertirOrden(Cola &cola,int cantidad) {
    if (cantidad==0) return;
    ElementoCola ele = desencolar(cola);
    revertirOrden(cola,cantidad-1);
    encolar(cola,ele);
}

void invertir_K_numeros(Cola &cola, int k) {
    revertirOrden(cola,k);
    for (int i=0; i<cola.longitud-k; i++) {
        encolar(cola,desencolar(cola));
    }
}

int main() {
    Cola cola;
    construir(cola);

    encolar(cola,{1});
    encolar(cola,{2});
    encolar(cola,{3});
    encolar(cola,{4});
    encolar(cola,{5});

    int k=3;
    invertir_K_numeros(cola,k);

    imprimir(cola);

    return 0;
}
