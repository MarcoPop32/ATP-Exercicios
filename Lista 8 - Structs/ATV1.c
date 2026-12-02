//Estrutura contendo dados de uma pessoa

#include <stdio.h>

//Informação de endereço
typedef struct{
    char logradouro[50];
    int numero;
    char bairro[50];
    char complemento[30];
    char cep[15];
    char cidade[50];
    char uf[3];
}Endereco;

//Informações de contato
typedef struct{
    char nome[50];
    char telefone[3][20];
    Endereco endereco;
}Contato;