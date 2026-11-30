#ifndef CONTATO_H
#define CONTATO_H

typedef struct contato {
    char nome[100]; // nome completo
    char email[80];
    char telefone[20];
    char cpf[15];
} Contato;

/**
 * Lê os dados de um contato a partir da entrada padrão.
 */
Contato lerContato(void);

/**
 * Exibe os dados de um contato formatados.
 */
void exibirContato(const Contato *c);

/**
 * Compara dois nomes completos sem diferenciar maiúsculas e minúsculas.
 * Retorna < 0 se a < b, 0 se iguais, > 0 se a > b.
 */
int compararNomes(const char *a, const char *b);

#endif
