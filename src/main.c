#include <stdio.h>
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

int main(void) {
    Lista lista;
    inicializarLista(&lista);

    int opcao;
    do {
        printf("\n===== MENU (CHECKPOINT) =====\n");
        printf("1. Inserir contato\n");
        printf("2. Remover contato\n");
        printf("3. Listar todos os contatos\n");
        printf("4. Buscar contatos por nome completo - TODO \n");
        printf("5. Exibir o tamanho atual da lista - TODO \n");
        printf("6. Verificar se a lista esta vazia - TODO \n");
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
