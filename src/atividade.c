#include <stdlib.h>
#include "atividade.h"
#include <string.h>
#include "lista.h"

struct Atividade
{
    int codigo;
    char titulo[100];
    int capacidade;
    int qtdInscritos;
    int qtdEspera;
    Lista* listaInscritos;
    /*TODO
    FILA DE ESPERA
    */
};

Atividade* criarAtividade(int codigo, int capacidade, char* titulo){
    Atividade* novaAtividade = (Atividade*) malloc(sizeof(Atividade));
    if (novaAtividade == NULL)
    {
        return NULL;
    }
     
    novaAtividade->codigo = codigo;
    novaAtividade->capacidade = capacidade;
    strncpy (novaAtividade->titulo, titulo, 99);
    novaAtividade->titulo[99] = '/0';
    novaAtividade->listaInscritos = instanciarLista();
    if (novaAtividade->listaInscritos == NULL){
        return NULL;
    } else {
        inicializarLista(novaAtividade->listaInscritos);
    }
    return novaAtividade;
}

int inscrever(Atividade* atividade, int matricula, char* nome){
    if (atividade->qtdInscritos >= atividade->capacidade){
        //TODO: ADICIONAR NA FILA DE ESPERA
    }

    if (inserirNaLista(atividade->listaInscritos, matricula, nome)){
        return 1;
    }

    return 0;
}

NoLista* buscarNaAtividade(Atividade* atividade, int matricula){
    NoLista* aux = buscarNaLista(atividade->listaInscritos, matricula);
    if (aux != NULL) return aux;

    // TODO: BUSCAR NA LISTA DE ESPERA
    return NULL;
}
int getCodigo (const Atividade* atividade){
    if (atividade == NULL){return 0;}
    return atividade->codigo;
}

int liberarAtividade (Atividade* atividade){
    if (atividade == NULL) return 0;

    if (!liberarLista(atividade->listaInscritos)) return 0;
    
    free(atividade);
    return 1;
}