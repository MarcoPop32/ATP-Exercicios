//Estrutura de dados de alunos da turma do curso de Métodos e Técnicas de Programação

#include <stdio.h>
#include <string.h>

#define QTD 5

typedef struct{
    char nome[50];
    int matricula;
    float n1, n2, n3;
} Aluno;

void lerAlunos(Aluno a[], int n);
float calcularMedia(Aluno a);
void maiorEmenor(const Aluno a[], int n, int *iP1, int *iMax, int *iMin);
void resultado(const Aluno a[], int n);

int main(){
    Aluno alunos[QTD];
    int iP1, iMax, iMin;

    lerAlunos(alunos, QTD);
    maiorEmenor(alunos, QTD, &iP1, &iMax, &iMin);
    
    printf("\nMaior nota da primeira prova: %s | Maior Media: %s | Menor Media: %s\n", alunos[iP1].nome, alunos[iMax].nome, alunos[iMin].nome);
    resultado(alunos, QTD);

    return 0;
}

void lerAlunos(Aluno a[], int n){
    for(int i = 0; i < n; i++){
        printf("\nAluno %d - Nome: ", i+1);
        fgets(a[i].nome, sizeof(a[i].nome), stdin);
        a[i].nome[strcspn(a[i].nome, "\n")] = '\0';

        printf(" Matricula: ");
        scanf("%d", &a[i].matricula);
        getchar();

        printf(" Notas (N1, N2, N3): ");
        scanf("%f %f %f", &a[i].n1, &a[i].n2, &a[i].n3);
        getchar();
    }
}

float calcularMedia(Aluno a){
    return (a.n1 + a.n2 + a.n3) / 3.0f;
}

void maiorEmenor(const Aluno a[], int n, int *iP1, int *iMax, int *iMin){
    if(n <= 0) return;

    *iP1 = 0;
    *iMax = 0;
    *iMin = 0;
    
    for(int i = 1; i < n; i++){
        if(a[i].n1 > a[*iP1].n1){
            *iP1 = i;
        }
        if(calcularMedia(a[i]) > calcularMedia(a[*iMax])){
            *iMax = i;
        }
        if(calcularMedia(a[i]) < calcularMedia(a[*iMin])){
            *iMin = i;
        }
    }
}

void resultado(const Aluno a[], int n){
    for(int i = 0; i < n; i++){
        float m = calcularMedia(a[i]);
        printf("%s (%.2f): %s\n", a[i].nome, m, (m >= 6.0f) ? "Aprovado" : "Reprovado");
    }
}