//Validação de informações de cadastro (Data de Nascimento, CPF, CEP e email) utilizando struct e funções
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct{
    int dia, mes, ano;
} Data;

typedef struct{
    char nome[50];
    char cpf[12];
    char cidade[50];
    char cep[9];
    char email[50];
    char endereco[100];
    Data dataNascimento;
} Dados;

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerDados(Dados *dados);
int anoBissexto(int ano);
int dataValida(Data data);
int cpfValido(const char *cpf);
int cepValido(const char *cep);
int emailValido(const char *email);
void exibirDados(const Dados *dados);

int main(){
    Dados dados;

    lerDados(&dados);
    int ok = 1;

    if(!dataValida(dados.dataNascimento)){
        printf("Data de nascimento inválida.\n");
        ok = 0;
    }
    if(!cepValido(dados.cep)){
        printf("CEP inválido.\n");
        ok = 0;
    }
    if(!emailValido(dados.email)){
        printf("Email inválido.\n");
        ok = 0;
    }

    if(ok){
        exibirDados(&dados);
    }

    return 0;
}

void lerDados(Dados *dados){
    printf("Digite seu nome: ");

    if(fgets(dados->nome, sizeof(dados->nome), stdin) != NULL) {
        dados->nome[strcspn(dados->nome, "\n")] = '\0';
    }

    printf("Digite seu endereço: ");
    if(fgets(dados->endereco, sizeof(dados->endereco), stdin) != NULL) {
        dados->endereco[strcspn(dados->endereco, "\n")] = '\0';
    }

    printf("Digite seu CPF (somente números): ");
    scanf("%11s", dados->cpf);
    limparBuffer();

    printf("Digite sua cidade: ");
    if(fgets(dados->cidade, sizeof(dados->cidade), stdin) != NULL) {
        dados->cidade[strcspn(dados->cidade, "\n")] = '\0';
    }

    printf("Digite seu CEP (somente números): ");
    scanf("%8s", dados->cep);
    limparBuffer();

    printf("Digite seu email: ");
    if(fgets(dados->email, sizeof(dados->email), stdin) != NULL) {
        dados->email[strcspn(dados->email, "\n")] = '\0';
    }

    printf("Digite sua data de nascimento (dd/mm/aaaa): ");
    scanf("%d/%d/%d", &dados->dataNascimento.dia, &dados->dataNascimento.mes, &dados->dataNascimento.ano);
    limparBuffer();
}

int anoBissexto(int ano){
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

int dataValida(Data data){
    if(data.ano < 1900 || data.ano > 2026 || data.mes < 1 || data.mes > 12){
        return 0;
    }
    int diaMes[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if(data.mes == 2 && anoBissexto(data.ano)){
        diaMes[2] = 29;
    }

    return data.dia >= 1 && data.dia <= diaMes[data.mes];
    
}

int cpfValido(const char *cpf){
    if((int)strlen(cpf) != 11){
        return 0;
    }
    
    int iguais = 1;
    for(int i = 0; i < 11; i++){
        if(!isdigit((unsigned char)cpf[i])){
            return 0;
        }
        if(cpf[i] != cpf[0]){
            iguais = 0;
        }
    }
    if(iguais){
        return 0;
    }

    int soma = 0;
    for(int i = 0; i < 9; i++){
        soma += (cpf[i] - '0') * (10 - i);
    }
    int resto = soma % 11;
    int dv1 = (resto < 2) ? 0 : 11 - resto;
    if(dv1 != (cpf[9] - '0')){
        return 0;
    }

    soma = 0; 
    for(int i = 0; i < 10; i++){
        soma += (cpf[i] - '0') * (11-i);
    }
    resto = soma % 11;
    int dv2 = (resto < 2) ? 0 : (11-resto);
    if(dv2 != (cpf[10] - '0')){
        return 0;
    }

    return 1;
}

int cepValido(const char *cep){
    int len = (int)strlen(cep);
    if (len == 8){
        for(int i = 0; i < 8; i++){
            if(!isdigit((unsigned char)cep[i])){
                return 0;
            }
        }
        return 1;
    }
    if(len == 9 && cep[5] == '-'){
        for(int i = 0; i < 9; i++){
            if(i != 5 && !isdigit((unsigned char)cep[i])){
                return 0;
            }
        }
        return 1;
    }

    return 0;
}

int emailValido(const char *email){
    const char *at = strchr(email, '@');

    if(!at || at == email || strchr(at + 1, '@') || strchr(email, '   ')){
        return 0;
    }

    const char *dot = strchr(at + 1, '.');

    return dot && dot > at + 1 && *(dot+1) != '\0';

}

void exibirDados(const Dados *dados){
    printf("\nDados do usuário:\n");
    printf("Nome: %s\nEndereço: %s\nCPF: %s\nCidade: %s\nCEP: %s\nEmail: %s\nData de Nascimento: %02d/%02d/%04d\n",
           dados->nome, dados->endereco, dados->cpf, dados->cidade, dados->cep, dados->email,
           dados->dataNascimento.dia, dados->dataNascimento.mes, dados->dataNascimento.ano);    
}