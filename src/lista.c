#include <stdlib.h>
#include <stdio.h>
#include "lista.h"

struct Lista
{
    Estudante* inicio;
    Estudante* fim;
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
    Estudante* novo = criarEstudante(matricula, nome);

    if (!novo){
        return 0;
    }

    if (listaVazia(l)){
        l->inicio = novo;
        l->fim = novo;
    } else {
        setProx(l->fim, novo);
        l->fim = novo;
    }

    return 1;
}

Estudante* buscarNaLista (Lista* l, int matricula){
    if (listaVazia(l)) return NULL;
    
    Estudante* aux = l->inicio;

    while (aux != NULL)
    {
        if (getMatricula(aux) == matricula) return aux;

        aux = getProx(aux);
    }
    return NULL;
}

int removerNaLista(Lista* l, int matricula){
    Estudante* alvo = buscarNaLista(l, matricula);
    Estudante* aux = l->inicio;
    if (alvo == NULL){
        return 0;
    }
    if (l->inicio == alvo){
        l->inicio = getProx(alvo);
        if (l->fim == alvo) l->fim = NULL;
        free(alvo);
        return 1;
    }

    
    
    while (aux != NULL && getProx(aux) != alvo)
    {
        aux = getProx(aux);
    }

    if (aux == NULL){
        return 0;
    }

    if (l->fim == alvo) l->fim = aux;
    setProx(aux, getProx(alvo));
    free(alvo);
    return 1;
}

void percorrerLista(Lista* l, int qtd){
    
    Estudante* aux = l->inicio;
    
    printf(" %d", qtd);
    while (aux != NULL)
    {
        printf(" %d", getMatricula(aux));
        aux = getProx(aux);
    }
    printf("\n");
    
}

int liberarLista(Lista* l){
    if (l == NULL) return 0;

    while (!listaVazia(l))
    {
        Estudante* next = getProx(l->inicio);
        free(l->inicio);
        l->inicio = next;
    }
    l->fim = NULL;
    free(l);
    return 1;
}

