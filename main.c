#include <stdio.h>

#include "aluno.h"
#include "arquivo.h"

int main(){

    int opcao;

    carregarArquivo();

    do{
        limparTela();
        menu();

        scanf("%d", &opcao);

        limparBuffer();

        switch(opcao){

            case 1:
                cadastrarAluno();
                pausar();
                break;

            case 2:
                listarAlunos();
                pausar();
                break;

            case 3:
                buscarAluno();
                pausar();
                break;

            case 4:
                atualizarNotas();
                pausar();
                break;

            case 5:
                removerAluno();
                pausar();
                break;

            case 6:
                exibirAprovados();
                pausar();
                break;

            case 7:
                exibirReprovados();
                pausar();
                break;

            case 0:
                printf("\nEncerrando sistema...\n");
                break;

            default:
                printf("\nOpcao invalida.\n");
        }

    }while(opcao != 0);

    return 0;
}
