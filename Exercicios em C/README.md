# Exercícios de Estrutura de Dados II

> Exercícios da disciplina **Estrutura de Dados II** — Ciência da Computação, UDESC.

## Sobre

Exercícios em C sobre organização de arquivos, métodos de pesquisa e estruturas de dados lineares. Os três primeiros programas implementam uma agenda de contatos (nome, telefone, data de nascimento, cidade, CEP e e-mail) gravada em arquivo binário, cada um com uma forma diferente de organizar o arquivo.

## Conteúdo

| Arquivo | Descrição |
|---|---|
| `1.c` | Agenda em arquivo sequencial (`agenda.dat`): inclusão no fim do arquivo e busca sequencial por nome. |
| `2.c` | Agenda em arquivo ordenado (`agenda_ordenada.dat`): inclusão com reordenação por nome via `qsort`, busca e exclusão (sem diferenciar maiúsculas e minúsculas). |
| `3.c` | Agenda com **índice invertido por cidade** (`dados.dat`): lista as pessoas de uma cidade usando `fseek` nas posições indexadas, inclui contatos e faz exclusão lógica (marca o registro como `__REMOVIDO__`). |
| `pesquisaMemor.c` | Compara o número de comparações das pesquisas **sequencial**, **sequencial com sentinela**, **binária** e **por interpolação** em um vetor ordenado de 10.000 inteiros aleatórios. |
| `pesquisaArq.c` | Gera `arquivo.bin` com 100.000 registros ordenados por id e procura 20 chaves aleatórias no arquivo com os mesmos quatro métodos de pesquisa, mostrando a posição encontrada e, nas pesquisas binária e por interpolação, o número de passos. |
| `eda2.c` | Anotações de estudo: fila e pilha estáticas, lista encadeada, pilha em lista encadeada (verificação de parênteses/colchetes e conversão de expressão infixa para posfixa) e fila de prioridade com lista duplamente encadeada. |

## Tecnologias

- Linguagem C
- Arquivos binários (`fread`, `fwrite`, `fseek`)

## Como compilar e executar

Cada arquivo (exceto `eda2.c`) é um programa independente:

```bash
gcc 1.c -o agenda
./agenda
```

Os arquivos de dados (`.dat` e `.bin`) são criados pelos próprios programas no diretório de execução.

`eda2.c` reúne vários trechos com mais de uma função `main` e tem erros de sintaxe, então serve como material de consulta e não compila como um arquivo único.

## Autor

- Arthur Bertoli
