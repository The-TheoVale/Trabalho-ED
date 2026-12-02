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
            int a, m;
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
                if (!inscrever(atividadeAlvo, m, nome)){
                    printf("ERRO DESCONHECIDO NA INSCRICAO\n");
                } else {
                    printf ("OK INSCRITO %d %d\n", a, m);
                }
            }
        }
   }

   

   liberarArvore(raiz);
}