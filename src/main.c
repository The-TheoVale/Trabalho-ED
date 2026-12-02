#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "abb.h"
#include "atividade.h"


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
            if (sscanf(linha, "%*s %d %d %127s", &a, &c, titulo) == 3) {
                raiz = inserir(raiz, a, c, titulo);
            } else {
                printf("PARÂMETROS_ERRADOS");
            }
        }
        else if (strcmp(cmd, "INSCREVER") == 0)
        {
            int a, m;
            char nome[100];
            if (sscanf(linha, "%*s %d %d %127s", &a, &m, nome) == 3){
                NoArvore* noAlvo = buscar(raiz, a);
                if (noAlvo == NULL){
                    printf("Atividade não encontrada\n"); // TODO: ERRO PERSONALIZADO?
                    continue;
                }
                Atividade* atividadeAlvo = getAtividade(noAlvo);
                inscrever(atividadeAlvo, m, nome);
            }
        }
   }

   printf("EM ORDEM\n");
   emOrdem(raiz);
   printf("PRE ORDEM\n");
   preOrdem(raiz);
   printf("POS ORDEM\n");
   posOrdem(raiz);

   liberarArvore(raiz);
}