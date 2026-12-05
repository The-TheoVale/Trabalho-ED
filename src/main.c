#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "abb.h"
#include "historico.h"




int main(){
    char linha[100];
    char cmd[10];
    NoArvore* raiz = NULL;
    Historico* historico = criarHistorico();
    
   while (fgets(linha, sizeof linha, stdin) != NULL){
        if (sscanf(linha, "%9s", cmd) != 1) continue;

        if (strcmp(cmd, "FIM") == 0){
            printf("FIM\n");
            break;
        }

        else if (strcmp(cmd, "CRIAR") == 0)
        {
            int a, c;
            char titulo[100];
            if (sscanf(linha, "%*s %d %d %99s", &a, &c, titulo) != 3 || a <= 0 || c <= 0) {
                printf("ERRO PARAMETROS\n");
                continue;
            } 
            if (buscar(raiz, a) != NULL){
                printf("ERRO ATIVIDADE_EXISTE\n");
                continue;
            }

            raiz = inserir(raiz, a, c, titulo);
            if (raiz == NULL){
                printf("ERRO DESCONHECIDO EM FUNCAO CRIAR\n");
            } else {
                if(registrarEvento(historico, "CADASTRO", a, 0)) printf("OK CRIAR %d\n", a);
            }
        }

        else if (strcmp(cmd, "INSCREVER") == 0)
        {
            int a, m, status;
            char nome[100];
            if (sscanf(linha, "%*s %d %d %99s", &a, &m, nome) != 3 || m <= 0){
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoArvore* noAlvo = buscar(raiz, a);
            if (noAlvo == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                continue;
            }
            Atividade* atividadeAlvo = getAtividade(noAlvo);
            if (atividadeAlvo == NULL){
                printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                continue;
            }
            if (buscarNaAtividade(atividadeAlvo, m) != NULL){
                printf("ERRO ALUNO_DUPLICADO\n");
                continue;
            }
            
            int result = inscrever(atividadeAlvo, m, nome, &status);
            if (!result){
                printf("ERRO DESCONHECIDO NA INSCRICAO\n");
            } else if (status == 0){
                if(registrarEvento(historico, "INSCRICAO", a, m)) printf ("OK INSCRITO %d %d\n", a, m);
            } else if (status == 1){
                if (registrarEvento(historico, "ENTRADA_ESPERA", a, m)) printf ("OK ESPERA %d %d %d\n", a, m, result);
            }
        }

        else if (strcmp(cmd, "CANCELAR") == 0)
        {
            int a, m;
            int promovido = -1;

            if (sscanf(linha, "%*s %d %d", &a, &m) != 2)
            {
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoArvore* noAlvo = buscar(raiz, a);
            if (noAlvo == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                continue;
            }
            Atividade* atividadeAlvo = getAtividade(noAlvo);
            if (atividadeAlvo == NULL){
                printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                continue;
            }
            int result = cancelarInscricao(atividadeAlvo, m, &promovido);
            if (result == 0){
                printf("ERRO ALUNO_NAO_ENCONTRADO\n");
            } else if (result == 1){
                if(registrarEvento(historico, "CANCEL_INSCRICAO", a, m)) printf("OK CANCELADO_INSCRITO %d %d\n", a, m);
                if (promovido != -1){
                    if(registrarEvento(historico, "PROMOCAO", a, promovido)) printf("PROMOVIDO %d %d\n", a, promovido);
                }
            } else {
                if (registrarEvento(historico, "CANCEL_ESPERA", a, m)) printf ("OK CANCELADO_ESPERA %d %d\n", a, m);
            }
        }

        else if (strcmp(cmd, "AUMENTAR") == 0)
        {
            int a, d;
            if (sscanf(linha, "%*s %d %d", &a, &d) != 2 || d <= 0)
            {
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoArvore* noAlvo = buscar(raiz, a);
            if (noAlvo == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                continue;
            }
            Atividade* atividadeAlvo = getAtividade(noAlvo);
            if (atividadeAlvo == NULL){
                printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                continue;
            }

            if (aumentarCapacidade(atividadeAlvo, d)){
                int k = promocoesDisponiveis(atividadeAlvo);
                if(registrarEvento(historico, "AUMENTO_CAPACIDADE", a, 0)) printf("OK AUMENTAR %d %d %d\n", a, getCapacidade(atividadeAlvo), k);

                for (int i = 0; i < k; i++){
                    int matriculaPromovido = promover(atividadeAlvo);
                    if (registrarEvento(historico, "PROMOCAO", a, matriculaPromovido)) printf("PROMOVIDO %d %d\n", a, matriculaPromovido);
                }
            }
        }

        else if (strcmp(cmd, "BUSCAR") == 0)
        {
            int a;
            if (sscanf(linha, "%*s %d", &a) != 1)
            {
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoArvore* noAlvo = buscar(raiz, a);
            if (noAlvo == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                continue;
            }
            Atividade* atividadeAlvo = getAtividade(noAlvo);
            if (atividadeAlvo == NULL){
                printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                continue;
            }
            printf("ATIVIDADE %d %s %d %d %d\n", getCodigo(atividadeAlvo), getTitulo(atividadeAlvo), getCapacidade(atividadeAlvo), getQtdInscritos(atividadeAlvo), getQtdEspera(atividadeAlvo));
        }
        
        else if (strcmp(cmd, "INSCRITOS") == 0)
        {
            int a;
            if (sscanf(linha, "%*s %d", &a) != 1)
            {
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoArvore* noAlvo = buscar(raiz, a);
            if (noAlvo == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                continue;
            }
            Atividade* atividadeAlvo = getAtividade(noAlvo);
            if (atividadeAlvo == NULL){
                printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                continue;
            }

            Lista* l = getLista(atividadeAlvo);
            printf("INSCRITOS %d", a);
            percorrerLista(l, getQtdInscritos(atividadeAlvo));
        }
        
        else if (strcmp(cmd, "ESPERA") == 0)
        {
            int a;
            if (sscanf(linha, "%*s %d", &a) != 1)
            {
                printf("ERRO PARAMETROS\n");
                continue;
            }
            NoArvore* noAlvo = buscar(raiz, a);
            if (noAlvo == NULL){
                printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                continue;
            }
            Atividade* atividadeAlvo = getAtividade(noAlvo);
            if (atividadeAlvo == NULL){
                printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                continue;
            }

            Fila* f = getFila(atividadeAlvo);
            printf("ESPERA %d", a);
            percorrerFila(f, getQtdEspera(atividadeAlvo));
        }

        else if (strcmp(cmd, "LISTAR") == 0){
            printf("LISTAR %d\n", contarNos(raiz));
            emOrdem(raiz);
        }

        else if (strcmp(cmd, "ARVORE") == 0){
            printf("ARVORE %d %d\n", contarNos(raiz), altura(raiz));
        }

        else if (strcmp(cmd, "HISTORICO") == 0){
            imprimirHistorico(historico);
        }
        else if (strcmp(cmd, "RELATORIO") == 0){
            printf("RELATORIO %d\n", contarNos(raiz));
            resumoEmOrdem(raiz);
        }

        else if (strcmp(cmd, "FIM") == 0){
            printf("FIM\n");
            break;
        }
        else {
            printf("ERRO PARAMETROS\n");
            continue;
        }
        
   }

   

   liberarArvore(raiz);
   destruirHistorico(historico);
}