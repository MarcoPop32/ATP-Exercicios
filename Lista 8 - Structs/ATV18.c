//Gerenciamento de estoque de mercado feito em struct

#include <stdio.h>
#define QTD 5

typedef struct{
    int codigo;
    char nome[15];
    float preco;
    int qtd;
} Produto;

void lerProduto(Produto p[], int n);
int localizarProduto(const Produto p[], int n, int codigo);
void processarPedido(Produto p[], int n, int codigo, int qtd);

int main(){
    Produto p[QTD];

    lerProduto(p, QTD);

    int codigo, qtd;

    while(printf("\nDigite o código do produto (0 para sair): "), scanf("%d", &codigo), codigo > 0){
        printf("Digite a quantidade desejada: ");
        scanf("%d", &qtd);

        processarPedido(p, QTD, codigo, qtd);
    }

    return 0;
}

void lerProduto(Produto p[], int n){
    for(int i = 0; i < n; i++){
        printf("\nProduto %d\n", i+1);
        printf("Código: ");
        scanf("%d", &p[i].codigo);

        printf("Nome: ");
        scanf("%s", p[i].nome);

        printf("Preço: ");
        scanf("%f", &p[i].preco);

        printf("Quantidade em estoque: ");
        scanf("%d", &p[i].qtd);
    }
}

int localizarProduto(const Produto p[], int n, int codigo){
    for(int i = 0; i < n; i++){
        if(p[i].codigo == codigo){
            return i;
        }
    }
    return -1;
}

void processarPedido(Produto p[], int n, int codigo, int qtd){
    int index = localizarProduto(p, n, codigo);

    if(index == -1){
        printf("Erro: Produto não encontrado.\n");
        return;
    }else if(qtd <= 0){
        printf("Erro: Quantidade inválida.\n");
        return;
    }else if(p[index].qtd < qtd){
        printf("Erro: Quantidade em estoque insuficiente. Estoque atual: %d\n", p[index].qtd);
        return;
    }else{
        p[index].qtd -= qtd;
        printf("Pedido processado com sucesso. Estoque restante do produto %s: %d\n", p[index].nome, p[index].qtd);
    }
}