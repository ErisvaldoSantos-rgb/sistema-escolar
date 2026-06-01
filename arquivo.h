#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "aluno.h"

extern Aluno alunos[100];
extern int qtd;

void salvarArquivo();

void carregarArquivo();

#endif