//Parte 3 da estrutura de bandas, com busca por ranking

#include <stdio.h>

#define QTD 5

typedef struct{
    char nome[50];
    char tipo[30];
    int integrantes;
    int ranking;
} Banda;

void lerBanda(Banda b[], int n);
void exibirBanda(const Banda b[], int n);
void buscarPorRanking(const Banda b[], int n);

int main(){
    Banda bandas[QTD];

    lerBanda(bandas, QTD);
    exibirBanda(bandas, QTD);
    buscarPorRanking(bandas, QTD);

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

void exibirBanda(const Banda b[], int n){
    printf("\n---------- Lista de Bandas -----\n");
    for(int i = 0; i < n; i++){
        printf("\nBanda %d:\n", i+1);
        printf(" Nome: %s\n", b[i].nome);
        printf(" Tipo de música: %s\n", b[i].tipo);
        printf(" Número de integrantes: %d\n", b[i].integrantes);
        printf(" Ranking da banda: %d\n", b[i].ranking);
    }
}

void buscarPorRanking(const Banda b[], int n){
    int pos, achou = 0;

    printf("Posição no ranking (1 a 5): ");
    scanf("%d", &pos);

    for(int i = 0; i < n; i++){
        if(b[i].ranking == pos){
            printf("\nBanda encontrada:\n");
            printf(" Nome: %s\n", b[i].nome);
            printf(" Tipo de música: %s\n", b[i].tipo);
            printf(" Número de integrantes: %d\n", b[i].integrantes);
            printf(" Ranking da banda: %d\n", b[i].ranking);
            achou = 1;
            break;
        }
    }
    if(!achou){
        printf("\nNenhuma banda encontrada na posição %d do ranking.\n", pos);
    }
}
