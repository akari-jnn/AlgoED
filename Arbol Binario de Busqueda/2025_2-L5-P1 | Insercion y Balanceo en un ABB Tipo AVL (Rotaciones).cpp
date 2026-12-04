#include <iostream>
#include <fstream>
using namespace std;

struct NodoArbolBinarioBusqueda {
    int dni;
    int altura;
    NodoArbolBinarioBusqueda *izq;
    NodoArbolBinarioBusqueda *der;
};

struct ArbolBinarioBusqueda {
    struct NodoArbolBinarioBusqueda * raiz;
};

void construir(struct ArbolBinarioBusqueda &arbol) {
    arbol.raiz = nullptr;
}

int altura(NodoArbolBinarioBusqueda *nodo) {
    if (nodo == nullptr) {
        return 0;
    }
    return nodo->altura;
}

int factor_balance(NodoArbolBinarioBusqueda *nodo) {
    if (nodo == nullptr) {
        return 0;
    }
    int altura_izq=altura(nodo->izq);
    int altura_der=altura(nodo->der);
    return altura_izq-altura_der;
}

NodoArbolBinarioBusqueda *rotacionDerecha(NodoArbolBinarioBusqueda *nodoDesb_Y) {
    NodoArbolBinarioBusqueda *nodoRaizSubArbol_X, *nodoAux_T2;

    nodoRaizSubArbol_X = nodoDesb_Y->izq;
    nodoAux_T2 = nodoRaizSubArbol_X->der; 

    // Rotar
    nodoRaizSubArbol_X->der = nodoDesb_Y;
    nodoDesb_Y->izq = nodoAux_T2;

    // Actualizar alturas:
    nodoDesb_Y->altura = 1 + max(altura(nodoDesb_Y->izq), altura(nodoDesb_Y->der));
    nodoRaizSubArbol_X->altura = 1 + max(altura(nodoRaizSubArbol_X->izq), altura(nodoRaizSubArbol_X->der));

    return nodoRaizSubArbol_X;
}

NodoArbolBinarioBusqueda *rotacionIzquierda(NodoArbolBinarioBusqueda *nodoDesb_X) {
    NodoArbolBinarioBusqueda *nodoRaizSubArbol_Y,*nodoAux_T2;

    nodoRaizSubArbol_Y = nodoDesb_X->der;
    nodoAux_T2 = nodoRaizSubArbol_Y->izq;

    //Rotar
    nodoRaizSubArbol_Y->izq=nodoDesb_X;
    nodoDesb_X->der=nodoAux_T2;

    //Actualizar alturas
    nodoDesb_X->altura=1+max(altura(nodoDesb_X->izq),altura(nodoDesb_X->der));
    nodoRaizSubArbol_Y->altura=1+max(altura(nodoRaizSubArbol_Y->izq),altura(nodoRaizSubArbol_Y->der));

    return nodoRaizSubArbol_Y;
}

NodoArbolBinarioBusqueda *insertarAVL(NodoArbolBinarioBusqueda *nodo,int clave) {
    if (nodo == nullptr) {
        nodo = new NodoArbolBinarioBusqueda;
        nodo->dni = clave;
        nodo->izq = nullptr;
        nodo->der = nullptr;
        nodo->altura = 1;
        return nodo;
    }

    // Inserción ABB normal
    if (clave<nodo->dni) {
        nodo->izq = insertarAVL(nodo->izq,clave);
    }else if (clave>nodo->dni) {
        nodo->der= insertarAVL(nodo->der,clave);
    }else {
        //Clave igual, no insertamos duplicados
        return nodo;
    }

    // 1) Actualizar altura del nodo actual
    nodo->altura = 1 + max(altura(nodo->izq), altura(nodo->der));

    // 2) Calcular factor de balance
    int facBalance = factor_balance(nodo);

    // 3) Revisar los 4 casos
    // Caso LL
    if (facBalance > 1 and clave < nodo->izq->dni) {
        return rotacionDerecha(nodo);
    }
    // Caso RR
    if (facBalance < -1 and clave > nodo->der->dni) {
        return rotacionIzquierda(nodo);
    }
    // Caso LR
    if (facBalance > 1 and clave > nodo->izq->dni) {
        nodo->izq = rotacionIzquierda(nodo->izq);
        return rotacionDerecha(nodo);
    }
    // Caso RL
    if (facBalance < -1 and clave < nodo->der->dni) {
        nodo->der = rotacionDerecha(nodo->der);
        return rotacionIzquierda(nodo);
    }
    return nodo;
}

// Va mostrar el arbol en orden
void recorrerEnOrdenRecursivo(struct NodoArbolBinarioBusqueda *nodo) {
    if (nodo != nullptr) {
        recorrerEnOrdenRecursivo(nodo->izq);
        cout<<nodo->dni<<"(h:"<<nodo->altura<<")  ";
        recorrerEnOrdenRecursivo(nodo->der);
    }
}

int main() {
    int DNIs[]{72649318, 50823147, 81234567, 40987654, 65012345, 94561237, 30124598};
    int tamArre=sizeof(DNIs)/sizeof(DNIs[0]);

    ArbolBinarioBusqueda arbol;
    construir(arbol);
    cout<<"Insertando valores en el AVL: "<<endl;
    for (int i = 0; i < tamArre; i++) {
        cout<<"Insertar "<<DNIs[i]<<endl;
        arbol.raiz=insertarAVL(arbol.raiz,DNIs[i]);
    }
    cout<<endl;
    cout<<"Recorrido inorden del AVL (clave y altura): "<<endl;
    recorrerEnOrdenRecursivo(arbol.raiz);

    return 0;
}
