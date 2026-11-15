#include <stdlib.h>
#include <stdio.h>
#include "atividade.h"
#include <string.h>

struct Atividade
{
    int codigo;
    char titulo[100];
    int capacidade;
    int qtdInscritos;
    int qtdEspera;
    /*TODO
    LISTA DE INSCRITOS
    LISTA DE ESPERA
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

    printf("OK CRIAR %d\n", codigo);
    return novaAtividade;
}

int getCodigo (const Atividade* atividade){
    if (atividade == NULL){return 0;}
    return atividade->codigo;
}
