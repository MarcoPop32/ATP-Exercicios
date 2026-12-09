//Estrutura de banda de música

#include <stdio.h>

typedef struct{
    char nome[50];
    char tipo[30];
    int integrantes;
    int ranking;
} Banda;

void lerBanda(Banda *b);
void imprimirBanda(const Banda *b);


int main(){
    Banda b;
    lerBanda(&b);
    imprimirBanda(&b);

    return 0;
}

void lerBanda(Banda *b){
    printf("Nome da banda: ");
    scanf("%49[^\n]", b->nome);
    getchar(); // Limpar o buffer do teclado

    printf("Tipo de música: ");
    scanf("%29[^\n]", b->tipo);
    getchar(); // Limpar o buffer do teclado

    printf("Número de integrantes: ");
    scanf("%d", &b->integrantes);
    getchar(); // Limpar o buffer do teclado

    printf("Ranking da banda: ");
    scanf("%d", &b->ranking);
    getchar(); // Limpar o buffer do teclado
}

void imprimirBanda(const Banda *b){
    printf("\nNome da banda: %s\n", b->nome);
    printf("Tipo de música: %s\n", b->tipo);
    printf("Número de integrantes: %d\n", b->integrantes);
    printf("Ranking da banda: %d\n", b->ranking);
}