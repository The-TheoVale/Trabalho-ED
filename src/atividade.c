#include <stdlib.h>
#include "atividade.h"
#include <string.h>
#include "lista.h"
#include "fila.h"

struct Atividade
{
    int codigo;
    char titulo[100];
    int capacidade;
    int qtdInscritos;
    int qtdEspera;
    Lista* listaInscritos;
    Fila* filaEspera;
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
    novaAtividade->titulo[99] = '\0';
    novaAtividade->listaInscritos = instanciarLista();
    if (novaAtividade->listaInscritos == NULL){
        return NULL;
    } else {
        inicializarLista(novaAtividade->listaInscritos);
    }
    novaAtividade->filaEspera = instanciarFila();
    if (novaAtividade->filaEspera == NULL){
        return NULL;
    } else {
        inicializarFila(novaAtividade->filaEspera);
    }
    novaAtividade->qtdInscritos = 0;
    novaAtividade->qtdEspera = 0;
    return novaAtividade;
}

int inscrever(Atividade* atividade, int matricula, char* nome, int* status){
    if (atividade->qtdInscritos >= atividade->capacidade){
        enfileirar(atividade->filaEspera, matricula, nome);
        atividade->qtdEspera++;
        *status = 1;
        return atividade->qtdEspera;
    }

    if (inserirNaLista(atividade->listaInscritos, matricula, nome)){
        *status = 0;
        atividade->qtdInscritos++;
        return 1;
    }

    *status = -1;
    return 0;
}

int cancelarInscricao(Atividade* atividade, int matricula, int* promovido){
    if (removerNaLista(atividade->listaInscritos, matricula)) {
            atividade->qtdInscritos--;
        if (atividade->qtdEspera > 0){
            char nomePromovido[100];
            desenfileirar(atividade->filaEspera, promovido, nomePromovido);
            inserirNaLista(atividade->listaInscritos, *promovido, nomePromovido);
            atividade->qtdInscritos++;
            atividade->qtdEspera--;
        }
        return 1;
    } else if (removerNoMeioDaFila(atividade->filaEspera, matricula)) {
        atividade->qtdEspera--;
        return 2;
    }

    return 0;
}

Estudante* buscarNaAtividade(Atividade* atividade, int matricula){
    Estudante* aux = buscarNaLista(atividade->listaInscritos, matricula);
    if (aux != NULL) return aux;

    aux = buscarNaFila(atividade->filaEspera, matricula);
    return aux;
}
int getCodigo (const Atividade* atividade){
    if (atividade == NULL){return 0;}
    return atividade->codigo;
}

int liberarAtividade (Atividade* atividade){
    if (atividade == NULL) return 0;

    if (!liberarLista(atividade->listaInscritos)) return 0;
    if (!liberarFila(atividade->filaEspera)) return 0;
    
    free(atividade);
    return 1;
}