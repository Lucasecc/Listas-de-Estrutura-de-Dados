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


int contarNos(No* raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}


int contarFolhas(No* raiz) {
    if (raiz == NULL) {
        return 0;
    }
    if (raiz->esq == NULL && raiz->dir == NULL) {
        return 1; 
    }
    return contarFolhas(raiz->esq) + contarFolhas(raiz->dir);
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

    printf("\nNumero total de nos: %d\n", contarNos(raiz));
    printf("Numero de nos folha: %d\n", contarFolhas(raiz));

    return 0;
}
