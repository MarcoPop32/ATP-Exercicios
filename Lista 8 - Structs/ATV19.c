//Controle de fluxo de voos entre os aeroportos feito em struct

#include <stdio.h>
#define V 5
#define A 5

typedef struct{
    int origem, destino;
} Voo;

typedef struct{
    int codigo, saida, chegada;
} Aeroporto;

void inicializarAeroportos(Aeroporto aero[], int n);
void registrarVoos(Voo voos[], int nVoos, int nAero);
void contabilizarFluxo(const Voo voos[], int nVoos, Aeroporto aero[]);
void imprimirFluxo(const Aeroporto aero[], int n);

int main(){
    Voo voos[V];
    Aeroporto aero[A];

    inicializarAeroportos(aero, A);
    registrarVoos(voos, V, A);
    contabilizarFluxo(voos, V, aero);
    imprimirFluxo(aero, A);

    return 0;
}

void inicializarAeroportos(Aeroporto aero[], int n){
    for(int i = 0; i < n; i++){
        aero[i] = (Aeroporto){i, 0, 0};
    }
}

void registrarVoos(Voo voos[], int nVoos, int nAero){
    for(int i = 0; i < nVoos; i++){
        do{
            printf("Voo %d - Origem e Destino (0 a %d): ", i+1, nAero-1);
            scanf("%d %d", &voos[i].origem, &voos[i].destino);
        }while(voos[i].origem < 0 || voos[i].origem >= nAero || voos[i].destino < 0 || voos[i].destino >= nAero);
    }
}

void contabilizarFluxo(const Voo voos[], int nVoos, Aeroporto aero[]){
    for(int i = 0; i < nVoos; i++){
        aero[voos[i].origem].saida++;
        aero[voos[i].destino].chegada++;
    }
}

void imprimirFluxo(const Aeroporto aero[], int n){
    printf("\n---------FLUXO POR AEROPORTO---------\n");
    for(int i = 0; i < n; i++){
        printf("Aeroporto %d - Saídas: %d, Chegadas: %d\n", aero[i].codigo, aero[i].saida, aero[i].chegada);
    }
}