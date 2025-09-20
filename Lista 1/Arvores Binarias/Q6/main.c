#include <stdio.h>
#include <stdlib.h>


typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;


No* criarNo(int valor) {
    No* novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        exit(1);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}


No* inserir(No* raiz, int valor) {
    if (raiz == NULL) {
        return criarNo(valor);
    }
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else {
        raiz->dir = inserir(raiz->dir, valor);
    }
    return raiz;
}


int menorValor(No* raiz) {
    if (raiz == NULL) {
        printf("Arvore vazia!\n");
        exit(1);
    }
    if (raiz->esq == NULL) {
        return raiz->valor; 
    }
    return menorValor(raiz->esq);
}


int maiorValor(No* raiz) {
    if (raiz == NULL) {
        printf("Arvore vazia!\n");
        exit(1);
    }
    if (raiz->dir == NULL) {
        return raiz->valor; 
    }
    return maiorValor(raiz->dir);
}

int main() {
    No* raiz = NULL;
    int n, valor;

    printf("Quantos valores deseja inserir na arvore? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Digite o valor %d: ", i + 1);
        scanf("%d", &valor);
        raiz = inserir(raiz, valor);
    }

    printf("\nMenor valor da arvore: %d\n", menorValor(raiz));
    printf("Maior valor da arvore: %d\n", maiorValor(raiz));

    return 0;
}
