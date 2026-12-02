#ifndef ATIVIDADE_H
#define ATIVADE_H
#include "lista.h"

typedef struct Atividade Atividade;

Atividade* criarAtividade (int codigo, int capacidade, char* titulo);
int inscrever (Atividade* atividade, int matricula, char* nome);
NoLista* buscarNaAtividade (Atividade* atividade, int matricula);
int getCodigo(const Atividade* atividade);
int liberarAtividade (Atividade* atividade);
#endif