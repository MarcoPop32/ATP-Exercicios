//Criação de dados com Horário, Data e Compromisso

#include <stdio.h>

typedef struct{
    int hora, minuto, segundos;
} Horario;

typedef struct{
    int dia, mes, ano;
} Data;

typedef struct{
    char descricao[100];
    Horario hora;
    Data data;
} Compromisso;

typedef unsigned char Byte;