//Programa para armazenar livros de receitas em 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QTD 5

typedef struct{
    char nome[25];
    int qtd;
} Ingrediente;

typedef struct{
    char nome[25];
    int qtdIn;
    Ingrediente *ingredientes;
} Receita;

void lerReceitas(Receita r[], int n);
void buscarReceita(const Receita r[], int n, const char *nome);
void liberarReceitas(Receita r[], int n);

int main(){
    Receita livro[QTD];

    lerReceitas(livro, QTD);

    char busca[26]; 
    while(1){
        printf("\nBuscar receita (não digite nada caso queira sair): ");
        fgets(busca, sizeof(busca), stdin);
        busca[strcspn(busca, "\n")] = '\0';
        if(busca[0] == '\0'){
            break;
        }   
        buscarReceita(livro, QTD, busca);
    }
    liberarReceitas(livro, QTD);
    return 0;
}

void lerReceitas(Receita r[], int n){
    for(int i = 0; i < n; i++){
        printf("\nReceita %d - Nome: ", i+1);
        fgets(r[i].nome, sizeof(r[i].nome), stdin);
        r[i].nome[strcspn(r[i].nome, "\n")] = '\0';

        printf("Quantidade de ingredientes: ");
        scanf("%d", &r[i].qtdIn);
        getchar();
        r[i].ingredientes = (Ingrediente *)malloc(r[i].qtdIn * sizeof(Ingrediente));

        for(int j = 0; j < r[i].qtdIn; j++){
            printf(" Ingrediente %d (nome e quantidade): ", j+1);
            scanf("%25s %f", r[i].ingredientes[j].nome, &r[i].ingredientes[j].qtd);
            getchar();
        }
    }
}

void buscarReceita(const Receita r[], int n, const char *nome){
    int achou = 0;
    for(int i = 0; i < n; i++){
        if(strcmp(r[i].nome, nome) == 0){
            printf("\nReceita encontrada: %s\n", r[i].nome);
            printf("Ingredientes:\n");
            for(int j = 0; j < r[i].qtdIn; j++){
                printf(" - %s: (%.1f)\n", r[i].ingredientes[j].nome, r[i].ingredientes[j].qtd);
            }
        }
    }
    if(!achou){
        printf("Receita não encontrada.\n");
    }
}

void liberarReceitas(Receita r[], int n){
    for(int i = 0; i < n; i++){
        free(r[i].ingredientes);
    }
}