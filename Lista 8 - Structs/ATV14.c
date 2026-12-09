//Programa de busca de livros com base em uma struct 

#include <stdio.h>
#include <string.h>

typedef struct{
    char titulo[30];
    char autor[15];
    int ano;
} Livro;

void cadastrarLivros(Livro livros[], int n);
void buscarLivro(Livro livros[], int n, const char *titulo);

int main(){
    int n;

    printf("Digite a quantidade de livros a serem cadastrados: ");
    scanf("%d", &n);

    Livro livros[n];

    cadastrarLivros(livros, n);

    char tituloBusca[30];

    printf("\nDigite o título do livro a ser buscado: ");
    scanf(" %[^\n]", tituloBusca);
    buscarLivro(livros, n, tituloBusca);

    return 0;

}

void cadastrarLivros(Livro livros[], int n){
    for(int i = 0; i < n; i++){
        printf("\nLivro %d\n", i+1);
        printf("Título: ");
        scanf(" %[^\n]", livros[i].titulo);

        printf("Autor: ");
        scanf(" %[^\n]", livros[i].autor);

        printf("Ano: ");
        scanf("%d", &livros[i].ano);
    }
}

void buscarLivro(Livro livros[], int n, const char *titulo){
    int achou = 0;

    for(int i = 0; i < n; i++){
        if(strcmp(livros[i].titulo, titulo) == 0){
            printf("\nLivro encontrado:\n");
            printf("Título: %s\n", livros[i].titulo);
            printf("Autor: %s\n", livros[i].autor);
            printf("Ano: %d\n", livros[i].ano);
            achou = 1;
            
        }
    }
    if(!achou){
        printf("\nLivro não encontrado.\n");
    }
}
