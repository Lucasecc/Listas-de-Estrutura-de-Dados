#include <stdio.h>
#include <stdlib.h>


struct No {
    int dado;
    struct No* esquerda;
    struct No* direita;
};


struct No* criarNo(int dado) {
    struct No* novoNo = (struct No*)malloc(sizeof(struct No));
    novoNo->dado = dado;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}


struct No* inserir(struct No* raiz, int dado) {
    
    if (raiz == NULL) {
        return criarNo(dado);
    }
    
    if (dado < raiz->dado) {
        raiz->esquerda = inserir(raiz->esquerda, dado);
    } else if (dado > raiz->dado) {
        raiz->direita = inserir(raiz->direita, dado);
    }
    
    return raiz;
}


void pre_ordem(struct No* raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->dado);
        pre_ordem(raiz->esquerda);
        pre_ordem(raiz->direita);
    }
}


void em_ordem(struct No* raiz) {
    if (raiz != NULL) {
        em_ordem(raiz->esquerda);
        printf("%d ", raiz->dado);
        em_ordem(raiz->direita);
    }
}


void pos_ordem(struct No* raiz) {
    if (raiz != NULL) {
        pos_ordem(raiz->esquerda);
        pos_ordem(raiz->direita);
        printf("%d ", raiz->dado);
    }
}


int main() {
    struct No* raiz = NULL;
    int numeroDeNos;
    int valor;
    int i;

    
    printf("Quantos nos voce deseja inserir na arvore? ");
    scanf("%d", &numeroDeNos);

    
    printf("Digite os %d valores para os nos:\n", numeroDeNos);
    for (i = 0; i < numeroDeNos; i++) {
        printf("No %d: ", i + 1);
        scanf("%d", &valor);
        raiz = inserir(raiz, valor); 
    }

    printf("\n--- Arvore Construida ---\n\n");


    printf("Percurso em Pre-ordem: ");
    pre_ordem(raiz);
    printf("\n");

    printf("Percurso Em-ordem: ");
    em_ordem(raiz);
    printf("\n");

    printf("Percurso em Pos-ordem: ");
    pos_ordem(raiz);
    printf("\n");

    return 0;
}