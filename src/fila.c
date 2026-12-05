#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fila.h"

struct Fila{
    Estudante* inicio;
    Estudante* fim;
};

Fila* instanciarFila(){
    return malloc(sizeof(Fila));
}

void inicializarFila(Fila* f){
    if (f == NULL) return;

    f->inicio = NULL;
    f->fim = NULL;
}

int filaVazia(Fila* f){
    return(f->inicio == NULL);
}

int enfileirar(Fila* f, int matricula, char* nome){
    if (f == NULL) return 0;

    Estudante* novo = criarEstudante(matricula, nome);
    if (novo == NULL) return 0;

    if (filaVazia(f)){
        f->inicio = novo;
        f->fim = novo;
    } else {
        setProx(f->fim, novo);
        f->fim = novo;
    }
    

    return 1;
}

int desenfileirar(Fila* f, int* matriculaRemovida, char* nomeRemovido){
    Estudante* removido;

    if(filaVazia(f)) return 0;

    removido = f->inicio;
    *matriculaRemovida = getMatricula(removido);
    strncpy (nomeRemovido, getNome(removido), 99);
    nomeRemovido[99] = '\0';

    f->inicio = getProx(removido);

    if (f->inicio == NULL) f->fim = NULL;

    free(removido);
    return 1;
}

Estudante* buscarNaFila (Fila* f, int matricula){
    if (filaVazia(f)) return NULL;
    
    Estudante* aux = f->inicio;

    while (aux != NULL)
    {
        if (getMatricula(aux) == matricula) return aux;

        aux = getProx(aux);
    }
    return NULL;
}

int removerNoMeioDaFila(Fila* f, int matricula){
    Estudante* alvo = buscarNaFila(f, matricula);
    Estudante* aux = f->inicio;
    if (alvo == NULL){
        return 0;
    }
    if (f->inicio == alvo){
        f->inicio = getProx(alvo);
        if (f->fim == alvo) f->fim = NULL;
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

    if (f->fim == alvo) f->fim = aux;
    setProx(aux, getProx(alvo));
    free(alvo);
    return 1;
}

int front (Fila* f, int* matriculaFront, char* nomeFront){
    if (filaVazia(f)) return 0;

    *matriculaFront = getMatricula(f->inicio);
    strncpy(nomeFront, getNome(f->inicio), 99);
    nomeFront[99] = '\0';
    return 1;
}

void percorrerFila(Fila* f, int qtd){
    Estudante* aux = f->inicio;
    printf(" %d", qtd);
    while (aux != NULL)
    {
        printf(" %d", getMatricula(aux));
        aux = getProx(aux);
    }
    printf("\n");
    
}

int liberarFila(Fila* f){
    if (f == NULL) return 0;

    while (!filaVazia(f))
    {
        Estudante* next = getProx(f->inicio);
        free(f->inicio);
        f->inicio = next;
    }
    f->fim = NULL;
    free(f);
    return 1;
}


