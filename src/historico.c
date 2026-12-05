#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "historico.h"

struct Evento {
    int seq;
    char tipo[32];
    int codigo;
    int matricula;
    struct Evento* prox;
};

struct Historico {
    Evento* inicio;
    Evento* fim;
    int qtd;
};

Historico* criarHistorico(void) {
    Historico* historico = malloc(sizeof(struct Historico));

    if (historico  == NULL) {
        return 0;
    }

    historico->inicio = NULL;
    historico->fim = NULL;
    historico->qtd = 0;

    return historico;
}

int validarEvento(const char* tipo, const int codigo, const int matricula){
    if (tipo == NULL || codigo <= 0) return 0;

    if (!strcmp(tipo, "AUMENTO_CAPACIDADE") || !strcmp(tipo, "CADASTRO")) return matricula == 0;

    if (!strcmp(tipo, "INSCRICAO") || !strcmp(tipo, "ENTRADA_ESPERA") || !strcmp(tipo, "CANCEL_INSCRICAO") || !strcmp(tipo, "CANCEL_ESPERA") || !strcmp(tipo, "PROMOCAO")) return matricula > 0;

    return 0;
}

int registrarEvento(Historico* h, char* tipo, int codigo, int matricula){
    if (!h || !validarEvento(tipo, codigo, matricula)) return 0;

    Evento* novo = malloc(sizeof(Evento));
    if(!novo) return 0;

    strcpy(novo->tipo, tipo);
    novo->codigo = codigo;
    novo->matricula = matricula;
    novo->seq = ++h->qtd;
    novo->prox = NULL;

    if (h->inicio == NULL){
        h->inicio = novo;
    } else {
        h->fim->prox = novo;
    }
    h->fim = novo;

    return 1;

}

void imprimirHistorico(const Historico* historico) {
    if (historico == NULL) {
        return;
    }
    Evento *atual = historico->inicio;

    printf("HISTORICO %d\n", historico->qtd);
    while (atual != NULL) {
        printf("EVENTO %d %s %d %d\n",
               atual->seq,
               atual->tipo,
               atual->codigo,
               atual->matricula);

        atual = atual->prox;
    }
}

void destruirHistorico(Historico* historico) {
    if (historico == NULL) {
        return;
    }

    Evento *atual = historico->inicio;

    while (atual != NULL) {
        Evento *proximo = atual->prox;

        free(atual);

        atual = proximo;
    }

    free(historico);
}
