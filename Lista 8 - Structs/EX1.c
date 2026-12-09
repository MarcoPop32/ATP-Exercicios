#include <stdio.h>

typedef struct{
    char nome[50];
    int nota[3];
    int matricula;
} Aluno;

 Aluno ler_Aluno();

 float media_Aluno(Aluno aluno);

 void imprimir_ficha(Aluno aluno);

 int main(){
    Aluno aluno = ler_Aluno();
    imprimir_ficha(aluno);
    return 0;
 }

 Aluno ler_Aluno(){
    Aluno aluno;
    printf("Digite o nome do aluno: ");
    fgets(aluno.nome, sizeof(aluno.nome), stdin);

    printf("Digite a matrícula do aluno: ");
    scanf("%d", &aluno.matricula);
    while(getchar() != '\n');

    printf("Digite as notas do aluno: ");
    for(int i = 0; i < 3; i++){
        scanf("%d", &aluno.nota[i]);
        while(getchar() != '\n');
    }

    return aluno;
 }

    float media_Aluno(Aluno aluno){
        int soma = 0;
        for(int i = 0; i < 3; i++){
            soma += aluno.nota[i];
        }
        return (float)soma / 3;
    }

    void imprimir_ficha(Aluno aluno){
        printf("Nome: %s", aluno.nome);
        printf("Matrícula: %d\n", aluno.matricula);
        printf("Notas: ");
        for(int i = 0; i < 3; i++){
            printf("%d ", aluno.nota[i]);
        }
        printf("\nMédia: %.2f\n", media_Aluno(aluno));

        if(media_Aluno(aluno) >= 6.0){
            printf("Situação: Aprovado\n");
        } else {
            printf("Situação: Reprovado\n");
        }
    }