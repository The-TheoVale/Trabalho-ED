#ifndef ATIVIDADE_H
#define ATIVADE_H

typedef struct Atividade Atividade;

Atividade* criarAtividade (int codigo, int capacidade, char* titulo);
int getCodigo(const Atividade* atividade);
#endif