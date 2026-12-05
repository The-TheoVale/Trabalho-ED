#ifndef HISTORICO_H
#define HISTORICO_H

typedef struct Evento Evento;
typedef struct Historico Historico;

Historico* criarHistorico();
int validarEvento(const char* tipo, const int codigo, const int matricula);
int registrarEvento(Historico* h, char* tipo, int codigo, int matricula);
void imprimirHistorico(const Historico* historico);
void destruirHistorico(Historico* historico);
#endif