#ifndef TADS_H
#define TADS_H

#include <stdio.h>
#include <stdlib.h>

// --------------------------------------------------------
// Definiciones de estructuras de árboles (ya usadas en tu código)
// --------------------------------------------------------
typedef struct nodoABB {
    int dato;
    struct nodoABB* izq;
    struct nodoABB* der;
} *ABBNat;

typedef struct nodoAG {
    int dato;
    struct nodoAG* pH;  // primer hijo
    struct nodoAG* sH;  // siguiente hermano
} *AG;

// --------------------------------------------------------
// Definición de Cola para ABBNat
// --------------------------------------------------------
struct NodoQABBNat {
    ABBNat elem;
    NodoQABBNat* sig;
};

typedef struct {
    NodoQABBNat* frente;
    NodoQABBNat* fondo;
} * QABBNat;

// Operaciones de QABBNat
QABBNat nueva();
bool esVacia(QABBNat q);
void encolar(ABBNat x, QABBNat q);
ABBNat frente(QABBNat q);
void desencolar(QABBNat q);
void borrar(QABBNat q);

// --------------------------------------------------------
// Definición de Cola para AG
// --------------------------------------------------------
struct NodoQAG {
    AG elem;
    NodoQAG* sig;
};

typedef struct {
    NodoQAG* frente;
    NodoQAG* fondo;
} *QAG;

// Operaciones de QAG
QAG nuevaAG();
bool esVacia(QAG q);
void encolar(AG x, QAG q);
AG frente(QAG q);
void desencolar(QAG q);
void borrar(QAG q);

// --------------------------------------------------------
// Definición de Pila de enteros (SNat)
// --------------------------------------------------------
struct NodoS {
    int elem;
    NodoS* sig;
};

typedef struct {
    NodoS* tope;
} *SNat;

// Operaciones de SNat
SNat nuevaP();
bool esVacia(SNat s);
void push(int x, SNat s);
int top(SNat s);
void pop(SNat s);
void borrar(SNat s);

#endif // TADS_H