#include <stdio.h>

int maximo(int vet[], int n) {
    
    if (n == 1) {
        return vet[0];
    }

    
    int maior_restante = maximo(vet, n - 1);

    
    if (vet[n - 1] > maior_restante) {
        return vet[n - 1];
    } else {
        return maior_restante;
    }
}

int main() {
    int n;

    printf("Digite a quantidade de numeros: ");
    scanf("%d", &n);

    int vet[n];

    printf("Digite os %d numeros:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &vet[i]);
    }

    int maior = maximo(vet, n);

    printf("Maior elemento: %d\n", maior);

    return 0;
}
