//Verificar se ponto P se encontra dentro do retângulo formado pelos vértices V1 e V2

#include <stdio.h>

struct Ponto{
    int x;
    int y;
};

void verificarPonto(struct Ponto v1, struct Ponto v2, struct Ponto p) {
    if (p.x >= v1.x && p.x <= v2.x && p.y >= v1.y && p.y <= v2.y){
        printf("O ponto está dentro do retângulo.\n");
    }else{
        printf("O ponto está fora do retângulo.\n");
    }
}

int main(){
    struct Ponto v1, v2, p;
    
    printf("Vertice inferior esquerdo (x1, y1): ");
    scanf("%d %d", &v1.x, &v1.y);

    printf("Vertice superior direito (x2, y2): ");
    scanf("%d %d", &v2.x, &v2.y);

    printf("Ponto p (x, y): ");
    scanf("%d %d", &p.x,&p.y);

    verificarPonto(v1, v2, p);

    return 0;


}