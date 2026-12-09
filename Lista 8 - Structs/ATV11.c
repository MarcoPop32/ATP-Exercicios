//Sorteio de 5 cartas de um baralho de 52 cartas sem repetição, utilizando struct e função

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct{
    char const *naipe;
    char const *valor;
} Carta;

void criarBaralho(Carta baralho[52]);
void embaralhar(Carta baralho[52]);
void exibirCartas(const char *jogador, const Carta baralho[52], int inicio, int qtd);

int main(){
    Carta baralho[52];
    srand((unsigned)time(NULL));
    criarBaralho(baralho);
    embaralhar(baralho);
    exibirCartas("Jogador 1", baralho, 0, 5);
    exibirCartas("Jogador 2", baralho, 5, 5);

    return 0;

}

void criarBaralho(Carta baralho[52]){
    const char *valores[13] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    const char *naipes[4] = {"Copas", "Ouros", "Paus", "Espadas"};
    int k = 0;

    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 13; j++){
            baralho[k++] = (Carta){valores[j], naipes[i]};
        }
    }
}

void embaralhar(Carta baralho[52]){
    for(int i = 51; i > 0; i--){
        int j = rand() % (i+1);
        Carta temp = baralho[i];
        baralho[i] = baralho[j];
        baralho[j] = temp;   
    }
}

void exibirCartas(const char *jogador, const Carta baralho[52], int inicio, int qtd){
    printf("\n%s:\n", jogador);
    for(int i = inicio; i < inicio + qtd; i++){
        printf("%s de %s\n", baralho[i].valor, baralho[i].naipe);
    }
}