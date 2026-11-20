#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "personagem.h"
#include "mapa.h"
#include "turno.h"

static int checarFim(Personagem* raiz_avl) {
    int herois = 0, inimigos = 0;
    contarEquipesAVL(raiz_avl, &herois, &inimigos);
    return (herois == 0 || inimigos == 0);
}

int main(void) {
    srand((unsigned) time(NULL));

    Personagem* raiz_avl = NULL;
    NoFila* fila = NULL;

    inicializarMapa();

    Personagem* h1 = criarPersonagem("Heroi1", 10, 3, 0, 0, 0);
    Personagem* h2 = criarPersonagem("Heroi2", 10, 2, 0, 1, 0);
    Personagem* i1 = criarPersonagem("Inimigo1", 8, 2, 4, 4, 1);
    Personagem* i2 = criarPersonagem("Inimigo2", 9, 3, 4, 3, 1);

    raiz_avl = inserirPersonagemAVL(raiz_avl, h1);
    raiz_avl = inserirPersonagemAVL(raiz_avl, h2);
    raiz_avl = inserirPersonagemAVL(raiz_avl, i1);
    raiz_avl = inserirPersonagemAVL(raiz_avl, i2);

    enfileirar(&fila, h1);
    enfileirar(&fila, h2);
    enfileirar(&fila, i1);
    enfileirar(&fila, i2);

    /*
     * Posse da memória: personagens vivos ficam na árvore e na fila; ao morrer,
     * saem da árvore (removerMortosAVL não libera) e são liberados quando
     * saem da fila. Assim nenhum ponteiro da fila fica inválido.
     */
    int turno_num = 1;
    while (!checarFim(raiz_avl)) {
        Personagem* atual = desenfileirar(&fila);
        if (atual == NULL) {
            break; /* não deveria acontecer: ainda há personagens vivos */
        }

        printf("\n--- TURNO %d ---\n", turno_num++);
        atualizarMapa(raiz_avl);
        exibirMapa();

        if (atual->hp <= 0) {
            /* já tinha sido retirado da árvore no turno em que morreu */
            printf("%s foi removido da fila (ja estava morto).\n", atual->nome);
            free(atual);
            continue;
        }

        printf("\nTurno de %s (HP: %d - Pos: (%d,%d)): ", atual->nome, atual->hp, atual->x, atual->y);
        Personagem* alvo = encontrarAlvoProximoAVL(atual, raiz_avl);
        if (alvo != NULL) {
            atacar(atual, alvo);
        } else {
            int dx = (rand() % 3) - 1;
            int dy = (rand() % 3) - 1;

            int nova_x = atual->x + dx;
            int nova_y = atual->y + dy;

            if (nova_x >= 0 && nova_x < TAM && nova_y >= 0 && nova_y < TAM) {
                mover(atual, dx, dy);
                printf("%s moveu para (%d, %d).\n", atual->nome, atual->x, atual->y);
            } else {
                printf("%s nao pode se mover para fora do mapa.\n", atual->nome);
            }
        }

        raiz_avl = removerMortosAVL(raiz_avl);

        /* o atacante nunca perde HP no próprio turno, então volta para a fila */
        enfileirar(&fila, atual);
    }

    printf("\nFim de jogo!\n");
    int herois_restantes = 0, inimigos_restantes = 0;
    contarEquipesAVL(raiz_avl, &herois_restantes, &inimigos_restantes);
    if (herois_restantes > 0) {
        printf("Vitoria dos Herois!\n");
    } else if (inimigos_restantes > 0) {
        printf("Vitoria dos Inimigos!\n");
    } else {
        printf("Empate (todos foram eliminados).\n");
    }

    /* mortos que ainda estavam na fila (fora da árvore) são liberados aqui;
       os vivos continuam na árvore e são liberados por liberarArvoreAVL */
    Personagem* p;
    while ((p = desenfileirar(&fila)) != NULL) {
        if (p->hp <= 0) {
            free(p);
        }
    }
    liberarArvoreAVL(raiz_avl);

    return 0;
}
