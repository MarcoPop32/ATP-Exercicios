//Parte FINAL da estrutura de bandas, com junção de todas as funções anteriores 

#include <stdio.h> 
#include <string.h>

#define QTD 5

typedef struct{
    char nome[50];
    char tipo[30];
    int integrantes;
    int ranking;
} Banda;

int exibirMenu(void);
void lerBanda(Banda b[], int n);
void exibirBanda(const Banda b[], int n);
void buscarPorRanking(const Banda b[], int n);
void buscarPorTipo(const Banda b[], int n);
void verificarFavorito(const Banda b[], int n);

int main(){
    Banda bandas[QTD];

    int op, preenchido = 0;

    do{
        op = exibirMenu();
        if(op == 1){
            lerBanda(bandas, QTD);
            preenchido = 1;
        } else if(op >= 2 && op <= 5 && !preenchido){
            printf("Preencha o restante das bandas primeiro!\n");
        }else if(op == 2){
            exibirBanda(bandas, QTD);
        } else if(op == 3){
            buscarPorRanking(bandas, QTD);
        } else if(op == 4){
            buscarPorTipo(bandas, QTD);
        } else if(op == 5){
            verificarFavorito(bandas, QTD);
        }
    }while(op != 0);

    return 0;
}

int exibirMenu(void){
    int op;
    printf("\n--- Menu ---\n");
    printf("1. Preencher bandas\n");
    printf("2. Exibir bandas\n");
    printf("3. Buscar por ranking\n");
    printf("4. Buscar por tipo de música\n");
    printf("5. Verificar se uma banda está entre os favoritos\n");
    printf("0. Sair\n");
    printf("Escolha uma opção: ");
    scanf("%d", &op);
    getchar(); // Limpar o buffer do teclado
    return op;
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
            achou = 1;
        }
    }
    if(!achou){
        printf("Nenhuma banda encontrada para o ranking %d.\n", pos);
    }
}

void buscarPorTipo(const Banda b[], int n){
    char tipoMusica[30];
    int achou = 0;

    printf("\nDigite o tipo de música para buscar: ");
    scanf("%29[^\n]", tipoMusica);

    printf("\nBandas do tipo de música '%s':\n", tipoMusica);
    for(int i = 0; i < n; i++){
        if(strcmp(b[i].tipo, tipoMusica) == 0){
            printf(" %s | Número de integrantes: %d | Ranking: %d\n", b[i].nome, b[i].integrantes, b[i].ranking);
            achou = 1;
        }
    }
    if(!achou){
        printf("Nenhuma banda encontrada para o tipo de música '%s'.\n", tipoMusica);
    }
}

void verificarFavorito(const Banda b[], int n){
    char nomeBanda[50];   
    int achou = 0;

    printf("\nDigite o nome da banda para verificar se está entre seus favoritos: ");
    scanf("%49[^\n]", nomeBanda);

    for(int i = 0; i < n; i++){
        if(strcmp(b[i].nome, nomeBanda) == 0){
            printf("A banda '%s' está entre seus favoritos!\n", nomeBanda);
            achou = 1;
            break;
        }
    }
    if(!achou){
        printf("A banda '%s' não está entre seus favoritos.\n", nomeBanda);
    }
}