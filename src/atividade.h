#ifndef ATIVIDADE_H
#define ATIVIDADE_H
#include "estudante.h"

typedef struct Atividade Atividade;

Atividade* criarAtividade (int codigo, int capacidade, char* titulo);
int inscrever (Atividade* atividade, int matricula, char* nome, int* status);
int cancelarInscricao(Atividade* atividade, int matricula, int* promovido);
Estudante* buscarNaAtividade (Atividade* atividade, int matricula);
int getCodigo(const Atividade* atividade);
int liberarAtividade (Atividade* atividade);
#endif