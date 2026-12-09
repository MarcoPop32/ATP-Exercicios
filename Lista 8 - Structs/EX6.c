#include <stdio.h>
#include <string.h>

typedef struct{
    char nome[10];
    int pontos;
    int vitorias;
    int empates;
    int derrotas;
    int gols;
    int golsSofridos;
} Time;

int saldoGols(Time t);

Time registra(Time t, int feitos, int sofridos);

int vem_antes(Time a, Time b);

int buscarTime(Time times[], int n, const char *nome);

void ordenarTabela(Time times[], int n);

void exibirTabela(const Time times[], int n);

int main(){
    Time times[4] = {0};

    printf("Digite o nome dos 4 times (sem espaços):\n ");
    for(int i = 0; i < 4; i++){
        printf("Time %d: ", i + 1);
        scanf("%s", times[i].nome);
    }

    char timeA[40], timeB[40];
    int golsA, golsB;

    printf("\nDigite os jogos (TimeA golsA golsB TimeB) ou 'fim' para encerrar:\n");    

    do{
        scanf("%39s", timeA);
        if(strcmp(timeA, "fim") == 0){
            break;
        }

        if(scanf("%d %d %39s", &golsA, &golsB, timeB) != 3){
            printf("Entrada inválida. Tente novamente.\n");
            while(getchar() != '\n'); // Limpa o buffer de entrada
            break;
        }
        
        int idxA = buscarTime(times, 4, timeA);
        int idxB = buscarTime(times, 4, timeB); 

        if(idxA == -1 || idxB == -1){
            printf("Jogo inválido. Verifique o nome dos times e tente novamente.\n");
            continue;
        }

        times[idxA] = registra(times[idxA], golsA, golsB);
        times[idxB] = registra(times[idxB], golsB, golsA);
    }while(1);

    ordenarTabela(times, 4);
    exibirTabela(times, 4);


    return 0;

}

int saldoGols(Time t){
    return t.gols - t.golsSofridos;
}

Time registra(Time t, int feitos, int sofridos){
    t.gols += feitos;
    t.golsSofridos += sofridos;

    if(feitos > sofridos){
        t.vitorias += 1;
        t.pontos += 3;
    }else if(feitos == sofridos){
        t.empates += 1;
        t.pontos += 1;
    }else{
        t.derrotas += 1;
    }

    return t;
}

int vem_antes(Time a, Time b){
    if(a.pontos > b.pontos){
        return a.pontos > b.pontos;
    }
    if(a.pontos != b.pontos){
        return a.vitorias > b.vitorias;
    }
    return saldoGols(a) > saldoGols(b);
}

int buscarTime(Time times[], int n, const char *nome){
    for(int i = 0; i < n; i++){
        if(strcmp(times[i].nome, nome) == 0){
            return i;
        }
    }
    return -1;
}

void ordenarTabela(Time times[], int n){
    for(int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - i - 1; j++){
            if(!vem_antes(times[j], times[j+1])){
                Time temp = times[j];
                times[j] = times[j+1];
                times[j+1] = temp;
            }
        }
    }
}

void exibirTabela(const Time times[], int n){
    printf("\n%-3s %-18s %3s %3s %3s %3s %4s %4s %4s\n","Pos", "Time", "PTS", "V", "E", "D", "GP", "GC", "SG");

    for(int i = 0; i < n; i++){
        printf("%-3d %-18s %3d %3d %3d %3d %4d %4d %4d\n", i + 1, times[i].nome, times[i].pontos, times[i].vitorias, times[i].empates, times[i].derrotas, times[i].gols, times[i].golsSofridos, saldoGols(times[i]));
    }
}