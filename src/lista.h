#ifndef LISTA_H
#define LISTA_H

#include "contato.h"

typedef struct nodo {
    Contato dados;
    struct nodo *ant;
    struct nodo *prox;
} Nodo;

typedef struct lista {
    Nodo *primeiro;
    Nodo *ultimo;
    int tamanho;
} Lista;

/**
 * Inicializa uma lista duplamente encadeada vazia com header.
 */
void inicializarLista(Lista *lista);

/**
 * Insere um contato na posição correta, mantendo a lista em ordem
 * alfabética crescente pelo nome completo (sem diferenciar maiúsculas/minúsculas).
 * Retorna 1 em caso de sucesso ou 0 em caso de erro de alocação.
 */
int inserirContato(Lista *lista, Contato contato);

/**
 * Remove o contato na posição informada (1 a lista->tamanho).
 * Retorna 1 se removido com sucesso, ou 0 se a lista estiver vazia ou posição inválida.
 */
int removerContatoPorPosicao(Lista *lista, int posicao);

/**
 * Lista todos os contatos em ordem alfabética, exibindo também
 * os ponteiros da estrutura duplamente encadeada.
 */
void listarContatos(const Lista *lista);

/**
 * Libera toda a memória alocada pelos nodos da lista.
 */
void liberarLista(Lista *lista);

#endif
