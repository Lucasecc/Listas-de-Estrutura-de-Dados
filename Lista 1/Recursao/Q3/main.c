#include <stdio.h>

int soma(int vet[], int n) {
    if (n == 0) {
        return 0;
    }
    return vet[n - 1] + soma(vet, n - 1);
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

    int resultado = soma(vet, n);

    printf("Soma dos elementos: %d\n", resultado);

    return 0;
}
