#include <stdlib.h>
#include <stdio.h>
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
        printf("Falta de memória ao instaciar lista de inscritos\n");
        return NULL;
    } else {
        inicializarLista(novaAtividade->listaInscritos);
    }
    printf("OK CRIAR %d\n", codigo);
    return novaAtividade;
}

int inscrever(Atividade* atividade, int matricula, char* nome){
    if (atividade->qtdInscritos >= atividade->capacidade){
        //TODO: ADICIONAR NA FILA DE ESPERA
    }

    if (inserirNaLista(atividade->listaInscritos, matricula, nome)){
        printf ("OK INSCRITO %d %d\n", atividade->codigo, matricula);
        return 1;
    }

    printf("Erro na inscrição");
    return 0;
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