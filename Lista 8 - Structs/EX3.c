#include <stdio.h>

typedef struct{
    char nome[50];
    int quantidade;
    int estoque_minimo;
} Item;

Item movimenta(Item it, int delta);

void cadastrarItem(Item estoque[], int *n);

void listarEstoque(const Item estoque[], int n);

void registrarEntradaeSaida(Item estoque[], int total, int entrada);


int main(){
    Item estoque[50];
    int total = 0;
    int opcao;

    do{
        printf("\n=====CONTROLE DE ESTOQUE=====\n");
        printf("1. Cadastrar item\n");
        printf("2. Listar estoque\n");
        printf("3. Registrar entrada\n");
        printf("4. Registrar saída\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch(opcao){
            case 1:
            cadastrarItem(estoque, &total);
            break;

            case 2:
            listarEstoque(estoque, total);
            break;

            case 3:
            registrarEntradaeSaida(estoque, total, 1);
            break;

            case 4:
            registrarEntradaeSaida(estoque, total, 0);
            break;

            case 0:
            printf("Saindo do programa...\n");
            break;

            default:
            printf("Opção inválida.\n");
        }
    }while(opcao != 0);

    return 0;
}

Item movimenta(Item it, int delta){
    it.quantidade += delta;
    if(it.quantidade < 0){
        it.quantidade = 0;
    }
    return it;
}

void cadastrarItem(Item estoque[], int *n){
    if(*n >= 50){
        printf("Estoque cheio. Não é possível cadastrar mais itens.\n");
        return;
    }

    Item novoItem;
    printf("Digite o nome do item: ");
    scanf(" %[^\n]", novoItem.nome);

    do{
        printf("Digite a quantidade inicial: ");
        scanf("%d", &novoItem.quantidade);
        if(novoItem.quantidade < 0){
            printf("Quantidade inválida. Tente novamente.\n");
        }
    }while(novoItem.quantidade < 0);

    do{
        printf("Digite o estoque mínimo: ");
        scanf("%d", &novoItem.estoque_minimo);
        if(novoItem.estoque_minimo < 0){
            printf("Estoque mínimo inválido. Tente novamente.\n");
        }
    }while(novoItem.estoque_minimo < 0);

    estoque[*n] = novoItem;
    (*n)++;

    printf("Item cadastrado com sucesso!\n");

}

void listarEstoque(const Item estoque[], int n){
    if(n == 0){
        printf("Estoque vazio.\n");
        return ;
    }

    printf("\n=====ESTOQUE=====\n");
    for(int i = 0; i < n; i++){
        printf("[%d] %-20s | Quantidade: %d | Minímo: %d\n", i, estoque[i].nome, estoque[i].quantidade, estoque[i].estoque_minimo);

        if(estoque[i].quantidade < estoque[i].estoque_minimo){
            printf(" <- REPOR\n");
        }
        printf("\n");
    }

}

void registrarEntradaeSaida(Item estoque[], int total, int entrada){
    if(total == 0){
        printf("Estoque vazio.\n");
        return;
    }

    int idx, valor;
    listarEstoque(estoque, total);
    
    printf("Digite o índice do item(0 a %d): ", total - 1);
    scanf("%d", &idx);

    if(idx < 0 || idx >= total){
        printf("Índice inválido.\n");
        return;
    }

    printf("Quantidade da %s: ", entrada ? "entrada" : "saída");
    scanf("%d", &valor);
    if(valor < 0){
        printf("Digite um valor positivo.\n");
        return;
    }

    int delta = entrada ? valor : -valor;
    if(!entrada && estoque[idx].quantidade + delta < 0){
        printf("Aviso: saida maior que o estoque disponível. Estoque atual: %d\n", estoque[idx].quantidade);
    }

    estoque[idx] = movimenta(estoque[idx], delta);
    printf("Movimentação concluída. Nova quantidade de %s: %d\n", estoque[idx].nome, estoque[idx].quantidade);

}