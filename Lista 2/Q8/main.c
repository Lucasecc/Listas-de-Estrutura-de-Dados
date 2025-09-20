#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int chave;
    struct No *esquerda;
    struct No *direita;
    int altura;
} No;

int max(int a, int b) {
    return (a > b) ? a : b;
}

int altura(No *no) {
    if (no == NULL)
        return -1;
    return no->altura;
}

No* criar_no(int chave) {
    No* no = (No*)malloc(sizeof(No));
    no->chave = chave;
    no->esquerda = NULL;
    no->direita = NULL;
    no->altura = 0;
    return no;
}

No* rotacao_direita(No *y) {
    No *x = y->esquerda;
    No *T2 = x->direita;

    x->direita = y;
    y->esquerda = T2;

    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;
    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;

    return x;
}

No* rotacao_esquerda(No *x) {
    No *y = x->direita;
    No *T2 = y->esquerda;

    y->esquerda = x;
    x->direita = T2;

    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;
    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;

    return y;
}

int fator_balanceamento(No *no) {
    if (no == NULL)
        return 0;
    return altura(no->esquerda) - altura(no->direita);
}

No* inserir(No* no, int chave) {
    if (no == NULL)
        return criar_no(chave);

    if (chave < no->chave)
        no->esquerda = inserir(no->esquerda, chave);
    else if (chave > no->chave)
        no->direita = inserir(no->direita, chave);
    else
        return no;

    no->altura = 1 + max(altura(no->esquerda), altura(no->direita));

    int balanceamento = fator_balanceamento(no);

    if (balanceamento > 1 && chave < no->esquerda->chave)
        return rotacao_direita(no);

    if (balanceamento < -1 && chave > no->direita->chave)
        return rotacao_esquerda(no);

    if (balanceamento > 1 && chave > no->esquerda->chave) {
        no->esquerda = rotacao_esquerda(no->esquerda);
        return rotacao_direita(no);
    }

    if (balanceamento < -1 && chave < no->direita->chave) {
        no->direita = rotacao_direita(no->direita);
        return rotacao_esquerda(no);
    }

    return no;
}

int esta_balanceada_recursivo(No* no) {
    if (no == NULL) {
        return 1;
    }

    int fb = fator_balanceamento(no);

    if (fb < -1 || fb > 1) {
        return 0;
    }

    return esta_balanceada_recursivo(no->esquerda) && esta_balanceada_recursivo(no->direita);
}

int esta_balanceada(No* raiz) {
    return esta_balanceada_recursivo(raiz);
}

void pre_ordem(No *raiz) {
    if(raiz != NULL) {
        printf("%d ", raiz->chave);
        pre_ordem(raiz->esquerda);
        pre_ordem(raiz->direita);
    }
}

int main() {
    No *raiz = NULL;

    raiz = inserir(raiz, 10);
    raiz = inserir(raiz, 20);
    raiz = inserir(raiz, 30);
    raiz = inserir(raiz, 40);
    raiz = inserir(raiz, 50);
    raiz = inserir(raiz, 25);

    printf("Percurso em pre-ordem da arvore AVL construida: \n");
    pre_ordem(raiz);
    printf("\n");

    if (esta_balanceada(raiz)) {
        printf("A arvore esta balanceada.\n");
    } else {
        printf("A arvore NAO esta balanceada.\n");
    }

    return 0;
}