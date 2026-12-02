#include <iostream>
#include "BibliotecaCola/Cola.h"
#include "BibliotecaCola/NodoCola.h"
#include "BibliotecaCola/funcionesCola.h"
using namespace std;

//Retorna TRUE si e1 tiene mayor prioridad que e2
bool compararPrioridad(ElementoCola e1, ElementoCola e2) {
    if (e1.gravedad > e2.gravedad) return true;
    if (e1.gravedad == e2.gravedad) {
        if (e1.edad < e2.edad) return true;
        if (e1.edad == e2.edad) {
            if (e1.hora < e2.hora) return true;
            if (e1.hora == e2.hora) {
                if (e1.codigo < e2.codigo) return true;
            }
        }
    }
    return false;
}

void imprimirColaPrioridad(const Cola &cola) {
    if (esColaVacia(cola)) {
        cout << "La cola esta vacia no se puede mostrar" << endl;
    } else {
        NodoCola *recorrido = cola.inicio;
        int turno=1;
        while (recorrido != nullptr) {
            cout<<"Turno "<<turno<<": Ticket #"<<recorrido->elemento.codigo
                <<" [Gravedad="<<recorrido->elemento.gravedad
                <<", Edad="<<recorrido->elemento.edad
                <<", Llego="<<recorrido->elemento.hora
                <<"]"<<endl;
            recorrido=recorrido->siguiente;
            turno++;
        }
    }
}

void encolarConPrioridad(Cola &cola,const ElementoCola &ele) {
    if (esColaVacia(cola)) {
        encolar(cola,ele);
    }else {
        int tamano=cola.longitud;
        bool nuevoEncolado=false;
        for (int i=0; i<tamano; i++) {
            if (compararPrioridad(cola.inicio->elemento,ele)) {
                encolar(cola,desencolar(cola));
            }else {
                if (not nuevoEncolado) {
                    encolar(cola,ele);
                    nuevoEncolado=true;
                }
                encolar(cola,desencolar(cola));
            }
        }
        if (not nuevoEncolado) {
            encolar(cola, ele);
        }
    }
}

int main() {
    Cola cola;
    construir(cola);
    //Se encolan los datos
    encolarConPrioridad(cola,{101,5,40,800});
    encolarConPrioridad(cola,{102,9,25,801});
    encolarConPrioridad(cola,{103,9,60,810});
    encolarConPrioridad(cola,{104,9,8,811});
    encolarConPrioridad(cola,{105,6,30,820});
    encolarConPrioridad(cola,{106,6,30,821});
    encolarConPrioridad(cola,{107,6,30,822});

    cout<<"Orden de atencion ========================================"<<endl;

    imprimirColaPrioridad(cola);

    return 0;
}
