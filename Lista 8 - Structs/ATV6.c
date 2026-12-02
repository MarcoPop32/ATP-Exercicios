//Cadastro de alunos com structs

#include <stdio.h>

typedef struct{
    char nome[50];
    int matricula;
    char curso[30];
} Aluno;

void cadastroAluno(Aluno *a);

void exibirAluno(const Aluno *a);

int main(){
    Aluno turma[5];

    for(int i = 0; i < 5; i++){
        printf("\nCadastro do aluno %d:\n", i + 1);
        cadastroAluno(&turma[i]);
    }

    printf("\nExibindo os alunos cadastrados:\n");
    for(int i = 0; i < 5; i++){
        exibirAluno(&turma[i]);
    }

    return 0;
}

void cadastroAluno(Aluno *a){
    printf("Digite o nome do aluno: ");
    scanf(" %[^\n]", a->nome);
    printf("Digite a matricula do aluno: ");
    scanf("%d", &a->matricula);
    printf("Digite o curso do aluno: ");
    scanf(" %[^\n]", a->curso);
}

void exibirAluno(const Aluno *a){
    printf("\nNome: %s\n || Matricula: %d\n | Curso: %s\n", a->nome, a->matricula, a->curso);
}