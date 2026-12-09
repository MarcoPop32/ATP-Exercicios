//Registro de funcionário de uma empresa

#include <stdio.h>

typedef struct{
    int dia, mes, ano;
} Data;

typedef struct{
    char nome[50];
    int idade;
    char sexo;
    char cpf[15];
    Data nascimento;
    int codSetor;
    char cargo[31];
    float salario;
} Funcionario;

void cadastroFuncionario(Funcionario *f);

void listarFuncionario(const Funcionario *f);

int main(){
    Funcionario f;

    cadastroFuncionario(&f);

    printf("\nDados do funcionário cadastrado:\n");
    listarFuncionario(&f);

    return 0;
}

void cadastroFuncionario(Funcionario *f){
    printf("Digite o nome do funcionário: ");
    scanf(" %[^\n]", f->nome);
    printf("Digite a idade do funcionário: ");
    scanf("%d", &f->idade);
    printf("Digite o sexo do funcionário (M/F): ");
    scanf(" %c", &f->sexo);
    printf("Digite o CPF do funcionário: ");
    scanf(" %[^\n]", f->cpf);
    printf("Digite a data de nascimento (dia mes ano): ");
    scanf("%d %d %d", &f->nascimento.dia, &f->nascimento.mes, &f->nascimento.ano);
    printf("Digite o código do setor do funcionário: ");
    scanf("%d", &f->codSetor);
    printf("Digite o cargo do funcionário: ");
    scanf(" %[^\n]", f->cargo);
    printf("Digite o salário do funcionário: ");
    scanf("%f", &f->salario);
}

void listarFuncionario(const Funcionario *f){
    printf("Nome: %s\n", f->nome);
    printf("Idade: %d\n", f->idade);
    printf("Sexo: %c\n", f->sexo);
    printf("CPF: %s\n", f->cpf);
    printf("Data de nascimento: %d/%d/%d\n", f->nascimento.dia, f->nascimento.mes, f->nascimento.ano);
    printf("Código do setor: %d\n", f->codSetor);
    printf("Cargo: %s\n", f->cargo);
    printf("Salário: %.2f\n", f->salario);
}