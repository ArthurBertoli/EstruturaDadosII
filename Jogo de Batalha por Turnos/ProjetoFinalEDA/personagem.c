#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "personagem.h"
#include "mapa.h"

Personagem* criarPersonagem(const char* nome, int hp, int ataque, int x, int y, int equipe) {
    Personagem* p = (Personagem*) malloc(sizeof(Personagem));
    if (p == NULL) {
        fprintf(stderr, "Erro: Falha na alocação de memória para Personagem '%s'.\n", nome);
        exit(EXIT_FAILURE);
    }
    /* copia limitada ao tamanho do campo, sempre terminada em '\0' */
    strncpy(p->nome, nome, sizeof(p->nome) - 1);
    p->nome[sizeof(p->nome) - 1] = '\0';
    p->hp = hp;
    p->ataque = ataque;
    p->x = x;
    p->y = y;
    p->equipe = equipe;
    p->left = NULL;
    p->right = NULL;
    p->height = 1;
    return p;
}

void atacar(Personagem* atacante, Personagem* alvo) {
    printf("%s ataca %s causando %d de dano!\n", atacante->nome, alvo->nome, atacante->ataque);
    alvo->hp -= atacante->ataque;
}

void mover(Personagem* p, int dx, int dy) {
    p->x += dx;
    p->y += dy;
}

int getAltura(Personagem* no) {
    if (no == NULL)
        return 0;
    return no->height;
}

static void atualizarAltura(Personagem* no) {
    if (no != NULL) {
        int leftHeight = getAltura(no->left);
        int rightHeight = getAltura(no->right);
        no->height = 1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight);
    }
}

int getBalanceamento(Personagem* no) {
    if (no == NULL)
        return 0;
    return getAltura(no->left) - getAltura(no->right);
}

Personagem* rotacaoDireita(Personagem* y) {
    Personagem* x = y->left;
    Personagem* T2 = x->right;

    x->right = y;
    y->left = T2;

    atualizarAltura(y);
    atualizarAltura(x);

    return x;
}

Personagem* rotacaoEsquerda(Personagem* x) {
    Personagem* y = x->right;
    Personagem* T2 = y->left;

    y->left = x;
    x->right = T2;

    atualizarAltura(x);
    atualizarAltura(y);

    return y;
}

/* Atualiza a altura do nó e aplica as rotações necessárias (usado na remoção). */
static Personagem* balancearNo(Personagem* no) {
    if (no == NULL)
        return NULL;

    atualizarAltura(no);

    int balanceamento = getBalanceamento(no);

    if (balanceamento > 1 && getBalanceamento(no->left) >= 0)
        return rotacaoDireita(no);

    if (balanceamento > 1 && getBalanceamento(no->left) < 0) {
        no->left = rotacaoEsquerda(no->left);
        return rotacaoDireita(no);
    }

    if (balanceamento < -1 && getBalanceamento(no->right) <= 0)
        return rotacaoEsquerda(no);

    if (balanceamento < -1 && getBalanceamento(no->right) > 0) {
        no->right = rotacaoDireita(no->right);
        return rotacaoEsquerda(no);
    }

    return no;
}

Personagem* inserirPersonagemAVL(Personagem* no, Personagem* novoPersonagem) {
    if (no == NULL)
        return novoPersonagem;

    int cmp = strcmp(novoPersonagem->nome, no->nome);

    if (cmp < 0)
        no->left = inserirPersonagemAVL(no->left, novoPersonagem);
    else if (cmp > 0)
        no->right = inserirPersonagemAVL(no->right, novoPersonagem);
    else
        return no;
    atualizarAltura(no);

    int balanceamento = getBalanceamento(no);

    if (balanceamento > 1 && strcmp(novoPersonagem->nome, no->left->nome) < 0)
        return rotacaoDireita(no);

    if (balanceamento < -1 && strcmp(novoPersonagem->nome, no->right->nome) > 0)
        return rotacaoEsquerda(no);

    if (balanceamento > 1 && strcmp(novoPersonagem->nome, no->left->nome) > 0) {
        no->left = rotacaoEsquerda(no->left);
        return rotacaoDireita(no);
    }

    if (balanceamento < -1 && strcmp(novoPersonagem->nome, no->right->nome) < 0) {
        no->right = rotacaoDireita(no->right);
        return rotacaoEsquerda(no);
    }

    return no;
}

/* Desliga o menor nó da subárvore e o devolve em *minimo. */
static Personagem* desligarMinimoAVL(Personagem* no, Personagem** minimo) {
    if (no->left == NULL) {
        *minimo = no;
        return no->right;
    }
    no->left = desligarMinimoAVL(no->left, minimo);
    return balancearNo(no);
}

/*
 * Remove da árvore o personagem com o nome informado.
 * Os nós são religados (e não copiados), e o personagem removido NÃO é
 * liberado aqui: ele ainda pode estar na fila de turnos, que é quem o libera.
 * Copiar os dados de um nó para outro e liberar o nó de origem deixava
 * ponteiros inválidos na fila de turnos.
 */
Personagem* removerPersonagemAVL(Personagem* no, const char* nome) {
    if (no == NULL)
        return no;

    int cmp = strcmp(nome, no->nome);

    if (cmp < 0) {
        no->left = removerPersonagemAVL(no->left, nome);
    } else if (cmp > 0) {
        no->right = removerPersonagemAVL(no->right, nome);
    } else {
        Personagem* esquerda = no->left;
        Personagem* direita = no->right;

        no->left = NULL;
        no->right = NULL;
        no->height = 1;

        if (esquerda == NULL)
            return direita;
        if (direita == NULL)
            return esquerda;

        Personagem* sucessor = NULL;
        direita = desligarMinimoAVL(direita, &sucessor);
        sucessor->left = esquerda;
        sucessor->right = direita;
        no = sucessor;
    }

    return balancearNo(no);
}

void liberarArvoreAVL(Personagem* no) {
    if (no != NULL) {
        liberarArvoreAVL(no->left);
        liberarArvoreAVL(no->right);
        free(no);
    }
}

/* Procura qualquer personagem com HP <= 0 na árvore. */
static Personagem* encontrarMortoAVL(Personagem* no) {
    if (no == NULL)
        return NULL;
    if (no->hp <= 0)
        return no;
    Personagem* morto = encontrarMortoAVL(no->left);
    if (morto != NULL)
        return morto;
    return encontrarMortoAVL(no->right);
}

/*
 * Tira da árvore (sem liberar) todos os personagens com HP <= 0.
 * Remove um de cada vez a partir da raiz, para a árvore continuar balanceada.
 */
Personagem* removerMortosAVL(Personagem* raiz) {
    Personagem* morto;
    while ((morto = encontrarMortoAVL(raiz)) != NULL) {
        printf("%s foi eliminado!\n", morto->nome);
        raiz = removerPersonagemAVL(raiz, morto->nome);
    }
    return raiz;
}

static double calcularDistancia(const Personagem* p1, const Personagem* p2) {
    double dx = p1->x - p2->x;
    double dy = p1->y - p2->y;
    return sqrt(dx * dx + dy * dy);
}

/* Antes era uma função aninhada (extensão do GCC); agora é uma função comum. */
static void encontrarAlvoProximoRecursivo(Personagem* no, const Personagem* atacante,
                                          Personagem** alvoMaisProximo, double* menorDistancia) {
    if (no == NULL) {
        return;
    }

    if (no->equipe != atacante->equipe && no->hp > 0) {
        double distancia = calcularDistancia(atacante, no);

        if (distancia <= 1.5) {
            if (*alvoMaisProximo == NULL || distancia < *menorDistancia) {
                *menorDistancia = distancia;
                *alvoMaisProximo = no;
            }
        }
    }

    encontrarAlvoProximoRecursivo(no->left, atacante, alvoMaisProximo, menorDistancia);

    encontrarAlvoProximoRecursivo(no->right, atacante, alvoMaisProximo, menorDistancia);
}

Personagem* encontrarAlvoProximoAVL(Personagem* atacante, Personagem* raizArvore) {
    Personagem* alvoMaisProximo = NULL;
    double menorDistancia = -1.0;

    encontrarAlvoProximoRecursivo(raizArvore, atacante, &alvoMaisProximo, &menorDistancia);
    return alvoMaisProximo;
}

void contarEquipesAVL(Personagem* no, int* herois, int* inimigos) {
    if (no == NULL) {
        return;
    }
    contarEquipesAVL(no->left, herois, inimigos);
    if (no->hp > 0) {
        if (no->equipe == 0) {
            (*herois)++;
        } else {
            (*inimigos)++;
        }
    }
    contarEquipesAVL(no->right, herois, inimigos);
}

void atualizarMapaAVL(Personagem* no) {
    if (no == NULL) {
        return;
    }
    atualizarMapaAVL(no->left);
    if (no->hp > 0) {
        char c = (no->equipe == 0) ? 'H' : 'I';
        if (no->x >= 0 && no->x < TAM && no->y >= 0 && no->y < TAM) {
            mapa[no->x][no->y] = c;
        }
    }
    atualizarMapaAVL(no->right);
}
