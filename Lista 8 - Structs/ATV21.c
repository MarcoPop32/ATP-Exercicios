//Programa que armazena filmes de vários diretores em struct

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define QTD 5

typedef struct{
    char nome[30];
    int ano, duracao;
} Filme;

typedef struct{
    char nome[30];
    int qtdFilmes;
    Filme *filmes;
} Diretor;

void lerDiretores(Diretor d[], int n);
void buscarDiretor(const Diretor d[], int n, const char *nome);
void liberarNome(Diretor d[], int n);

int main(){
    Diretor diretores[QTD];

    lerDiretores(diretores, QTD);

    char busca[21];
    while(1){
        printf("\nBuscar diretor (digite nada para sair): ");
        fgets(busca, sizeof(busca), stdin);
        busca[strcspn(busca, "\n")] = '\0';

        if(busca[0] == 0){
            break;
        }
    }
    buscarDiretor(diretores, QTD, busca);
    return 0;
}

void lerDiretores(Diretor d[], int n){
    for(int i = 0; i < n; i++){
        printf("\nDiretor %d - Nome: ", i+1);
        fgets(d[i].nome, sizeof(d[i].nome), stdin);
        d[i].nome[strcspn(d[i].nome, "\n")] = '\0';

        printf("Quantidade de filmes: ");
        scanf("%d", &d[i].qtdFilmes);
        getchar();

        d[i].filmes = (Filme *)malloc(d[i].qtdFilmes * sizeof(Filme));
        for(int j = 0; j < d[i].qtdFilmes; j++){
            printf(" Filme %d (nome, ano e duração): ", j+1);
            scanf("%29s %d %d", d[i].filmes[j].nome, &d[i].filmes[j].ano, &d[i].filmes[j].duracao);
            getchar();
        }
    }
}

void buscarDiretor(const Diretor d[], int n, const char *nome){
    int achou = 0;
    for(int i = 0; i < n; i++){
        if(strcmp(d[i].nome, nome) == 0){
            achou = 1;
            
            printf(" Filmes de %s:\n", d[i].nome);
            for(int j = 0; j < d[i].qtdFilmes; j++){
                printf(" -%s (%d, %d min)\n", d[i].filmes[j].nome, d[i].filmes[j].ano, d[i].filmes[j].duracao);
            }
        }
    }
    if(!achou){
        printf("Diretor não encontrado.\n");
    }
}

void liberarNome(Diretor d[], int n){
    for(int i = 0; i < n; i++){
        free(d[i].filmes);
    }
}