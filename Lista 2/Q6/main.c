#include <stdio.h>
#include <stdlib.h>


typedef struct Node {
    int valor;
    struct Node* esquerda;
    struct Node* direita;
} Node;


Node* novoNo(int valor) {
    Node* no = (Node*)malloc(sizeof(Node));
    no->valor = valor;
    no->esquerda = NULL;
    no->direita = NULL;
    return no;
}


Node* inserir(Node* raiz, int valor) {
    if (raiz == NULL) {
        return novoNo(valor);
    }

    if (valor < raiz->valor) {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    } else if (valor > raiz->valor) {
        raiz->direita = inserir(raiz->direita, valor);
    }
    
    return raiz;
}


int buscar(Node* raiz, int valor) {
    if (raiz == NULL) {
        return 0; 
    }
    if (valor == raiz->valor) {
        return 1; 
    } else if (valor < raiz->valor) {
        return buscar(raiz->esquerda, valor);
    } else {
        return buscar(raiz->direita, valor);
    }
}


void emOrdem(Node* raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esquerda);
        printf("%d ", raiz->valor);
        emOrdem(raiz->direita);
    }
}

int main() {
    Node* raiz = NULL;
    int n, valor, procurar;

    printf("Quantos valores deseja inserir na arvore? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Digite o valor %d: ", i + 1);
        scanf("%d", &valor);
        raiz = inserir(raiz, valor);
    }

    printf("\nElementos em ordem crescente: ");
    emOrdem(raiz);
    printf("\n");

    
    printf("\nDigite um valor para buscar na arvore: ");
    scanf("%d", &procurar);

    if (buscar(raiz, procurar)) {
        printf("Valor %d encontrado na arvore!\n", procurar);
    } else {
        printf("Valor %d NAO encontrado na arvore.\n", procurar);
    }

    return 0;
}
