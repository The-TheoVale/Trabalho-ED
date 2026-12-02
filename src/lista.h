#ifndef LISTA_H
#define LISTA_H

typedef struct NoLista NoLista;
typedef struct Lista Lista;

Lista* instanciarLista();
void inicializarLista (Lista* l);
int listaVazia (Lista* l);
int inserirNaLista (Lista* l, int matricula, char* nome);
NoLista* buscarNaLista(Lista* l, int matricula);
int removerNaLista(Lista* l, int matricula);
int liberarLista(Lista* l);
#endif