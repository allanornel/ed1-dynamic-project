# Casos de Teste — Lista Duplamente Encadeada de Contatos

Este documento apresenta os casos de teste em PT-BR para validação do sistema de gerenciamento de contatos implementado em C (lista duplamente encadeada ordenada alfabeticamente pelo nome completo).

---

## 1. Casos Normais

### CT01 — Inserção em ordem alfabética (início, meio e fim)
- **Objetivo:** Verificar se os contatos são inseridos mantendo a ordem alfabética crescente pelo nome completo.
- **Pré-condição:** Lista vazia.
- **Passos:**
  1. Selecionar opção `1` (Inserir contato) e cadastrar `Carlos Silva` (`carlos@email.com`, `51999990001`, `111.111.111-11`).
  2. Selecionar opção `1` e cadastrar `Ana Beatriz` (`ana@email.com`, `51999990002`, `222.222.222-22`).
  3. Selecionar opção `1` e cadastrar `Eduardo Souza` (`edu@email.com`, `51999990003`, `333.333.333-33`).
  4. Selecionar opção `1` e cadastrar `Bruno Costa` (`bruno@email.com`, `51999990004`, `444.444.444-44`).
  5. Selecionar opção `3` (Listar todos os contatos).
- **Resultado Esperado:** A listagem exibe os contatos na ordem:
  1. `Ana Beatriz`
  2. `Bruno Costa`
  3. `Carlos Silva`
  4. `Eduardo Souza`
- **Verificação adicional:** Opção `5` deve retornar tamanho `4` e opção `6` deve informar que a lista **NÃO** está vazia.

### CT02 — Remoção de contato no meio da lista
- **Objetivo:** Verificar a remoção correta de um contato intermediário e a atualização dos ponteiros `ant` e `prox`.
- **Pré-condição:** Lista com 4 contatos (CT01).
- **Passos:**
  1. Selecionar opção `2` (Remover contato).
  2. Informar posição `2` (`Bruno Costa`).
  3. Selecionar opção `3` (Listar todos os contatos).
- **Resultado Esperado:**
  - `Bruno Costa` é removido.
  - A lista passa a ter tamanho `3`, na ordem: `Ana Beatriz`, `Carlos Silva`, `Eduardo Souza`.
  - Os ponteiros `ant` e `prox` permanecem consistentes (`Ana Beatriz` aponta para `Carlos Silva`, que aponta de volta para `Ana Beatriz`).

### CT03 — Busca por nome completo com resultado único
- **Objetivo:** Verificar a busca exata por nome completo.
- **Pré-condição:** Lista contendo `Carlos Silva`.
- **Passos:**
  1. Selecionar opção `4` (Buscar contatos por nome completo).
  2. Informar `Carlos Silva`.
- **Resultado Esperado:** O sistema exibe os dados completos do contato `Carlos Silva`.

---

## 2. Casos de Limite (Borda)

### CT04 — Verificação e listagem com lista vazia
- **Objetivo:** Validar o comportamento das operações de consulta quando não há contatos.
- **Pré-condição:** Lista recém-inicializada (vazia).
- **Passos:**
  1. Selecionar opção `5` (Exibir tamanho atual).
  2. Selecionar opção `6` (Verificar se está vazia).
  3. Selecionar opção `3` (Listar todos os contatos).
- **Resultado Esperado:**
  - Tamanho informado: `0`.
  - Mensagem indicando que a lista está vazia.
  - Listagem informa que não há contatos para exibir (sem falhas).

### CT05 — Remoção do único elemento da lista
- **Objetivo:** Verificar se a lista retorna corretamente ao estado vazio após remover seu único contato.
- **Pré-condição:** Lista com apenas 1 contato.
- **Passos:**
  1. Selecionar opção `2` (Remover contato) e informar posição `1`.
  2. Selecionar opção `5` e opção `6`.
- **Resultado Esperado:**
  - Contato removido com sucesso.
  - Tamanho passa a ser `0` e `listaVazia` retorna verdadeiro (`primeiro == NULL`, `ultimo == NULL`).

### CT06 — Remoção na primeira e na última posição
- **Objetivo:** Testar remoção nos extremos da lista.
- **Pré-condição:** Lista com 3 contatos (`Ana`, `Carlos`, `Eduardo`).
- **Passos:**
  1. Selecionar opção `2` e remover posição `1` (`Ana`).
  2. Selecionar opção `2` e remover posição `2` (último atual: `Eduardo`).
  3. Selecionar opção `3` (Listar todos os contatos).
- **Resultado Esperado:**
  - Resta apenas `Carlos`, com `ant == NULL` e `prox == NULL`.

### CT07 — Ordenação e busca sem diferenciação de maiúsculas/minúsculas (Case-Insensitive)
- **Objetivo:** Confirmar que `compararNomes` ignora diferenças entre maiúsculas e minúsculas.
- **Pré-condição:** Lista vazia.
- **Passos:**
  1. Inserir `bruno almeida` e `Ana Paula`.
  2. Listar contatos (opção `3`).
  3. Buscar por `ana paula` (opção `4`).
- **Resultado Esperado:**
  - Na listagem, `Ana Paula` aparece antes de `bruno almeida`.
  - A busca por `ana paula` encontra e exibe `Ana Paula`.

---

## 3. Nomes Completos Repetidos e Buscas com Múltiplos Resultados

### CT08 — Inserção de contatos com nomes completos idênticos
- **Objetivo:** Verificar se o sistema permite cadastrar pessoas diferentes com o mesmo nome completo e mantém a integridade da lista.
- **Pré-condição:** Lista vazia.
- **Passos:**
  1. Inserir `Maria Oliveira` (`maria1@email.com`, `51999991111`, `111.111.111-11`).
  2. Inserir `Maria Oliveira` (`maria2@email.com`, `51999992222`, `222.222.222-22`).
  3. Inserir `maria oliveira` (`maria3@email.com`, `51999993333`, `333.333.333-33`).
  4. Selecionar opção `3` (Listar todos os contatos).
- **Resultado Esperado:**
  - Os 3 contatos são armazenados na lista (tamanho `3`), todos agrupados em sequência na ordem alfabética.

### CT09 — Busca com múltiplos resultados
- **Objetivo:** Verificar se a busca por nome completo retorna **todos** os contatos correspondentes, e não apenas o primeiro.
- **Pré-condição:** Lista do CT08 contendo 3 contatos com nome `Maria Oliveira` (variando ou não maiúsculas/minúsculas).
- **Passos:**
  1. Selecionar opção `4` (Buscar contatos por nome completo).
  2. Informar `Maria Oliveira`.
- **Resultado Esperado:**
  - O sistema exibe os **3** contatos encontrados, mostrando seus respectivos e-mails, telefones e CPFs distintos.

---

## 4. Casos Inválidos

### CT10 — Remoção em lista vazia
- **Objetivo:** Garantir que o sistema trate tentativa de remoção sem elementos.
- **Pré-condição:** Lista vazia.
- **Passos:**
  1. Selecionar opção `2` (Remover contato).
- **Resultado Esperado:** O sistema exibe mensagem de erro (`ERRO - A lista esta vazia.`) e retorna ao menu sem travar.

### CT11 — Remoção com posição fora dos limites
- **Objetivo:** Validar tratamento de posições inválidas (`<= 0` ou `> tamanho`).
- **Pré-condição:** Lista com 2 contatos.
- **Passos:**
  1. Selecionar opção `2` e informar posição `0`.
  2. Selecionar opção `2` e informar posição `-3`.
  3. Selecionar opção `2` e informar posição `5`.
- **Resultado Esperado:** Em todas as tentativas, nenhum contato é removido, o tamanho permanece `2` e o sistema informa que a posição é inválida.

### CT12 — Busca por nome inexistente
- **Objetivo:** Verificar o comportamento ao buscar um nome que não está na lista.
- **Pré-condição:** Lista com contatos cadastrados (sem `Zeca Pagodinho`).
- **Passos:**
  1. Selecionar opção `4` (Buscar contatos por nome completo).
  2. Informar `Zeca Pagodinho`.
- **Resultado Esperado:** O sistema informa que nenhum contato foi encontrado com esse nome.

### CT13 — Opção de menu inválida e entrada não numérica
- **Objetivo:** Testar a robustez da leitura de inteiros no menu (`lerInteiro`).
- **Pré-condição:** Programa em execução no menu principal.
- **Passos:**
  1. Digitar `9` e pressionar Enter.
  2. Digitar `abc` e pressionar Enter.
- **Resultado Esperado:**
  - Para `9`: exibe `Opcao invalida!` e reapresenta o menu.
  - Para `abc`: exibe `Entrada invalida. Escolha uma opcao: ` e solicita nova entrada sem entrar em loop infinito.
