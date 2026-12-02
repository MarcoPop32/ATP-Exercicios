//Estrutura de dados contendo informações dos alunos no curso de Programação

#include <stdio.h>

typedef struct{
    int matricula;
    char nome[50];
    float n1, n2, n3;
} Aluno;


void cadastroAluno(Aluno *a);

int calculoMedia(const Aluno *a);

int maioremenorMedia(const Aluno turma[], int qtd, int *maior, int *menor);

void situacaoAluno(const Aluno *a);

int main(){
    Aluno turma[5];
    int maior, menor;

    for(int i = 0; i < 5; i++){
        printf("\nCadastro do aluno %d:\n", i+1);
        cadastroAluno(&turma[i]);
    }

    printf("\nMaior nota da primeira prova: %d\n", maioremenorMedia(turma, 5, &maior, &menor));

    printf("Aluno com maior média: %s\n (Nota: %d)\n Aluno com menor média: %s\n (Nota: %d)\n", turma[maior].nome, calculoMedia(&turma[maior]), turma[menor].nome, calculoMedia(&turma[menor]));

    printf("\nSituação dos alunos:\n");
    for(int i = 0; i < 5; i++){
        situacaoAluno(&turma[i]);
    }

    return 0;
}

void cadastroAluno(Aluno *a){
    printf("Digite a matricula do aluno: ");
    scanf("%d", &a->matricula);

    printf("Digite o nome do aluno: ");
    scanf(" %[^\n]", a->nome);

    printf("Digite a nota da 1°, 2° e 3° prova: ");
    do{
        scanf("%f %f %f", &a->n1, &a->n2, &a->n3);
        if(a->n1 < 0 || a->n1 > 10 || a->n2 < 0 || a->n2 > 10 || a->n3 < 0 || a->n3 > 10){
            printf("Notas inválidas! Digite novamente (0 a 10): ");
        }
    }while(a->n1 < 0 || a->n1 > 10 || a->n2 < 0 || a->n2 > 10 || a->n3 < 0 || a->n3 > 10);
    
}

int calculoMedia(const Aluno *a){
    return (a->n1 + a->n2 + a->n3) / 3;
}

int maioremenorMedia(const Aluno turma[], int qtd, int *maior, int *menor){
    *maior = 0;
    *menor = 0;

    for(int i = 1; i < qtd; i++){
        if(calculoMedia(&turma[i]) > calculoMedia(&turma[*maior])){
            *maior = i;
        }
        if(calculoMedia(&turma[i]) < calculoMedia(&turma[*menor])){
            *menor = i;
        }
    }

    return turma[*maior].n1;
}

void situacaoAluno(const Aluno *a){
    int media = calculoMedia(a);
    printf("\nAluno: %s\n", a->nome);
    printf("Matricula: %d\n", a->matricula);
    printf("Media: %d\n", media);

    if(media >= 6){
        printf("Situacao: Aprovado\n");
    }else{
        printf("Situacao: Reprovado\n");
    }
}