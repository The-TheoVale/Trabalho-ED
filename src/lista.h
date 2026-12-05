#ifndef LISTA_H
#define LISTA_H
#include "estudante.h"

typedef struct Lista Lista;

Lista* instanciarLista();
void inicializarLista (Lista* l);
int listaVazia (Lista* l);
int inserirNaLista (Lista* l, int matricula, char* nome);
Estudante* buscarNaLista(Lista* l, int matricula);
int removerNaLista(Lista* l, int matricula);
void percorrerLista(Lista* l, int qtd);
int liberarLista(Lista* l);
#endif