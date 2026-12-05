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
        free(novaAtividade);
        return NULL;
    } else {
        inicializarLista(novaAtividade->listaInscritos);
    }
    novaAtividade->filaEspera = instanciarFila();
    if (novaAtividade->filaEspera == NULL){
        liberarLista(novaAtividade->listaInscritos);
        free(novaAtividade);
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
        if (!enfileirar(atividade->filaEspera, matricula, nome)){
            *status = -1;
            return 0;
        }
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

// CANCELAMENTO E PROMOCAO
int cancelarInscricao(Atividade* atividade, int matricula, int* promovido){
    if (removerNaLista(atividade->listaInscritos, matricula)) {
            atividade->qtdInscritos--;
        if (atividade->qtdEspera > 0){
            *promovido = promover(atividade);
        }
        return 1;
    } else if (removerNoMeioDaFila(atividade->filaEspera, matricula)) {
        atividade->qtdEspera--;
        return 2;
    }

    return 0;
}

int promover(Atividade* atividade){
    if (atividade->qtdEspera < 1 || atividade->qtdInscritos >= atividade->capacidade) return -1;

    char nomePromovido[100];
    int promovido;
    desenfileirar(atividade->filaEspera, &promovido, nomePromovido);
    inserirNaLista(atividade->listaInscritos, promovido, nomePromovido);
    atividade->qtdInscritos++;
    atividade->qtdEspera--;
    return promovido;
}

Estudante* buscarNaAtividade(Atividade* atividade, int matricula){
    Estudante* aux = buscarNaLista(atividade->listaInscritos, matricula);
    if (aux != NULL) return aux;

    aux = buscarNaFila(atividade->filaEspera, matricula);
    return aux;
}

int aumentarCapacidade (Atividade* atividade, int incremento){
    if (atividade == NULL) return 0;

    atividade->capacidade += incremento;
    return 1;
}

int promocoesDisponiveis (const Atividade* atividade){
    int vagasDisponiveis = atividade->capacidade - atividade->qtdInscritos;
    if (vagasDisponiveis < 0 || atividade->qtdEspera < 0) return -1;

    return vagasDisponiveis < atividade->qtdEspera ? vagasDisponiveis : atividade->qtdEspera;
}

// GETTERS E SETTERS
int getCodigo (const Atividade* atividade){return atividade->codigo;}
const char* getTitulo(const Atividade* atividade){return atividade->titulo;}
int getCapacidade (const Atividade* atividade){return atividade->capacidade;}
int getQtdInscritos(const Atividade* atividade){return atividade->qtdInscritos;}
int getQtdEspera(const Atividade* atividade){return atividade->qtdEspera;}
Lista* getLista(const Atividade* atividade){return atividade->listaInscritos;}
Fila* getFila(const Atividade* atividade){return atividade->filaEspera;}

// DESTRUIR
int liberarAtividade (Atividade* atividade){
    if (atividade == NULL) return 0;

    if (!liberarLista(atividade->listaInscritos)) return 0;
    if (!liberarFila(atividade->filaEspera)) return 0;
    
    free(atividade);
    return 1;
}