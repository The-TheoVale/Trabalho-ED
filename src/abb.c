#include <stdlib.h>
#include "abb.h"
#include "atividade.h"

struct No
{
    Atividade *atividade;
    struct No* esq;
    struct No* dir;
};

No* criarNo (int codigo, int capacidade, char* titulo){
    No* novo = (No*) malloc(sizeof(No));
    if (novo == NULL){
        return NULL;
    };

    novo->atividade = criarAtividade(codigo, capacidade, titulo);
    if (novo->atividade == NULL){
        free(novo);
        return NULL;
    }
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

No* inserir (No* raiz, int codigo, int capacidade, char* titulo){
    if (raiz == NULL){
        return criarNo(codigo, capacidade, titulo);
    }

    if (codigo < getCodigo(raiz->atividade)){
        raiz->esq = inserir(raiz->esq, codigo, capacidade, titulo);
    }
    else if (codigo > getCodigo(raiz->atividade))
    {
        raiz->dir = inserir(raiz->dir, codigo, capacidade, titulo);
    }

    /*TODO: ERRO PADRONIZADO: ATIVIDADE_EXISTE*/
    return raiz;
    
}

No* buscar (No* raiz, int alvo){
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
    if (alvo > getCodigo(raiz->atividade))
    {
        return buscar(raiz->dir, alvo);
    }
}

int contarNos (No* raiz){
    if (raiz == NULL) {return 0;}

    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

void emOrdem (No* raiz){
    if (raiz != NULL){
        emOrdem(raiz->esq);
        printf("ATIVIDADE %d\n",getCodigo(raiz->atividade));
        emOrdem(raiz->dir);
    }
}

void liberarArvore (No* raiz){
    if (raiz != NULL){
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz->atividade);
        free(raiz);
    }
}


