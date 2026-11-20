# Jogo de Batalha por Turnos ⚔️

> Projeto da disciplina **Estrutura de Dados II** — Ciência da Computação, UDESC.

## Sobre

Jogo de estratégia por turnos que roda no terminal. Duas equipes (heróis e inimigos) se enfrentam em um mapa 5x5: a cada turno um personagem ataca o inimigo mais próximo, se houver algum ao alcance, ou se move aleatoriamente. Personagens com HP zerado são eliminados, e a partida termina quando uma das equipes não tem mais ninguém vivo.

O projeto aplica estruturas de dados vistas na disciplina: os personagens ficam em uma **árvore AVL** e a ordem de jogada é controlada por uma **fila encadeada**.

## Funcionalidades

- **Árvore AVL de personagens** (chave = nome): inserção e remoção com rotações simples e duplas, cálculo de altura e fator de balanceamento.
- **Fila de turnos** (lista encadeada): cada personagem joga na sua vez e, se continuar vivo, volta para o fim da fila.
- **Mapa 5x5** redesenhado a cada turno, com `H` para heróis, `I` para inimigos e `.` para casas vazias.
- **Combate**: o personagem procura, percorrendo a AVL, o inimigo vivo mais próximo a uma distância euclidiana de até 1,5 (casas vizinhas, inclusive na diagonal) e causa dano igual ao seu ataque.
- **Movimento aleatório** de uma casa, inclusive na diagonal, quando não há alvo; movimentos para fora do mapa são bloqueados.
- **Remoção dos mortos** da árvore ao fim de cada turno (a árvore continua balanceada), e contagem de sobreviventes por equipe. O personagem morto só é liberado da memória quando sai da fila de turnos.
- **Resultado final**: vitória dos heróis, vitória dos inimigos ou empate.

A partida começa com quatro personagens fixos: `Heroi1` e `Heroi2` no canto superior esquerdo, `Inimigo1` e `Inimigo2` no canto inferior direito.

## Tecnologias

- Linguagem C
- GCC e Make

## Estrutura

```
ProjetoFinalEDA/
├── main.c           # laço principal do jogo, turnos e condição de fim
├── personagem.c/.h  # struct Personagem, árvore AVL, ataque, movimento e busca de alvo
├── mapa.c/.h        # matriz 5x5 do tabuleiro e sua exibição
├── turno.c/.h       # fila encadeada de turnos (enfileirar/desenfileirar)
├── Makefile         # compila tudo (com -lm) e gera o executável "jogo"
├── rodar_jogo.bat   # executa jogo.exe no Windows
└── SlidesJogo.pdf   # slides de apresentação do projeto
```

## Como compilar e executar

Dentro da pasta `ProjetoFinalEDA`:

```bash
make
./jogo
```

Sem o Make, dá para compilar direto (o `-lm` liga a biblioteca matemática, usada por `sqrt`):

```bash
gcc *.c -o jogo -lm
./jogo
```

`make clean` apaga o executável. No Windows (MinGW), o Make pode se chamar `mingw32-make`; depois de compilar, também dá para executar com `rodar_jogo.bat`.

O código segue o C99 padrão (sem extensões do GCC), então também compila com Clang.

## Autores

- Arthur Bertoli Silva
