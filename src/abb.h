#ifndef ABB_H
#define ABB_H

typedef struct No No;

No* criarNo (int codigo, int capacidade, char* titulo);
No* inserir (No* raiz, int codigo, int capacidade, char* titulo);
No* buscar(No* raiz, int alvo);
int contarNos(No* raiz);
void emOrdem (No* raiz);

void liberarArvore(No* raiz);
#endif