#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aluno.h"
#include "arquivo.h" 


Aluno alunos[MAX];

int qtd = 0;

float calcularMedia(float nota1, float nota2) {
    return (nota1 + nota2) / 2.0;
}


// Adição de verificações. 
void cadastrarAluno(){
    
    if(qtd >= MAX){
        printf("\nLimite maximo atingido.\n");
        return;
    }

    limparTela();
    printf("\n========== CADASTRO DE ALUNO ==========\n");

    alunos[qtd].matricula = qtd + 1;

    // 1. Validação do Nome
    do {
        printf("Nome: ");
        fgets(alunos[qtd].nome, 100, stdin);
        alunos[qtd].nome[strcspn(alunos[qtd].nome, "\n")] = '\0';
        
        if (strlen(alunos[qtd].nome) < 3) {
            printf("Erro: Nome muito curto ou vazio. Tente novamente.\n");
        }
    } while (strlen(alunos[qtd].nome) < 3);

    // 2. Validação da Idade
    do {
        printf("Idade: ");
        scanf("%d", &alunos[qtd].idade);
        
        if (alunos[qtd].idade < 3 || alunos[qtd].idade > 75) {
            printf("Erro: Idade invalida (digite entre 3 e 75).\n");
        }
    } while (alunos[qtd].idade < 3 || alunos[qtd].idade > 75);

    // 3. Validação da Nota 1
    do {
        printf("Nota 1: ");
        scanf("%f", &alunos[qtd].nota1);
        
        if (alunos[qtd].nota1 < 0.0 || alunos[qtd].nota1 > 10.0) {
            printf("Erro: Nota invalida (digite entre 0.0 e 10.0).\n");
        }
    } while (alunos[qtd].nota1 < 0.0 || alunos[qtd].nota1 > 10.0);

    // 4. Validação da Nota 2
    do {
        printf("Nota 2: ");
        scanf("%f", &alunos[qtd].nota2);
        
        if (alunos[qtd].nota2 < 0.0 || alunos[qtd].nota2 > 10.0) {
            printf("Erro: Nota invalida (digite entre 0.0 e 10.0).\n");
        }
    } while (alunos[qtd].nota2 < 0.0 || alunos[qtd].nota2 > 10.0);

    limparBuffer();

   
    alunos[qtd].media = calcularMedia(alunos[qtd].nota1, alunos[qtd].nota2);

    if(alunos[qtd].media >= 7.0){

        alunos[qtd].aprovado = 1;

    } else {

        alunos[qtd].aprovado = 0;
    }

    qtd++;

    salvarArquivo();

    printf("\nAluno cadastrado com sucesso!\n");
}

void listarAlunos(){

    int i;
    limparTela();
    printf("\n========== LISTA DE ALUNOS ==========\n");

    if(qtd == 0){

        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    for(i = 0; i < qtd; i++){

        printf("\nMatricula: %d\n", alunos[i].matricula);
        printf("Nome: %s\n", alunos[i].nome);
        printf("Idade: %d\n", alunos[i].idade);
        printf("Nota 1: %.2f\n", alunos[i].nota1);
        printf("Nota 2: %.2f\n", alunos[i].nota2);
        printf("Media: %.2f\n", alunos[i].media);

        if(alunos[i].aprovado){

            printf("Status: APROVADO\n");

        }else{

            printf("Status: REPROVADO\n");
        }
    }
}

void buscarAluno(){

    char busca[100];
    int i;
    int encontrado = 0;

    limparTela();

    printf("\nDigite o nome do aluno: ");
    fgets(busca, 100, stdin);

    busca[strcspn(busca, "\n")] = '\0';

    for(i = 0; i < qtd; i++){

        if(strstr(alunos[i].nome, busca)){

            printf("\nAluno encontrado!\n");

            printf("Matricula: %d\n", alunos[i].matricula);
            printf("Nome: %s\n", alunos[i].nome);
            printf("Idade: %d\n", alunos[i].idade);
            printf("Media: %.2f\n", alunos[i].media);

            if(alunos[i].aprovado){

                printf("Status: APROVADO\n");

            }else{

                printf("Status: REPROVADO\n");
            }

            encontrado = 1;
        }
    }

    if(!encontrado){

        printf("\nAluno nao encontrado.\n");
    }
}

void atualizarNotas(){

    int matricula;
    int i;

    limparTela();

    printf("\nDigite a matricula do aluno: ");
    scanf("%d", &matricula);

    limparBuffer();

    for(i = 0; i < qtd; i++){

        if(alunos[i].matricula == matricula){

             do {
                 printf("Nova nota 1: ");
                 scanf("%f", &alunos[qtd].nota1);
        
                 if (alunos[qtd].nota1 < 0.0 || alunos[qtd].nota1 > 10.0) {
                 printf("Erro: Nota invalida (digite entre 0.0 e 10.0).\n");
                }
            } while (alunos[qtd].nota1 < 0.0 || alunos[qtd].nota1 > 10.0);

    
            do {
                printf("Nova nota 2: ");
                scanf("%f", &alunos[qtd].nota2);
        
                if (alunos[qtd].nota2 < 0.0 || alunos[qtd].nota2 > 10.0) {
                printf("Erro: Nota invalida (digite entre 0.0 e 10.0).\n");
                }
            } while (alunos[qtd].nota2 < 0.0 || alunos[qtd].nota2 > 10.0);
            limparBuffer();

            alunos[i].media = calcularMedia(
                alunos[i].nota1,
                alunos[i].nota2
            );

            if(alunos[i].media >= 7){

                alunos[i].aprovado = 1;

            }else{

                alunos[i].aprovado = 0;
            }

            salvarArquivo();

            printf("\nNotas atualizadas com sucesso!\n");

            return;
        }
    }

    printf("\nAluno nao encontrado.\n");
}

void removerAluno(){

    int matricula;
    int i;
    int j;

    limparTela();

    printf("\nDigite a matricula do aluno: ");
    scanf("%d", &matricula);

    limparBuffer();

    for(i = 0; i < qtd; i++){

        if(alunos[i].matricula == matricula){

            for(j = i; j < qtd - 1; j++){

                alunos[j] = alunos[j + 1];
            }

            qtd--;

            salvarArquivo();

            printf("\nAluno removido com sucesso!\n");

            return;
        }
    }

    printf("\nAluno nao encontrado.\n");
}

void exibirAprovados() {
    int i;
    int encontrou = 0;

    limparTela();

    if (qtd == 0) {
        printf("\n========== ALUNOS APROVADOS ==========\n");
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    for (i = 0; i < qtd; i++) {
        if (alunos[i].aprovado) {
            if (!encontrou) {
                printf("\n========== ALUNOS APROVADOS ==========\n");
                encontrou = 1;
            }
            printf(
                "\n%s - Media: %.2f\n",
                alunos[i].nome,
                alunos[i].media
            );
        }
    }

    if (!encontrou) {
        printf("\nNenhum aluno aprovado.\n");
    }
}

void exibirReprovados() {
    int i;
    int encontrou = 0;

    limparTela();

    if (qtd == 0) {
        printf("\n========== ALUNOS APROVADOS ==========\n");
        printf("\nNenhum aluno cadastrado.\n");
        return;
    }

    for (i = 0; i < qtd; i++) {
        if (!alunos[i].aprovado) {
            if (!encontrou) {
                printf("\n========== ALUNOS REPROVADOS ==========\n");
                encontrou = 1;
            }
            printf(
                "\n%s - Media: %.2f\n",
                alunos[i].nome,
                alunos[i].media
            );
        }
    }

    if (!encontrou) {
        printf("\nNenhum aluno reprovado.\n");
    }
}

void menu(){

    printf("\n========== SISTEMA ESCOLAR ==========\n");
    printf("1 - Cadastrar Aluno\n");
    printf("2 - Listar Alunos\n");
    printf("3 - Buscar Aluno\n");
    printf("4 - Atualizar Notas\n");
    printf("5 - Remover Aluno\n");
    printf("6 - Exibir Aprovados\n");
    printf("7 - Exibir Reprovados\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}
void limparBuffer(){

    int c;

    while((c = getchar()) != '\n' && c != EOF);
}

void limparTela(){
    #ifdef _WIN32
        system("cls");
    #else 
         system("clear");
    #endif
}
void pausar(){
    printf("\nPressione enter para continuar...");
    getchar();

}
