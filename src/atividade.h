#ifndef ATIVIDADE_H
#define ATIVIDADE_H
#include "lista.h"
#include "fila.h"

typedef struct Atividade Atividade;

Atividade* criarAtividade (int codigo, int capacidade, char* titulo);
int inscrever (Atividade* atividade, int matricula, char* nome, int* status);
int cancelarInscricao(Atividade* atividade, int matricula, int* promovido);
int promover(Atividade* atividade);
Estudante* buscarNaAtividade (Atividade* atividade, int matricula);

int aumentarCapacidade(Atividade* atividade, int incremento);
int promocoesDisponiveis (const Atividade* atividade);

int getCodigo(const Atividade* atividade);
const char* getTitulo(const Atividade* atividade);
int getCapacidade (const Atividade* atividade);
int getQtdInscritos(const Atividade* atividade);
int getQtdEspera(const Atividade* atividade);
Lista* getLista(const Atividade* atividade);
Fila* getFila(const Atividade* atividade);

int liberarAtividade (Atividade* atividade);
#endif