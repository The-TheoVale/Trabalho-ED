#ifndef ABB_H
#define ABB_H
#include "atividade.h"
typedef struct NoArvore NoArvore;

NoArvore* criarNoArvore (int codigo, int capacidade, char* titulo);
NoArvore* inserir (NoArvore* raiz, int codigo, int capacidade, char* titulo);
NoArvore* buscar(NoArvore* raiz, int alvo);

int contarNoArvores(NoArvore* raiz);
void emOrdem (NoArvore* raiz);
void preOrdem(NoArvore* raiz);
void posOrdem(NoArvore* raiz);

int altura (NoArvore* n);
int maior(int a, int b);

int fatorBalanceamento(NoArvore* n);
NoArvore* rotacaoDireita(NoArvore* y);
NoArvore* rotacaoEsquerda (NoArvore* x);

Atividade* getAtividade(NoArvore* n);
void liberarArvore(NoArvore* raiz);
#endif