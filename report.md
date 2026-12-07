# Relatório Final — Agenda de Contatos (Lista Duplamente Encadeada)

## 1. Descrição das Alterações

As funcionalidades pendentes do menu (opções 4, 5 e 6) foram implementadas nos arquivos `src/lista.h`, `src/lista.c` e `src/main.c`:

- **Busca por nome completo (`buscarContatosPorNome`)**:
  - Declarada em `src/lista.h` e implementada em `src/lista.c`.
  - Verifica se a lista está vazia antes de iniciar a busca.
  - Percorre os nodos utilizando `compararNomes(atual->dados.nome, nome)` para realizar correspondência exata do nome completo sem diferenciar letras maiúsculas e minúsculas (*case-insensitive*).
  - Como a lista é mantida em ordem alfabética crescente, a busca interrompe o percurso antecipadamente quando `compararNomes(...) > 0`, garantindo eficiência mesmo com múltiplos contatos.
  - Exibe todos os contatos encontrados com nomes idênticos (incluindo posição na lista e dados completos) e o total de ocorrências.

- **Tamanho atual da lista (`tamanhoLista`)**:
  - Declarada em `src/lista.h` e implementada em `src/lista.c`.
  - Retorna `lista->tamanho` (ou `0` caso o ponteiro `lista` seja `NULL`).

- **Verificação de lista vazia (`listaVazia`)**:
  - Declarada em `src/lista.h` e implementada em `src/lista.c`.
  - Retorna `1` quando `lista == NULL || lista->tamanho == 0`, e `0` caso contrário.

- **Integração no menu (`src/main.c`)**:
  - Remoção dos marcadores `- TODO` das opções 4, 5 e 6.
  - Adição do helper `lerLinhaTexto` para leitura segura do nome completo via `fgets` com remoção do `\n` final e limpeza de buffer quando necessário.
  - Implementação dos blocos `case 4`, `case 5` e `case 6` no `switch` principal.

## 2. Justificativas

- **Reutilização de `compararNomes`**: A função `compararNomes` já existia em `src/contato.c` e implementava exatamente a comparação *case-insensitive* usada na inserção ordenada. Reutilizá-la evita duplicação de lógica e garante consistência entre ordenação e busca.
- **Parada antecipada na busca**: Como `inserirContato` mantém a lista ordenada por `compararNomes`, todos os contatos com nomes idênticos ficam adjacentes. Ao encontrar um nome lexicograficamente maior (`cmp > 0`), não há necessidade de percorrer o restante da lista.
- **Encapsulamento das operações de consulta**: Criar `tamanhoLista` e `listaVazia` na camada de lista (`lista.h`/`lista.c`) mantém a separação de responsabilidades entre a estrutura de dados e a interface de menu (`main.c`).

## 3. Testes Informais

Os testes foram automatizados no script `testes.ps1` (executado com `powershell -ExecutionPolicy Bypass -File .\testes.ps1`), cobrindo:

- **Casos limite (lista vazia)**:
  - Opção 5 (tamanho = `0`), opção 6 (`A lista esta vazia.`), opção 4 (busca em lista vazia) e opção 2 (remoção em lista vazia).
- **Casos normais e nomes repetidos**:
  - Inserção de 4 contatos: `"Maria Silva"`, `"joao souza"`, `"maria silva"` e `"MARIA SILVA"`.
  - Listagem ordenada (opção 3) confirmando a ordem alfabética e os ponteiros `ant`/`prox`.
  - Busca por `"Maria Silva"` (opção 4) retornando os 3 contatos com nomes idênticos (independente de maiúsculas/minúsculas).
  - Verificação de tamanho (`4`) e lista não vazia.
- **Casos inválidos / não encontrados**:
  - Busca por nome parcial `"Maria"` (não encontrado, pois exige correspondência exata do nome completo).
  - Busca por nome inexistente `"Carlos Alberto"`.
  - Remoção em posições inválidas (`0` e `10`) e opção de menu inválida (`9`).
  - Remoção válida na posição `1` e conferência do tamanho atualizado (`3`).

## 4. Uso de IA

- A IA foi utilizada como assistente de desenvolvimento para:
  - Analisar a estrutura existente do projeto (`contato.h/.c`, `lista.h/.c`, `main.c`).
  - Implementar as funções `buscarContatosPorNome` e integrar ao menu em `main.c`.
  - Principalmente para os casos_de_teste.md que se tratavam de testes verbosos e repetitivos em alguns casos.
## 5. Lições Aprendidas

- **Consistência na leitura de entrada em C**: Misturar `scanf` (para opções numéricas) com `fgets` (para strings com espaços, como nome completo) exige cuidado com o `\n` residual no buffer; o uso de `limparBuffer()` após `scanf` e `fgets` com remoção de `\n` evita leituras vazias.
- **Aproveitamento da ordenação**: Manter a lista duplamente encadeada ordenada simplifica a busca de múltiplos registros idênticos, pois eles ficam contíguos e permitem encerrar a varredura assim que a chave é ultrapassada.
