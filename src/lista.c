#include <stdlib.h>
#include "lista.h"
#include <string.h>
#include <stdio.h>

struct NoLista
{
    int matricula;
    char nome[100];
    struct NoLista *prox;
};

struct Lista
{
    NoLista* inicio;
    NoLista* fim;
};
Lista* instanciarLista(){
    Lista* l = malloc(sizeof(Lista));
    return l;
}
void inicializarLista (Lista* l){
    l->inicio = NULL;
    l->fim = NULL;
}

int listaVazia (Lista* l){
    return (l->inicio == NULL);
}

int inserirNaLista (Lista* l, int matricula, char* nome){
    NoLista* novo = (NoLista*) malloc(sizeof(NoLista));

    if (!novo){
        printf("Erro: memória insuficiente\n");
        return 0;
    }

    novo->matricula = matricula;
    strncpy (novo->nome, nome, 99);
    novo->nome[99] = '/0';

    if (listaVazia(l)){
        l->inicio = novo;
        l->fim = novo;
    } else {
        l->fim->prox = novo;
        l->fim = novo;
    }

    return 1;
}

NoLista* buscarNaLista (Lista* l, int matricula){
    if (listaVazia(l)) return NULL;
    
    NoLista* aux = l->inicio;

    while (aux != NULL)
    {
        if (aux->matricula == matricula) return aux;

        aux = aux->prox;
    }
    return NULL;
}

int removerNaLista(Lista* l, int matricula){
    NoLista* alvo = buscar(l, matricula);
    NoLista* aux = l->inicio;
    if (alvo == NULL){
        printf("Aluno não encontrado\n"); // TODO: ERRO PERSONALIZADO?
        return 0;
    }
    if (l->inicio == alvo){
        l->inicio = alvo->prox;
        free(alvo);
        return 1;
    }

    
    
    while (aux != NULL && aux->prox != alvo)
    {
        aux = aux->prox;
    }

    if (aux == NULL){
        printf("Erro interno, ver src/lista.c - remover\n");
        return 0;
    }

    if (l->fim == alvo) l->fim = aux;
    aux->prox = alvo->prox;
    free(alvo);
    return 1;
    
}

int liberarLista(Lista* l){
    if (l == NULL) return 0;

    while (!listaVazia(l))
    {
        NoLista* next = l->inicio->prox;
        free(l->inicio);
        l->inicio = next;
    }
    l->fim = NULL;
    free(l);
    return 1;
}

