#include <stdio.h>

typedef struct{
    int codigo;
    char nome[50];
    float preco;
} Produto;

void mostrarCardapio(const Produto cardapio[], int n);

int indiceBarato(const Produto cardapio[], int n);

int buscarCodigo(const Produto cardapio[], int n, int codigo);

float processarPedido(const Produto cardapio[], int n);

int main(){
    Produto cardapio[5] = {
        {101, "Misto Quente", 5.00},
        {102, "Kikão", 5.00},
        {201, "Suki", 3.50},
        {202, "Coca-Cola", 4.00},
        {301, "Fatia de Bolo", 3.50}
    };

    mostrarCardapio(cardapio, 5);

    int indiceMaisBarato = indiceBarato(cardapio, 5);
    printf("Produto mais barato: %s - R$ %.2f\n", cardapio[indiceMaisBarato].nome, cardapio[indiceMaisBarato].preco);

    float totalPedido = processarPedido(cardapio, 5);
    printf("Total do pedido: R$ %.2f\n", totalPedido);

    return 0;
}

void mostrarCardapio(const Produto cardapio[], int n){
    printf("------CARDÁPIO------\n");
    for(int i = 0; i < n; i++){
        printf("Código: %d | Produto: %s | Preço: R$ %.2f\n", cardapio[i].codigo, cardapio[i].nome, cardapio[i].preco);
    }
}

int indiceBarato(const Produto cardapio[], int n){
    int indiceMaisBarato = 0;
    for(int i = 1; i < n; i++){
        if(cardapio[i].preco < cardapio[indiceMaisBarato].preco){
            indiceMaisBarato = i;
        }
    }
    return indiceMaisBarato;
}

int buscarCodigo(const Produto cardapio[], int n, int codigo){
    for(int i = 0; i < n; i++){
        if(cardapio[i].codigo == codigo){
            return i;
        }
    }
    return -1; // Código não encontrado
}

float processarPedido(const Produto cardapio[], int n){
    float total = 0.0;
    int codigo, quantidade;

    while(1){
        printf("Digite o código do produto (ou -1 para finalizar): ");
        scanf("%d", &codigo);
        if(codigo == -1){
            break;
        }

        int indice = buscarCodigo(cardapio, n, codigo);
        if(indice != -1){
            printf("Digite a quantidade: ");
            scanf("%d", &quantidade);
            total += cardapio[indice].preco * quantidade;
        } else {
            printf("Código inválido. Tente novamente.\n");
        }
    }

    return total;
}