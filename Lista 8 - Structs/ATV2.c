#include <stdio.h>
#include <string.h>

typedef struct{
    char telefone[30];
    char nome[50];
    char endereco[50];
} Dados;

int main(){
    Dados p[5], tmp;

    for(int i = 0; i < 5; i++){
        printf("\nNome da pessoa (%d): ", i+1);
        fgets(p[i].nome, sizeof(p[i].nome), stdin);
        p[i].nome[strcspn(p[i].nome, "\n")] = 0; // Remove a nova linha do final da string

        printf("Telefone da pessoa (%d): ", i+1);
        fgets(p[i].telefone, sizeof(p[i].telefone), stdin);
        p[i].telefone[strcspn(p[i].telefone, "\n")] = 0;

        printf("Endereco da pessoa (%d): ", i+1);
        fgets(p[i].endereco, sizeof(p[i].endereco), stdin);
        p[i].endereco[strcspn(p[i].endereco, "\n")] = 0;

    }

    //Ordenação por Bubble Sort
    for(int i = 0; i < 4; i++){
        for(int j = 0; j < 4; j++){
            if(strcmp(p[j].nome, p[j+1].nome) > 0){
                tmp = p[j];
                p[j] = p[j+1];
                p[j+1] = tmp;
            }
        }
    }
    printf("\nLista de contatos ordenada por nome:\n");
    for(int i = 0; i < 5; i++){
        printf("\nNome: %s\n", p[i].nome);
        printf("Telefone: %s\n", p[i].telefone);
        printf("Endereco: %s\n", p[i].endereco);
    }

    return 0;
}