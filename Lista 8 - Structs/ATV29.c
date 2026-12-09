//Parte 4 da estrutura de bandas, com busca através do tipo de música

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
void buscarBanda(const Banda b[], int n, char tipoMusica[]);

int main(){
    Banda bandas[QTD];

    lerBanda(bandas, QTD);

    char tipoMusica[30];

    printf("\nDigite o tipo de música para buscar: ");
    scanf("%29[^\n]", tipoMusica);
    buscarBanda(bandas, QTD, tipoMusica);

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

void buscarBanda(const Banda B[], int n, char tipoMusica[]){
    int achou = 0;
    printf("\nBandas do tipo de música '%s':\n", tipoMusica);
    for(int i = 0; i < n; i++){
        if(strcmp(B[i].tipo, tipoMusica) == 0){ //Função para comparar as strings 
            printf(" %s | Número de integrantes: %d | Ranking: %d\n", B[i].nome, B[i].integrantes, B[i].ranking);
            achou = 1;
        }
    }
    if(!achou){
        printf("Nenhuma banda encontrada para o tipo de música '%s'.\n", tipoMusica);
    }
}