#include <stdio.h>

typedef struct{
    int dia;
    int mes;
    int ano;
} Data;

typedef struct{
    char nome[50];
    char telefone[15];
    Data datanascimento;
} Contato;


Contato lerContato();

void listarAniversariante(const Contato v[], int n, int mes);

int main(){
    Contato agenda[100];
    int n, mes;

    printf("Digite a quantidade de contatos que deseja cadastrar: ");
    scanf("%d", &n);

    if(n < 1 || n > 100){
        printf("Quantidade de contatos inválida\n");
        return 1;
    }

    for(int i = 0; i < n; i++){
        printf("\nContato %d\n", i + 1);
        agenda[i] = lerContato();
    }

    printf("\nDigite o mês para buscar o aniversariante (1 a 12): ");
    scanf("%d", &mes);

    listarAniversariante(agenda, n, mes);

    return 0;
}

Contato lerContato(){
    Contato c;
    char linhaData[20];

    printf("Digite o nome do contato: ");
    fgets(c.nome, sizeof(c.nome), stdin);
    if(c.nome[0] == '\n') fgets(c.nome, sizeof(c.nome), stdin);

    printf("Digite o telefone do contato: ");
    fgets(c.telefone, sizeof(c.telefone), stdin);
    if(c.telefone[0] == '\n') fgets(c.telefone, sizeof(c.telefone), stdin);

    do{
        printf("Digite a data de nascimento (dd/mm/aaaa): ");
        scanf(" %19s", linhaData);
    }while(sscanf(linhaData, "%d/%d/%d", &c.datanascimento.dia, &c.datanascimento.mes, &c.datanascimento.ano) != 3);

    return c;
}

void listarAniversariante(const Contato v[], int n, int mes){
    int achou = 0;

    printf("\n=============ANIVERSARIANTES DO MES %d=============\n", mes);
    for(int i = 0; i < n; i++){
        if(v[i].datanascimento.mes == mes){
            printf("Nome: %s | Tel.: %s | Nascimento: %02d/%02d/%04d\n", v[i].nome, v[i].telefone, v[i].datanascimento.dia, v[i].datanascimento.mes, v[i].datanascimento.ano);
            achou = 1;
        }
    }
    if(!achou){
        printf("Nenhum aniversariante encontrado para o mês %d.\n", mes);
    }
}