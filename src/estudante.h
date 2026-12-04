#ifndef ESTUDANTE_H
#define ESTUDANTE_H

typedef struct Estudante Estudante;

Estudante* criarEstudante(int matricula, char* nome);
int getMatricula(const Estudante* e);
const char* getNome(const Estudante* e);
Estudante* getProx(const Estudante* e);
void setProx(Estudante* e, Estudante* prox);
#endif