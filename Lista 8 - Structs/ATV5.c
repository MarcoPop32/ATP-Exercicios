//Soma de dois vetores no R3

#include <stdio.h>

struct Vetor{
    float x;
    float y;
    float z;
};

int somaVetor(struct Vetor a, struct Vetor b, struct Vetor *s);

int main(){
    struct Vetor a, b, s;

    printf("Vetor A (x y z): ");
    scanf("%f %f %f", &a.x, &a.y, &a.z);

    printf("Vetor B (x y z): ");
    scanf("%f %f %f", &b.x, &b.y, &b.z);

    somaVetor(a, b, &s);

    printf("Vetor Soma (x y z): %.1f %.1f %.1f\n", s.x, s.y, s.z);

    return 0;
}

int somaVetor(struct Vetor a, struct Vetor b, struct Vetor *s){
    s->x = a.x + b.x;
    s->y = a.y + b.y;
    s->z = a.z + b.z;
    return 0;
}