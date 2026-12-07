#include <stdio.h>
#include <string.h>
#include "contato.h"
#include "lista.h"

static void limparBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int lerInteiro(const char *prompt) {
    int valor;
    printf("%s", prompt);
    while (scanf("%d", &valor) != 1) {
        limparBuffer();
        printf("Entrada invalida. %s", prompt);
    }
    limparBuffer();
    return valor;
}

static void lerLinhaTexto(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        } else {
            limparBuffer();
        }
    } else {
        destino[0] = '\0';
    }
}

int main(void) {
    Lista lista;
    inicializarLista(&lista);

    int opcao;
    do {
        printf("\n===== MENU (CHECKPOINT) =====\n");
        printf("1. Inserir contato\n");
        printf("2. Remover contato\n");
        printf("3. Listar todos os contatos\n");
        printf("4. Buscar contatos por nome completo\n");
        printf("5. Exibir o tamanho atual da lista\n");
        printf("6. Verificar se a lista esta vazia\n");
        printf("0. Sair\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: {
                Contato c = lerContato();
                if (inserirContato(&lista, c)) {
                    printf("Contato \"%s\" inserido com sucesso.\n", c.nome);
                }
                break;
            }
            case 2: {
                if (lista.tamanho == 0) {
                    printf("ERRO - A lista esta vazia.\n");
                } else {
                    int pos = lerInteiro("Informe a posicao do contato para remover: ");
                    removerContatoPorPosicao(&lista, pos);
                }
                break;
            }
            case 3:
                listarContatos(&lista);
                break;
            case 4: {
                char nomeBusca[100];
                printf("Informe o nome completo para buscar: ");
                lerLinhaTexto(nomeBusca, sizeof(nomeBusca));
                buscarContatosPorNome(&lista, nomeBusca);
                break;
            }
            case 5:
                printf("Tamanho atual da lista: %d\n", tamanhoLista(&lista));
                break;
            case 6:
                if (listaVazia(&lista)) {
                    printf("A lista esta vazia.\n");
                } else {
                    printf("A lista NAO esta vazia (%d contato(s)).\n", tamanhoLista(&lista));
                }
                break;
            case 0:
                liberarLista(&lista);
                printf("Memoria liberada. Encerrando programa...\n");
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
