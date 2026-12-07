#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

void inicializarLista(Lista *lista) {
    if (lista == NULL) {
        return;
    }
    lista->primeiro = NULL;
    lista->ultimo = NULL;
    lista->tamanho = 0;
}

int inserirContato(Lista *lista, Contato contato) {
    if (lista == NULL) {
        return 0;
    }

    Nodo *novo = (Nodo *)malloc(sizeof(Nodo));
    if (novo == NULL) {
        printf("ERRO - Falha ao alocar memoria para o contato.\n");
        return 0;
    }

    novo->dados = contato;
    novo->ant = NULL;
    novo->prox = NULL;

    // Caso 1: lista vazia
    if (lista->primeiro == NULL) {
        lista->primeiro = novo;
        lista->ultimo = novo;
        lista->tamanho++;
        return 1;
    }

    // Procura o primeiro nodo cujo nome seja maior que o novo contato
    Nodo *atual = lista->primeiro;
    while (atual != NULL && compararNomes(atual->dados.nome, contato.nome) <= 0) {
        atual = atual->prox;
    }

    if (atual == lista->primeiro) {
        // Caso 2: inserir no início
        novo->prox = lista->primeiro;
        lista->primeiro->ant = novo;
        lista->primeiro = novo;
    } else if (atual == NULL) {
        // Caso 3: inserir no final
        novo->ant = lista->ultimo;
        lista->ultimo->prox = novo;
        lista->ultimo = novo;
    } else {
        // Caso 4: inserir no meio (antes de 'atual')
        novo->prox = atual;
        novo->ant = atual->ant;
        atual->ant->prox = novo;
        atual->ant = novo;
    }

    lista->tamanho++;
    return 1;
}

int removerContatoPorPosicao(Lista *lista, int posicao) {
    if (lista == NULL || lista->primeiro == NULL) {
        printf("ERRO - A lista esta vazia.\n");
        return 0;
    }

    if (posicao < 1 || posicao > lista->tamanho) {
        printf("ERRO - Posicao invalida. Informe um valor entre 1 e %d.\n", lista->tamanho);
        return 0;
    }

    Nodo *atual = lista->primeiro;
    for (int i = 1; i < posicao; i++) {
        atual = atual->prox;
    }

    if (atual->ant != NULL) {
        atual->ant->prox = atual->prox;
    } else {
        lista->primeiro = atual->prox;
    }

    if (atual->prox != NULL) {
        atual->prox->ant = atual->ant;
    } else {
        lista->ultimo = atual->ant;
    }

    printf("Contato \"%s\" removido da posicao %d.\n", atual->dados.nome, posicao);
    free(atual);
    lista->tamanho--;
    return 1;
}

void listarContatos(const Lista *lista) {
    if (lista == NULL || lista->primeiro == NULL) {
        printf("A lista de contatos esta vazia.\n");
        return;
    }

    printf("\n===== LISTA DE CONTATOS (%d) =====\n", lista->tamanho);
    printf("Header -> primeiro: %p | ultimo: %p\n",
           (void *)lista->primeiro, (void *)lista->ultimo);

    Nodo *atual = lista->primeiro;
    int pos = 1;
    while (atual != NULL) {
        printf("\n[%d] Nodo: %p | ant: %p | prox: %p\n",
               pos, (void *)atual, (void *)atual->ant, (void *)atual->prox);
        exibirContato(&atual->dados);
        atual = atual->prox;
        pos++;
    }
}

void buscarContatosPorNome(const Lista *lista, const char *nome) {
    if (listaVazia(lista)) {
        printf("A lista de contatos esta vazia.\n");
        return;
    }

    if (nome == NULL) {
        return;
    }

    Nodo *atual = lista->primeiro;
    int pos = 1;
    int encontrados = 0;

    while (atual != NULL) {
        int cmp = compararNomes(atual->dados.nome, nome);
        if (cmp == 0) {
            if (encontrados == 0) {
                printf("\n===== CONTATOS ENCONTRADOS =====\n");
            }
            printf("\n[%d]\n", pos);
            exibirContato(&atual->dados);
            encontrados++;
        } else if (cmp > 0) {
            break;
        }
        atual = atual->prox;
        pos++;
    }

    if (encontrados == 0) {
        printf("Nenhum contato encontrado com o nome \"%s\".\n", nome);
    } else {
        printf("\nTotal encontrado: %d\n", encontrados);
    }
}

int tamanhoLista(const Lista *lista) {
    if (lista == NULL) {
        return 0;
    }
    return lista->tamanho;
}

int listaVazia(const Lista *lista) {
    return (lista == NULL || lista->tamanho == 0);
}

void liberarLista(Lista *lista) {
    if (lista == NULL) {
        return;
    }

    Nodo *atual = lista->primeiro;
    while (atual != NULL) {
        Nodo *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    lista->primeiro = NULL;
    lista->ultimo = NULL;
    lista->tamanho = 0;
}
