#ifndef ALUNO_H
#define ALUNO_H

#define MAX 100

typedef struct{
    int matricula;
    char nome[100];
    int idade;
    float nota1;
    float nota2;
    float media;
    int aprovado;
}Aluno;

extern Aluno alunos[100];
extern int qtd;

void cadastrarAluno();

void listarAlunos();

void buscarAluno();

void atualizarNotas();

void removerAluno();

void exibirAprovados();

void exibirReprovados();

void menu();

void limparBuffer();

float calcularMedia(float nota1, float nota2);

void limparTela();

void pausar();

#endif
