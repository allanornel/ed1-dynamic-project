#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "contato.h"

static void lerLinha(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    } else {
        destino[0] = '\0';
    }
}

Contato lerContato(void) {
    Contato c;

    printf("Nome completo: ");
    lerLinha(c.nome, sizeof(c.nome));

    printf("E-mail: ");
    lerLinha(c.email, sizeof(c.email));

    printf("Telefone: ");
    lerLinha(c.telefone, sizeof(c.telefone));

    printf("CPF: ");
    lerLinha(c.cpf, sizeof(c.cpf));

    return c;
}

void exibirContato(const Contato *c) {
    if (c == NULL) {
        return;
    }
    printf("  Nome:     %s\n", c->nome);
    printf("  E-mail:   %s\n", c->email);
    printf("  Telefone: %s\n", c->telefone);
    printf("  CPF:      %s\n", c->cpf);
}

int compararNomes(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) {
            return ca - cb;
        }
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}
