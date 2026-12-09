//Programa que controla o consumo de energia de eletrodomésticos, com base em uma struct

#include <stdio.h>

#define QTD 5

typedef struct{
    char nome[15];
    float potencia;
    float horasDias;
} Eletro;

void registrarEletrodomesticos(Eletro eletros[], int n);
float calcularConsumo(const Eletro eletros[], float consumos[], int n, int dias);
void resumoConsumo(const Eletro eletros[], float consumos[], int n, float total);

int main(){
    Eletro eletros[QTD];
    float consumos[QTD];

    int t;

    registrarEletrodomesticos(eletros, QTD);
    printf("\nDigite o período de tempo em dias: ");
    scanf("%d", &t);

    float total = calcularConsumo(eletros, consumos, QTD, t);
    resumoConsumo(eletros, consumos, QTD, total);

    return 0;
}

void registrarEletrodomesticos(Eletro eletros[], int n){
    for(int i = 0; i < n; i++){
        printf("\nEletrodoméstico %d\n", i+1);
        printf("Nome: ");
        scanf("%s", eletros[i].nome);

        printf("Potência (em kW): ");
        scanf("%f", &eletros[i].potencia);

        printf("Horas de uso por dia: ");
        scanf("%f", &eletros[i].horasDias);
    }
}

float calcularConsumo(const Eletro eletros[], float consumos[], int n, int dias){
    float total = 0.0f;

    for(int i = 0; i < n; i++){
        consumos[i] = eletros[i].potencia * eletros[i].horasDias * dias;
        total += consumos[i];
    }

    return total;
}

void resumoConsumo(const Eletro eletros[], float consumos[], int n, float total){
    printf("\nResumo do consumo de energia da casa:\n");
    printf("\nConsumo total: %.2f kwh\n", total);
    for(int i = 0; i < n; i++){
        float pct = (total > 0) ? (consumos[i] / total) * 100.0f : 0.0f;
        printf("Eletrodoméstico: %s, Consumo: %.2f kwh, Percentual: %.2f%%\n", eletros[i].nome, consumos[i], pct);
    }
}