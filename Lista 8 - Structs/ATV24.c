#include <stdio.h>
#include <string.h>

typedef struct{
    char nome[50];
    int idade;
    char endereco[100];
} Dados;

void lerDados(Dados *p);
void imprimirDados(const Dados *p);

int main(){
    Dados d;
    lerDados(&d);
    imprimirDados(&d);

    return 0;
}

void lerDados(Dados *p){
    printf("Nome: ");
    scanf("%49[^\n]", p->nome);

    printf("Idade: ");
    scanf("%d", &p->idade);
    getchar(); // Limpar o buffer do teclado

    printf("Endereco: ");
    scanf("%99[^\n]", p->endereco);
    getchar(); // Limpar o buffer do teclado

}

void imprimirDados(const Dados *p){
    printf("\nNome: %s\n", p->nome);
    printf("Idade: %d\n", p->idade);
    printf("Endereco: %s\n", p->endereco);
}