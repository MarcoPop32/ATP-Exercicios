//Dias decorridos entre duas datas do tipo struct

#include <stdio.h>
#include <stdlib.h>

struct dma {
    int dia, mes, ano;
};

struct dma lerData(const char *rotulo);
int anoBissexto(int ano);
int diaNoMes(int mes, int ano);
long dataparaDias(struct dma dt);
long diferencaDias(struct dma dt1, struct dma dt2);

int main(){
    struct dma d1 = lerData("Data 1 (d,m,a): ");
    struct dma d2 = lerData("Data 2 (d,m,a): ");

    printf("Dias decorridos entre as datas: %ld\n", diferencaDias(d1, d2));

    return 0;
}

struct dma lerData(const char *rotulo){
    struct dma dt;
    printf("%s", rotulo);
    scanf("%d,%d,%d", &dt.dia, &dt.mes, &dt.ano);
    return dt;
}

int anoBissexto(int ano){
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

int diaNoMes(int mes, int ano){
    if(mes < 1 || mes > 12) {
        return 0; // Mês inválido
    }

    int dias[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && anoBissexto(ano)) {
        return 29;
    }
    return dias[mes];
}

long dataparaDias(struct dma dt){
    long total = 0;
    for(int ano = 1; ano < dt.ano; ano++){
        total += anoBissexto(ano) ? 366 : 365;
    }
    for(int mes = 1; mes < dt.mes; mes++){
        total += diaNoMes(mes, dt.ano);
    }

    return total + dt.dia;
}

long diferencaDias(struct dma dt1, struct dma dt2){
    return labs(dataparaDias(dt1) - dataparaDias(dt2));
}