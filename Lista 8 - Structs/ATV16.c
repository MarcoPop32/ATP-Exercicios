//Agenda de compromissos

#include <stdio.h>
#include <string.h>

typedef struct{
    int dia, mes, ano;
} Data;

typedef struct{
    char compromisso[60];
    Data data;
} Compromisso;

void lerCompromisso(Compromisso c[], int n);
void listarporMesAno(const Compromisso c[], int n, int mes, int ano);

int main(){
    int n;

    printf("Digite a quantidade de compromissos: ");
    scanf("%d", &n);

    Compromisso c[n];

    lerCompromisso(c, n);

    int m, a;

    while(printf("\nDigite o mês para listar os compromissos do ano (0 para sair): "), scanf("%d", &m), m > 0){
        printf("Digite o ano: ");
        scanf("%d", &a);

        listarporMesAno(c, n, m, a);
    }

    return 0;
}

void lerCompromisso(Compromisso c[], int n){
    for(int i = 0; i < n; i++){
        printf("\nCompromisso %d\n", i+1);
        printf("Descrição:\n");

        do{
            fflush(stdin);
            if(fgets(c[i].compromisso, sizeof(c[i].compromisso), stdin) == NULL) {
                c[i].compromisso[0] = '\0';
                break;
            }
            c[i].compromisso[strcspn(c[i].compromisso, "\n")] = '\0';
        }while(c[i].compromisso[0] == '\0');

        printf("Data (dd/mm/aaaa): ");
        scanf("%d/%d/%d", &c[i].data.dia, &c[i].data.mes, &c[i].data.ano);
    }
}

void listarporMesAno(const Compromisso c[], int n, int mes, int ano){
    int achou = 0;

    printf("\nCompromissos para %02d/%04d:\n", mes, ano);
    for(int i = 0; i < n; i++){
        if(c[i].data.mes == mes && c[i].data.ano == ano){
            printf("Dia: %02d - %s\n", c[i].data.dia, c[i].compromisso);
            achou = 1;
        }
    }
    if(!achou){
        printf("Nenhum compromisso encontrado para %02d/%04d.\n", mes, ano);
    }
}