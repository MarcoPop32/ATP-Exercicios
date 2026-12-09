//Parte 5 da estrutura de bandas, agora com função de encontrar se está entre seus favoritos

#include <stdio.h>
#include <string.h>

#define QTD 5

typedef struct{
    char nome[50];
    char tipo[30];
    int integrantes;
    int ranking;
} Banda;

void lerBanda(Banda b[], int n);
int verificarFavorito(const Banda b[], int n, const char *nomeBanda);

int main(){
    Banda bandas[QTD];

    lerBanda(bandas, QTD);

    char nomeBanda[50];
    printf("\nDigite o nome da banda para verificar se está entre seus favoritos: ");
    scanf("%49[^\n]", nomeBanda);

    if(verificarFavorito(bandas, QTD, nomeBanda)){
        printf("A banda '%s' está entre seus favoritos!\n", nomeBanda);
    } else {
        printf("A banda '%s' não está entre seus favoritos.\n", nomeBanda);
    }

    return 0;
}

void lerBanda(Banda b[], int n){
    for(int i = 0; i < n; i++){
        printf("\nBanda %d - Nome: ", i+1);
        scanf("%49[^\n]", b[i].nome);
        getchar(); // Limpar o buffer do teclado

        printf(" Tipo de música: ");
        scanf("%29[^\n]", b[i].tipo);
        getchar(); // Limpar o buffer do teclado

        printf(" Número de integrantes: ");
        scanf("%d", &b[i].integrantes);
        getchar(); // Limpar o buffer do teclado

        printf(" Ranking da banda: ");
        scanf("%d", &b[i].ranking);
        getchar(); // Limpar o buffer do teclado
    }
}

int verificarFavorito(const Banda b[], int n, const char *nomeBanda){
    for(int i = 0; i < n; i++){
        if(strcmp(b[i].nome, nomeBanda) == 0){
            return 1; // Banda encontrada
        }
    }
    return 0; // Banda não encontrada
}