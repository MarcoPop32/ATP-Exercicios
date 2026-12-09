//Programa em struct com dados de estudante, com exibição de nome e nível de cada aluno

#include <stdio.h>
#include <string.h>

#define N 5

typedef struct{
    char nome[15];
    float notas[3];
    float media_final;
    int nivel;
} Aluno;

void registrarAlunos(Aluno alunos[], int n);
float mediaTurma(Aluno alunos[], int n);
void nivelAluno(Aluno alunos[], int n, float mediaGeral);


int main(){
    Aluno alunos[N];

    registrarAlunos(alunos, N);

    float mediaGeral = mediaTurma(alunos, N);

    nivelAluno(alunos, N, mediaGeral);

    printf("\n========LISTA DE ALUNOS========\n");
    for(int i = 0; i < N; i++){
        printf("Nome: %s, Nível: %d\n", alunos[i].nome, alunos[i].nivel);
    }

    return 0;
}

void registrarAlunos(Aluno alunos[], int n){
    for(int i = 0; i < n; i++){
        printf("\nAluno %d\n", i+1);
        printf("Nome: ");
        scanf("%s", alunos[i].nome);

        printf("Digite as 3 notas do aluno:\n");
        for(int j = 0; j < 3; j++){
            printf("Nota %d: ", j+1);
            scanf("%f", &alunos[i].notas[j]);
        }
    }
}

float mediaTurma(Aluno alunos[], int n){
    float soma = 0.0f;

    for(int i = 0; i < n; i++){
        float somaNota = 0.0f;
        for(int j = 0; j < 3; j++){
            somaNota += alunos[i].notas[j];
        }
        alunos[i].media_final = somaNota / 3.0f;
        soma += alunos[i].media_final;
    }

    return soma / n;
}

void nivelAluno(Aluno alunos[], int n, float mediaGeral){
    for(int i = 0; i < n; i++){
        alunos[i].nivel = (mediaGeral > 0) ? (int)(5.0f*alunos[i].media_final / mediaGeral) : 0;
    }
}


