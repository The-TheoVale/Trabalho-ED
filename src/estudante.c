#include "estudante.h"
#include <stdlib.h>
#include <string.h>

struct Estudante {
    int matricula;
    char nome[100];
    struct Estudante* prox;
};

Estudante* criarEstudante(int matricula, char* nome){
    Estudante* novo = malloc(sizeof(Estudante));
    if (novo == NULL) return NULL;

    novo->matricula = matricula;
    strncpy (novo->nome, nome, 99);
    novo->nome[99] = '\0';
    novo->prox = NULL;
    return novo;
}

int getMatricula(const Estudante* e){
    return e->matricula;
}

const char* getNome(const Estudante* e){
    return e->nome;
}

Estudante* getProx(const Estudante* e){
    return e->prox;
}

void setProx(Estudante* e, Estudante* prox){
    e->prox = prox;
}
