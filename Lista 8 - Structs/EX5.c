#include <stdio.h>

typedef enum{
    RECEBIDO,
    PREPARANDO,
    SAIU_PARA_ENTREGA,
    ENTREGUE,
    CANCELADO
} Status;

typedef struct{
    char nome[50];
    int numero;
    float valor;
    Status status;
} Pedido;

const char *nome_Status(Status s);

Pedido lerPedido();

Pedido avanca(Pedido p);

Pedido cancela(Pedido p);

void imprimirPedido(Pedido p);

int main(){
    Pedido p = lerPedido();
    int acao;

    do{
        printf("\n-----PEDIDO ATUAL-----\n");
        imprimirPedido(p);

        printf("\n1- Avancar Status\n2- Cancelar Pedido\n0- Sair\nEscolha uma ação: ");
        printf(">");
        scanf("%d", &acao);

        if(acao == 1){
            Status antes = p.status;
            p = avanca(p);
            if(p.status == antes){
                printf("Não é possível avançar mais o status do pedido.\n"); 
            }
        }else if(acao == 2){
            Status antes = p.status;
            p = cancela(p);
            if(p.status == antes){
                printf("Não é possível cancelar o pedido (Pedido já saiu para entrega).\n");
            }
        }else if(acao != 0){
            printf("Ação inválida. Tente novamente.\n");
        }
    }while(acao != 0);

    return 0;
}

const char *nome_Status(Status s){
    switch(s){
        case RECEBIDO: return "Recebido";
        case PREPARANDO: return "Preparando";
        case SAIU_PARA_ENTREGA: return "Saiu para Entrega";
        case ENTREGUE: return "Entregue";
        case CANCELADO: return "Cancelado";
        default: return "Status Desconhecido";
    }
}

Pedido lerPedido(){
    Pedido p;
    printf("Digite o nome do cliente: ");
    fgets(p.nome, sizeof(p.nome), stdin);

    printf("Digite o número do pedido: ");
    scanf("%d", &p.numero);

    printf("Digite o valor do pedido: ");
    scanf("%f", &p.valor);

    p.status = RECEBIDO;
    return p;
}

Pedido avanca(Pedido p){
    if(p.status == RECEBIDO || p.status == PREPARANDO || p.status == SAIU_PARA_ENTREGA){
        p.status++;
    }
    return p;
}

Pedido cancela(Pedido p){
    if(p.status == RECEBIDO || p.status == PREPARANDO){
        p.status = CANCELADO;
    }
    return p;
}

void imprimirPedido(Pedido p){
    printf("Pedido #%d | Cliente: %s | Valor: R$%.2f | Status: %s\n", p.numero, p.nome, p.valor, nome_Status(p.status));
}






