#include <stdio.h>
#include "arquivo.h"

void salvarArquivo(){

    FILE *arquivo;

    int i;

    arquivo = fopen("aluno.txt", "w");

    if(arquivo == NULL){

        printf("\nErro ao abrir arquivo!\n");
        return;
    }

    for(i = 0; i < qtd; i++){

        fprintf(
            arquivo,
            "Matricula: %d;Nome: %s;Idade: %d;Nota1: %.2f;nota2: %.2f;Media: %.2f;Aprovado: %d\n",
            alunos[i].matricula,
            alunos[i].nome,
            alunos[i].idade,
            alunos[i].nota1,
            alunos[i].nota2,
            alunos[i].media,
            alunos[i].aprovado
        );
    }

    fclose(arquivo);

    printf("\nDados salvos!\n");
   
   }

void carregarArquivo(){

    FILE *arquivo;

    arquivo = fopen("aluno.txt", "r");

    if(arquivo == NULL){

        return;
    }

    while(
        fscanf(
            arquivo,
            "Matrricula: %d;Nome: %99[^;];idade: %d;Nota1: %.2f;Nota2: %.2f;Media: %.2f;Aprovado: %d\n",
            &alunos[qtd].matricula,
            alunos[qtd].nome,
            alunos[qtd].idade,
            &alunos[qtd].nota1,
            &alunos[qtd].nota2,
            &alunos[qtd].media,
            &alunos[qtd].aprovado
        ) == 4
    ){

        (qtd)++;
    }

    fclose(arquivo);

    }