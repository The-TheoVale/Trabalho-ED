#ifndef FILA_H
#define FILA_H
#include "estudante.h"

typedef struct Fila Fila;

Fila* instanciarFila();
void inicializarFila(Fila* f);
int filaVazia(Fila* f);
int enfileirar(Fila* f, int matricula, char* nome);
int desenfileirar(Fila* f, int* matriculaRemovida, char* nomeRemovido);
int front (Fila* f, int* matriculaRemovida, char* nomeRemovido);
void percorrerFila(Fila* f, int qtd);
Estudante* buscarNaFila(Fila* f, int matricula);
int removerNoMeioDaFila(Fila* f, int matricula);
int liberarFila(Fila* f);

#endif