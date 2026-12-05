#include <stdlib.h>
#include <stdio.h>
#include "abb.h"
#include "atividade.h"

struct NoArvore
{
    Atividade *atividade;
    int altura;
    struct NoArvore* esq;
    struct NoArvore* dir;
};

NoArvore* criarNoArvore (int codigo, int capacidade, char* titulo){
    NoArvore* novo = (NoArvore*) malloc(sizeof(NoArvore));
    if (novo == NULL){
        return NULL;
    };

    novo->atividade = criarAtividade(codigo, capacidade, titulo);
    if (novo->atividade == NULL){
        free(novo);
        return NULL;
    }
    novo->altura = 0;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

NoArvore* inserir (NoArvore* raiz, int codigo, int capacidade, char* titulo){
    if (raiz == NULL){
        return criarNoArvore(codigo, capacidade, titulo);
    }

    if (codigo < getCodigo(raiz->atividade)){
        raiz->esq = inserir(raiz->esq, codigo, capacidade, titulo);
    }
    else if (codigo > getCodigo(raiz->atividade))
    {
        raiz->dir = inserir(raiz->dir, codigo, capacidade, titulo);
    }
    else {
         /*TODO: ERRO PADRONIZADO: ATIVIDADE_EXISTE*/
        return raiz;
    }

    raiz->altura = 1 + maior(altura(raiz->esq), altura(raiz->dir));

    int fb = fatorBalanceamento(raiz);

    // ESQUERDA-ESQUERDA
    if (fb > 1 && codigo < getCodigo(raiz->esq->atividade)) return rotacaoDireita(raiz);

    // DIREITA-DIREITA
    if (fb < -1 && codigo > getCodigo(raiz->dir->atividade)) return rotacaoEsquerda(raiz);

    // ESQUERDA-DIREITA
    if (fb > 1 && codigo > getCodigo(raiz->esq->atividade)){
        raiz->esq = rotacaoEsquerda(raiz->esq);
        return rotacaoDireita(raiz);
    }

    if (fb < -1 && codigo < getCodigo(raiz->dir->atividade)){
        raiz->dir = rotacaoDireita(raiz->dir);
        return rotacaoEsquerda(raiz);
    }

    return raiz;
    
}

NoArvore* buscar (NoArvore* raiz, int alvo){
    if (raiz == NULL){
        /*TODO: ERRO PADRONIZADO: ATIVIDADE_INEXISTENTE*/
        return NULL;
    }
    else if (alvo == getCodigo(raiz->atividade)){
        return raiz;
    }

    if (alvo < getCodigo(raiz->atividade)){
        return buscar(raiz->esq, alvo);
    } 
    else
    {
        return buscar(raiz->dir, alvo);
    }
}

// MÉTODOS ÚTEOS

int contarNos (const NoArvore* raiz){
    if (raiz == NULL) {return 0;}

    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

void emOrdem (const NoArvore* raiz){
    if (raiz != NULL){
        emOrdem(raiz->esq);
        printf("ATIVIDADE %d %s %d %d %d\n", getCodigo(raiz->atividade), getTitulo(raiz->atividade), getCapacidade(raiz->atividade), getQtdInscritos(raiz->atividade), getQtdEspera(raiz->atividade));
        emOrdem(raiz->dir);
    }
}


void resumoEmOrdem (const NoArvore* raiz){
    if (raiz != NULL){
        resumoEmOrdem(raiz->esq);
        printf("RESUMO %d %d %d %d\n", getCodigo(raiz->atividade), getCapacidade(raiz->atividade), getQtdInscritos(raiz->atividade), getQtdEspera(raiz->atividade));
        resumoEmOrdem(raiz->dir);
    }
}
    

int altura (const NoArvore* n){
    if (n == NULL) return -1;
    return n->altura;
}

int maior (int a, int b){return (a > b) ? a : b;}

// METODOS PARA BALANCEAMENTO


int fatorBalanceamento(NoArvore* n){
    if (n == NULL) return 0;
    return altura(n->esq) - altura(n->dir);
}

NoArvore* rotacaoDireita(NoArvore *y) {
    NoArvore *x = y->esq;
    NoArvore *T2 = x->dir;

    x->dir = y;
    y->esq = T2;

    y->altura = maior(altura(y->esq), altura(y->dir)) + 1;
    x->altura = maior(altura(x->esq), altura(x->dir)) + 1;

    return x;
}



NoArvore* rotacaoEsquerda(NoArvore *x) {
    NoArvore *y = x->dir;
    NoArvore *T2 = y->esq;

    y->esq = x;
    x->dir = T2;

    x->altura = maior(altura(x->esq), altura(x->dir)) + 1;
    y->altura = maior(altura(y->esq), altura(y->dir)) + 1;

    return y;
}



// GETTERS E SETTERS

Atividade* getAtividade(NoArvore* n){
    return n->atividade;
}

// LIBERAR 
void liberarArvore (NoArvore* raiz){
    if (raiz != NULL){
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        liberarAtividade(raiz->atividade);
        free(raiz);
    }
}
