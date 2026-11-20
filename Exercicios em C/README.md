# Exercícios de Estrutura de Dados II

> Exercícios da disciplina **Estrutura de Dados II** — Ciência da Computação, UDESC.

## Sobre

Exercícios em C sobre organização de arquivos, métodos de pesquisa e estruturas de dados lineares. Os três primeiros programas implementam uma agenda de contatos (nome, telefone, data de nascimento, cidade, CEP e e-mail) gravada em arquivo binário, cada um com uma forma diferente de organizar o arquivo.

## Conteúdo

| Arquivo | Descrição |
|---|---|
| `1.c` | Agenda em arquivo sequencial (`agenda.dat`): inclusão no fim do arquivo e busca sequencial por nome. |
| `2.c` | Agenda em arquivo ordenado (`agenda_ordenada.dat`): inclusão com reordenação por nome via `qsort`, busca e exclusão (sem diferenciar maiúsculas e minúsculas). Guarda até 100 contatos. |
| `3.c` | Agenda com **índice invertido por cidade** (`dados.dat`): lista as pessoas de uma cidade usando `fseek` nas posições indexadas, inclui contatos e faz exclusão lógica (marca o registro como `__REMOVIDO__`). O índice é refeito depois de cada inclusão ou exclusão. |
| `pesquisaMemor.c` | Compara o número de comparações das pesquisas **sequencial**, **sequencial com sentinela**, **binária** e **por interpolação** em um vetor ordenado de 10.000 inteiros aleatórios. |
| `pesquisaArq.c` | Gera `arquivo.bin` com 100.000 registros ordenados por id (mais um registro extra usado como sentinela) e procura 20 chaves aleatórias no arquivo com os mesmos quatro métodos de pesquisa, mostrando a posição encontrada e, nas pesquisas binária e por interpolação, o número de passos. |
| `fila.c` | Fila estática em vetor (FIFO), com menu para inserir, remover, limpar e listar. |
| `pilha.c` | Pilha estática em vetor (LIFO), com menu para empilhar, desempilhar, limpar e listar. |
| `lista.c` | Lista encadeada com nó cabeça: inserção no início e no fim, exibição, liberação e reinício da lista. |
| `pilhaEncadeada.c` | Pilha em lista encadeada usada para verificar se uma sequência de parênteses/colchetes está bem formada e para converter expressão infixa em posfixa. |
| `filaPrioridade.c` | Fila de prioridade em lista duplamente encadeada (menor número de prioridade sai primeiro). |

Os cinco últimos arquivos vieram das anotações de aula que antes ficavam todas em `eda2.c`; cada trecho virou um programa separado, com o seu próprio `main`.

## Tecnologias

- Linguagem C (C99)
- Arquivos binários (`fread`, `fwrite`, `fseek`)

## Como compilar e executar

Cada arquivo é um programa independente, com um único `main`:

```bash
gcc -Wall -std=c99 1.c -o agenda
./agenda
```

O mesmo vale para os outros arquivos, por exemplo:

```bash
gcc -Wall -std=c99 pesquisaArq.c -o pesquisaArq
gcc -Wall -std=c99 pilhaEncadeada.c -o pilhaEncadeada
```

Os arquivos de dados (`.dat` e `.bin`) são criados pelos próprios programas no diretório de execução. Se existir um `arquivo.bin` gerado com outro valor de `FILE_SIZE`, apague-o antes de rodar `pesquisaArq.c`.

## Autor

- Arthur Bertoli
