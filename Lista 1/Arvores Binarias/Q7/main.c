#include <stdio.h>
#include <stdlib.h>
#include <limits.h> 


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


int verificaBSTAux(No* raiz, int min, int max) {
    if (raiz == NULL) return 1; 

    if (raiz->valor <= min || raiz->valor >= max) {
        return 0; 
    }


    return verificaBSTAux(raiz->esq, min, raiz->valor) &&
           verificaBSTAux(raiz->dir, raiz->valor, max);
}


int ehBST(No* raiz) {
    return verificaBSTAux(raiz, INT_MIN, INT_MAX);
}

int main() {
    No* raiz = NULL;
    int n, valor;

    printf("Quantos valores deseja inserir na arvore (como BST)? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Digite o valor %d: ", i + 1);
        scanf("%d", &valor);
        raiz = inserir(raiz, valor);
    }

    if (ehBST(raiz)) {
        printf("\nA arvore satisfaz as propriedades de BST.\n");
    } else {
        printf("\nA arvore NAO satisfaz as propriedades de BST.\n");
    }

    return 0;
}
