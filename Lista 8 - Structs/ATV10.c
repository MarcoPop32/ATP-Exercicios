// Leitura dos dados de 10 alunos, com a média armazenada em 2 vetores de aprovados e reprovados

#include <stdio.h>
#include <string.h>

#define MAX_ALUNOS 10
#define TAM_NOME 50

typedef struct {
    char nome[TAM_NOME];
    int matricula;
    float media;
} Aluno;

void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void leituraDados(Aluno alunos[], int n);
void separarAlunos(Aluno alunos[], int n, Aluno aprovados[], Aluno reprovados[]);

int main(void) {
    Aluno alunos[MAX_ALUNOS], aprovados[MAX_ALUNOS], reprovados[MAX_ALUNOS];
    int n = MAX_ALUNOS;

    leituraDados(alunos, n);
    separarAlunos(alunos, n, aprovados, reprovados);

    return 0;
}

void leituraDados(Aluno alunos[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nDigite o nome do aluno %d: ", i + 1);

        if (i > 0) {
            limpaBuffer();
        }

        if (fgets(alunos[i].nome, sizeof(alunos[i].nome), stdin) != NULL) {
            alunos[i].nome[strcspn(alunos[i].nome, "\n")] = '\0';
        }

        printf("Digite a matrícula do aluno %d: ", i + 1);
        scanf("%d", &alunos[i].matricula);

        printf("Digite a média do aluno %d: ", i + 1);
        scanf("%f", &alunos[i].media);
    }
}

void separarAlunos(Aluno alunos[], int n, Aluno aprovados[], Aluno reprovados[]) {
    int totalAprovados = 0, totalReprovados = 0;

    for (int i = 0; i < n; i++) {
        if (alunos[i].media >= 5.0f) {
            aprovados[totalAprovados] = alunos[i];
            totalAprovados++;
        } else {
            reprovados[totalReprovados] = alunos[i];
            totalReprovados++;
        }
    }

    printf("\n============== LISTA DOS ALUNOS APROVADOS E REPROVADOS ==============\n");

    printf("\n--- APROVADOS ---\n");
    for (int i = 0; i < totalAprovados; i++) {
        printf("Nome: %s || Matrícula: %d || Média: %.2f || Situação: APROVADO\n",
               aprovados[i].nome, aprovados[i].matricula, aprovados[i].media);
    }

    printf("\n--- REPROVADOS ---\n");
    for (int i = 0; i < totalReprovados; i++) {
        printf("Nome: %s || Matrícula: %d || Média: %.2f || Situação: REPROVADO\n",
               reprovados[i].nome, reprovados[i].matricula, reprovados[i].media);
    }
}