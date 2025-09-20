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


int buscar(No* raiz, int valor) {
    if (raiz == NULL) {
        return 0; 
    }
    if (valor == raiz->valor) {
        return 1; 
    } 
    if (valor < raiz->valor) {
        return buscar(raiz->esq, valor); 
    } else {
        return buscar(raiz->dir, valor); 
    }
}

int main() {
    No* raiz = NULL;
    int n, valor, procurar;

    printf("Quantos valores deseja inserir na arvore? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Digite o valor %d: ", i + 1);
        scanf("%d", &valor);
        raiz = inserir(raiz, valor);
    }

    printf("\nDigite um valor para buscar na arvore: ");
    scanf("%d", &procurar);

    if (buscar(raiz, procurar)) {
        printf("Valor %d encontrado na arvore!\n", procurar);
    } else {
        printf("Valor %d NAO encontrado na arvore!\n", procurar);
    }

    return 0;
}
