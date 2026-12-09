//Programa feito em struct para filtrar os carros com menor preço

#include <stdio.h>

typedef struct{
    char marca[15];
    int ano;
    float preco;
} Carro;


void registrarCarro(Carro carros[], int n);
void filtrarCarros(Carro carros[], int n, float limite);

int main(){
    int n;

    printf("Digite a quantidade de carros a serem registrados: ");
    scanf("%d", &n);

    Carro carros[n];

    registrarCarro(carros, n);

    float limite;
    while(printf("\nPreço limite (0 para sair): "), scanf("%f", &limite), limite > 0){
        filtrarCarros(carros, n, limite);
    }

    return 0;
}

void registrarCarro(Carro carros[], int n){
    for(int i = 0; i < n; i++){
        printf("\nCarro %d\n", i+1);
        printf("Marca: ");
        scanf("%s", carros[i].marca);

        printf("Ano: ");
        scanf("%d", &carros[i].ano);

        printf("Preço: ");
        scanf("%f", &carros[i].preco);

    }
}

void filtrarCarros(Carro carros[], int n, float limite){
    int achou = 0;
    printf("\nCarros com preço menor que %.2f:\n", limite);

    for(int i = 0; i < n; i++){
        if(carros[i].preco < limite){
            printf("Marca: %s, Ano: %d, Preço: %.2f\n", carros[i].marca, carros[i].ano, carros[i].preco);
            achou = 1;
        }
    }
    if(!achou){
        printf("Nenhum carro encontrado com preço menor que %.2f\n", limite);
    }
}

