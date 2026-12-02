#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONTATOS 100

typedef struct {
    char rua[60];
    int numero;
    char complemento[30];
    char bairro[40];
    char cep[15];
    char cidade[40];
    char estado[25];
    char pais[30];
} Endereco;

typedef struct {
    int ddd;
    char numero[20];
} Telefone;

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct {
    char nome[60];
    char email[60];
    Endereco end;
    Telefone tel;
    Data aniv;
    char obs[120];
} Contato;

/* Protótipos auxiliares */
void limparRestoLinha(void);
void lerTexto(const char *prompt, char *dest, size_t tam, int obrigatorio);
int lerInteiro(const char *prompt, int min, int max);
int compararSemCaixa(const char *a, const char *b);
int compararPrefixoSemCaixa(const char *str, const char *prefixo, size_t len);

/* Protótipos das operações da agenda */
void imprimirContato(const Contato *c, int completo);
void insereOrdenado(Contato ag[], int *qtd);
void retirarPessoa(Contato ag[], int *qtd);
void buscarPrimeiroNome(const Contato ag[], int qtd);
void buscarAnivMes(const Contato ag[], int qtd);
void buscarAnivDiaMes(const Contato ag[], int qtd);
void imprimirAgenda(const Contato ag[], int qtd);

int main(void) {
    Contato agenda[MAX_CONTATOS];
    int qtd = 0;
    int op;

    do {
        printf("\n========== AGENDA TELEFONICA (%d/%d) ==========\n", qtd, MAX_CONTATOS);
        printf(" 1 - Inserir pessoa (ordem alfabetica)\n");
        printf(" 2 - Remover pessoa\n");
        printf(" 3 - Buscar por primeiro nome\n");
        printf(" 4 - Buscar aniversariantes por mes\n");
        printf(" 5 - Buscar aniversariantes por dia e mes\n");
        printf(" 6 - Imprimir agenda\n");
        printf(" 0 - Sair\n");
        printf("==============================================\n");

        op = lerInteiro("Escolha uma opcao: ", 0, 6);

        switch (op) {
            case 1: insereOrdenado(agenda, &qtd); break;
            case 2: retirarPessoa(agenda, &qtd); break;
            case 3: buscarPrimeiroNome(agenda, qtd); break;
            case 4: buscarAnivMes(agenda, qtd); break;
            case 5: buscarAnivDiaMes(agenda, qtd); break;
            case 6: imprimirAgenda(agenda, qtd); break;
            case 0: printf("Encerrando a agenda...\n"); break;
        }
    } while (op != 0);

    return 0;
}

/* ---------- Funções auxiliares de entrada e comparação ---------- */

void limparRestoLinha(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void lerTexto(const char *prompt, char *dest, size_t tam, int obrigatorio) {
    while (1) {
        printf("%s", prompt);
        if (!fgets(dest, (int)tam, stdin)) {
            dest[0] = '\0';
            return;
        }
        char *quebra = strchr(dest, '\n');
        if (quebra) {
            *quebra = '\0';
        } else {
            limparRestoLinha();
        }
        if (!obrigatorio || dest[0] != '\0') {
            return;
        }
        printf("  Campo obrigatorio! Tente novamente.\n");
    }
}

int lerInteiro(const char *prompt, int min, int max) {
    char buf[64];
    int valor;
    char extra;

    while (1) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin)) {
            return min;
        }
        if (!strchr(buf, '\n')) {
            limparRestoLinha();
        }
        if (sscanf(buf, " %d %c", &valor, &extra) == 1 && valor >= min && valor <= max) {
            return valor;
        }
        printf("  Valor invalido! Digite um inteiro entre %d e %d.\n", min, max);
    }
}

int compararSemCaixa(const char *a, const char *b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

int compararPrefixoSemCaixa(const char *str, const char *prefixo, size_t len) {
    for (size_t i = 0; i < len; i++) {
        if (str[i] == '\0') return 0;
        if (tolower((unsigned char)str[i]) != tolower((unsigned char)prefixo[i])) {
            return 0;
        }
    }
    return 1;
}

/* ---------- Operações da Agenda ---------- */

void imprimirContato(const Contato *c, int completo) {
    printf("----------------------------------------------\n");
    printf("Nome:        %s\n", c->nome);
    printf("Telefone:    (%02d) %s\n", c->tel.ddd, c->tel.numero);
    printf("E-mail:      %s\n", c->email);

    if (completo) {
        printf("Endereco:    %s, %d", c->end.rua, c->end.numero);
        if (c->end.complemento[0] != '\0') {
            printf(" (%s)", c->end.complemento);
        }
        printf(" - %s\n", c->end.bairro);
        printf("             %s/%s - %s | CEP: %s\n",
               c->end.cidade, c->end.estado, c->end.pais, c->end.cep);
        printf("Aniversario: %02d/%02d/%04d\n",
               c->aniv.dia, c->aniv.mes, c->aniv.ano);
        printf("Observacoes: %s\n", c->obs[0] ? c->obs : "(nenhuma)");
    }
}

void insereOrdenado(Contato ag[], int *qtd) {
    if (*qtd >= MAX_CONTATOS) {
        printf("\nAgenda cheia! Nao e possivel adicionar mais contatos.\n");
        return;
    }

    Contato c;
    printf("\n--- Novo Contato ---\n");
    lerTexto("Nome completo: ", c.nome, sizeof(c.nome), 1);
    lerTexto("E-mail: ", c.email, sizeof(c.email), 1);

    printf("\n[Endereco]\n");
    lerTexto("  Rua / Logradouro: ", c.end.rua, sizeof(c.end.rua), 1);
    c.end.numero = lerInteiro("  Numero: ", 0, 999999);
    lerTexto("  Complemento (opcional): ", c.end.complemento, sizeof(c.end.complemento), 0);
    lerTexto("  Bairro: ", c.end.bairro, sizeof(c.end.bairro), 1);
    lerTexto("  CEP: ", c.end.cep, sizeof(c.end.cep), 1);
    lerTexto("  Cidade: ", c.end.cidade, sizeof(c.end.cidade), 1);
    lerTexto("  Estado: ", c.end.estado, sizeof(c.end.estado), 1);
    lerTexto("  Pais: ", c.end.pais, sizeof(c.end.pais), 1);

    printf("\n[Telefone]\n");
    c.tel.ddd = lerInteiro("  DDD (10 a 99): ", 10, 99);
    lerTexto("  Numero: ", c.tel.numero, sizeof(c.tel.numero), 1);

    printf("\n[Data de Aniversario]\n");
    c.aniv.dia = lerInteiro("  Dia (1 a 31): ", 1, 31);
    c.aniv.mes = lerInteiro("  Mes (1 a 12): ", 1, 12);
    c.aniv.ano = lerInteiro("  Ano (1900 a 2100): ", 1900, 2100);

    printf("\n");
    lerTexto("Observacoes (opcional): ", c.obs, sizeof(c.obs), 0);

    /* Encontra posição mantendo ordem alfabética */
    int pos = 0;
    while (pos < *qtd && compararSemCaixa(ag[pos].nome, c.nome) < 0) {
        pos++;
    }

    /* Desloca elementos seguintes para a direita (i--!) */
    for (int i = *qtd; i > pos; i--) {
        ag[i] = ag[i - 1];
    }

    ag[pos] = c;
    (*qtd)++;
    printf("\nContato '%s' inserido com sucesso na posicao %d!\n", c.nome, pos + 1);
}

void retirarPessoa(Contato ag[], int *qtd) {
    if (*qtd == 0) {
        printf("\nAgenda vazia!\n");
        return;
    }

    char nome[60];
    lerTexto("\nDigite o nome completo da pessoa a remover: ", nome, sizeof(nome), 1);

    int removidos = 0;
    for (int i = 0; i < *qtd; ) {
        if (compararSemCaixa(ag[i].nome, nome) == 0) {
            for (int j = i; j < *qtd - 1; j++) {
                ag[j] = ag[j + 1];
            }
            (*qtd)--;
            removidos++;
        } else {
            i++;
        }
    }

    if (removidos == 0) {
        printf("Pessoa '%s' nao encontrada na agenda.\n", nome);
    } else {
        printf("%d registro(s) removido(s) com sucesso!\n", removidos);
    }
}

void buscarPrimeiroNome(const Contato ag[], int qtd) {
    if (qtd == 0) {
        printf("\nAgenda vazia!\n");
        return;
    }

    char alvo[60];
    lerTexto("\nDigite o primeiro nome para buscar: ", alvo, sizeof(alvo), 1);
    size_t len = strlen(alvo);

    int encontrados = 0;
    for (int i = 0; i < qtd; i++) {
        if (compararPrefixoSemCaixa(ag[i].nome, alvo, len) &&
            (ag[i].nome[len] == ' ' || ag[i].nome[len] == '\0')) {
            imprimirContato(&ag[i], 1);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum contato encontrado com o primeiro nome '%s'.\n", alvo);
    }
}

void buscarAnivMes(const Contato ag[], int qtd) {
    if (qtd == 0) {
        printf("\nAgenda vazia!\n");
        return;
    }

    int m = lerInteiro("\nDigite o mes de aniversario (1 a 12): ", 1, 12);
    int encontrados = 0;

    for (int i = 0; i < qtd; i++) {
        if (ag[i].aniv.mes == m) {
            imprimirContato(&ag[i], 1);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum aniversariante encontrado no mes %02d.\n", m);
    }
}

void buscarAnivDiaMes(const Contato ag[], int qtd) {
    if (qtd == 0) {
        printf("\nAgenda vazia!\n");
        return;
    }

    int d = lerInteiro("\nDigite o dia de aniversario (1 a 31): ", 1, 31);
    int m = lerInteiro("Digite o mes de aniversario (1 a 12): ", 1, 12);
    int encontrados = 0;

    for (int i = 0; i < qtd; i++) {
        if (ag[i].aniv.dia == d && ag[i].aniv.mes == m) {
            imprimirContato(&ag[i], 1);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum aniversariante encontrado em %02d/%02d.\n", d, m);
    }
}

void imprimirAgenda(const Contato ag[], int qtd) {
    if (qtd == 0) {
        printf("\nAgenda vazia!\n");
        return;
    }

    printf("\nModo de impressao:\n");
    printf(" 1 - Resumido (nome, telefone e e-mail)\n");
    printf(" 2 - Completo (todos os dados)\n");
    int modo = lerInteiro("Opcao: ", 1, 2);

    for (int i = 0; i < qtd; i++) {
        imprimirContato(&ag[i], modo == 2);
    }
    printf("----------------------------------------------\n");
    printf("Total exibido: %d contato(s).\n", qtd);
}