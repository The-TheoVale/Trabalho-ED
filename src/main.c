#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "abb.h"




int main(){
    char linha[100];
    char cmd[10];
    NoArvore* raiz = NULL;
    
   while (fgets(linha, sizeof linha, stdin) != NULL){
        if (sscanf(linha, "%31s", cmd) != 1) continue;

        if (strcmp(cmd, "FIM") == 0){
            printf("FIM\n");
            break;
        }

        else if (strcmp(cmd, "CRIAR") == 0)
        {
            int a, c;
            char titulo[100];
            if (sscanf(linha, "%*s %d %d %127s", &a, &c, titulo) != 3) {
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
                printf("OK CRIAR %d\n", a);
            }
        }

        else if (strcmp(cmd, "INSCREVER") == 0)
        {
            int a, m, status;
            char nome[100];
            if (sscanf(linha, "%*s %d %d %127s", &a, &m, nome) == 3){
                NoArvore* noAlvo = buscar(raiz, a);
                if (noAlvo == NULL){
                    printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                    continue;
                }
                Atividade* atividadeAlvo = getAtividade(noAlvo);
                if (atividadeAlvo == NULL){
                    printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                }
                if (buscarNaAtividade(atividadeAlvo, m) != NULL){
                    printf("ERRO ALUNO_DUPLICADO\n");
                    continue;
                }
                
                int result = inscrever(atividadeAlvo, m, nome, &status);
                if (!result){
                    printf("ERRO DESCONHECIDO NA INSCRICAO\n");
                } else if (status == 0){
                    printf ("OK INSCRITO %d %d\n", a, m);
                } else if (status == 1){
                    printf ("OK ESPERA %d %d %d\n", a, m, result);
                }
            }
        }

        else if (strcmp(cmd, "CANCELAR") == 0)
        {
            int a, m;
            int promovido = -1;

            if (sscanf(linha, "%*s %d %d", &a, &m) == 2)
            {
                NoArvore* noAlvo = buscar(raiz, a);
                if (noAlvo == NULL){
                    printf("ERRO ATIVIDADE_INEXISTENTE\n"); 
                    continue;
                }
                Atividade* atividadeAlvo = getAtividade(noAlvo);
                if (atividadeAlvo == NULL){
                    printf("ERRO ATIVIDADE INEXISTENTE (NÓ EXISTE)\n");
                }
                int result = cancelarInscricao(atividadeAlvo, m, &promovido);
                if (result == 0){
                    printf("ERRO DESCONHECIDO NO CANCELAMENTO\n");
                } else if (result == 1){
                    printf("OK CANCELADO_INSCRITO %d %d\n", a, m);
                    if (promovido != -1){
                        printf("PROMOVIDO %d %d\n", a, promovido);
                    }
                } else {
                    printf ("OK CANCELADO_ESPERA %d %d", a, m);
                }
            }
            
        }
   }

   

   liberarArvore(raiz);
}