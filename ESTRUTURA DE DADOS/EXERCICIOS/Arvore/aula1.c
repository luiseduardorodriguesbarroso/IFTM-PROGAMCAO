#include <stdio.h>
#include <stdlib.h>

/* Estrutura de um nó de uma árvore binária de busca. */
typedef struct No {
	int valor;
	struct No *esquerda;
	struct No *direita;
} No;

No *criar_no(int valor) {
	No *novo = malloc(sizeof(No));
	if (novo == NULL) {
		fprintf(stderr, "Erro: não foi possível alocar memória.\n");
		exit(EXIT_FAILURE);
	}

	novo->valor = valor;
	novo->esquerda = NULL;
	novo->direita = NULL;
	return novo;
}

No *inserir(No *raiz, int valor) {
	if (raiz == NULL) {
		return criar_no(valor);
	}

	if (valor < raiz->valor) {
		raiz->esquerda = inserir(raiz->esquerda, valor);
	} else if (valor > raiz->valor) {
		raiz->direita = inserir(raiz->direita, valor);
	}
	/* Valores repetidos são ignorados. */
	return raiz;
}

void imprimir_em_ordem(const No *raiz) {
	if (raiz == NULL) {
		return;
	}

	imprimir_em_ordem(raiz->esquerda);
	printf("%d ", raiz->valor);
	imprimir_em_ordem(raiz->direita);
}

void liberar_arvore(No *raiz) {
	if (raiz == NULL) {
		return;
	}

	liberar_arvore(raiz->esquerda);
	liberar_arvore(raiz->direita);
	free(raiz);
}

int main(void) {
	No *raiz = NULL;
	int valores[] = {8, 3, 10, 1, 6, 14, 4};
	size_t quantidade = sizeof(valores) / sizeof(valores[0]);

	for (size_t i = 0; i < quantidade; i++) {
		raiz = inserir(raiz, valores[i]);
	}

	printf("Valores em ordem crescente: ");
	imprimir_em_ordem(raiz);
	printf("\n");

	liberar_arvore(raiz);
	return 0;
}