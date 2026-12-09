//Estrutura de cadastro com endereço e consulta sobre 5 pessoas

#include <stdio.h>
#include <string.h>

#define QTD 2

typedef struct{
    char rua[50];
    char bairro[20];
    char cidade[20];
    char estado[3];
    char cep[9];
} Endereco;

typedef struct{
    char nome[50], identidade[20], cpf[15], estadoCivil[20], telefone[20], sexo;
    Endereco end;
    float salario;
    int idade;
} Cadastro;

void limparBuffer(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

void lerCadastro(Cadastro c[], int n);
void mostrarmaisVelho(const Cadastro c[], int n);
void listarMasculino(const Cadastro c[], int n);
void listarSalarioAlto(const Cadastro c[], int n, float minimo);
void buscarporIdentidade(const Cadastro c[], int n, const char *identidade);

int main(){
    Cadastro pessoas[QTD];
    char idBusca[20];

    lerCadastro(pessoas, QTD);
    mostrarmaisVelho(pessoas, QTD);
    listarMasculino(pessoas, QTD);
    listarSalarioAlto(pessoas, QTD, 1000.0f);

    printf("\nBuscar por identidade (digite nada para sair): ");
    scanf("%19s", idBusca);
    buscarporIdentidade(pessoas, QTD, idBusca);

    return 0;

}

void lerCadastro(Cadastro c[], int n){
    for(int i = 0; i < n; i++){
        printf("\nPessoa %d - Nome: ", i+1);
        fgets(c[i].nome, sizeof(c[i].nome), stdin);
        c[i].nome[strcspn(c[i].nome, "\n")] = '\0';

        printf(" Identidade: ");
        scanf("%19s", c[i].identidade);
        limparBuffer();

        printf(" CPF: ");
        scanf("%14s", c[i].cpf);
        limparBuffer();

        printf(" Estado Civil: ");
        fgets(c[i].estadoCivil, sizeof(c[i].estadoCivil), stdin);
        c[i].estadoCivil[strcspn(c[i].estadoCivil, "\n")] = '\0';

        printf(" Telefone: ");
        scanf("%19s", c[i].telefone);
        limparBuffer();

        printf(" Sexo (M/F): ");
        scanf(" %c", &c[i].sexo);
        limparBuffer();

        printf(" Salario: ");
        scanf("%f", &c[i].salario);
        limparBuffer();

        printf(" Idade: ");
        scanf("%d", &c[i].idade);
        limparBuffer();

        printf(" \nEndereço: \n");

        printf(" Rua: ");
        scanf("%49[^\n]", c[i].end.rua);
        limparBuffer();

        printf(" Bairro: ");
        scanf("%19[^\n]", c[i].end.bairro);
        limparBuffer();

        printf(" Cidade: ");
        scanf("%19[^\n]", c[i].end.cidade);
        limparBuffer();

        printf(" Estado (UF, ex: AM): ");
        scanf("%2s", c[i].end.estado);
        limparBuffer();

        printf(" CEP: ");
        scanf("%8s", c[i].end.cep);
        limparBuffer();
    }
}

void mostrarmaisVelho(const Cadastro c[], int n){
    int idx = 0;
    for(int i = 1; i < n; i++){
        if(c[i].idade > c[idx].idade){
            idx = i;
        }
    }
    printf("\nPessoa mais velha: %s | Idade: %d\n", c[idx].nome, c[idx].idade);
}

void listarMasculino(const Cadastro c[], int n){
    printf("\nPessoas do sexo masculino:\n");
    for(int i = 0; i < n; i++){
        if(c[i].sexo == 'M' || c[i].sexo == 'm'){
            printf(" %s | Idade: %d | Salario: %.2f\n", c[i].nome, c[i].idade, c[i].salario);
        }
    }
}

void listarSalarioAlto(const Cadastro c[], int n, float minimo){
    printf("\nSalario acima de %.2f:\n", minimo);
    for(int i = 0; i < n; i++){
        if(c[i].salario > minimo){
            printf(" %s | Salario: %.2f\n", c[i].nome, c[i].salario);
        }
    }
}

void buscarporIdentidade(const Cadastro c[], int n, const char *identidade){
    int achou = 0;
    for(int i = 0; i < n; i++){
        if(strcmp(c[i].identidade, identidade) == 0){
            printf("\nPessoa encontrada: %s | Idade: %d | Salario: %.2f\n", c[i].nome, c[i].idade, c[i].salario);
            return;
        }
    }
    if(!achou){
        printf("\nPessoa com identidade %s não encontrada.\n", identidade);
    }
}