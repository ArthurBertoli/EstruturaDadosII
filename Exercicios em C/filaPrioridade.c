#include <stdlib.h>
#include <stdio.h>

//exercicio fila de prioridades
//lista duplamente encadeada ordenada pela prioridade (menor número sai primeiro)
struct cel{
    struct cel *ant;
    struct cel *prox;
    int dado;
    int prioridade;
};
typedef struct cel celula;

celula* criar(int dado, int prioridade){
    celula* nova = (celula*)malloc(sizeof(celula));
    if(nova == NULL){
        printf("\nErro ao alocar memória...");
        exit(1);
    }

    nova->dado = dado;
    nova->prioridade = prioridade;
    nova->ant = NULL;
    nova->prox = NULL;

    return nova;
}

void inserir(celula** head, int dado, int prioridade){

    celula* nova = criar(dado, prioridade);

    if(*head == NULL){
        *head = nova;
    } else {
        celula* atual = *head;
        celula* anterior = NULL;


        while (atual != NULL && atual->prioridade <= prioridade) {
            anterior = atual;
            atual = atual->prox;
        }


        if( anterior == NULL) {
            nova->prox = *head;
            (*head)->ant = nova;
            *head = nova;
        } else {
            nova->prox = anterior->prox;
            nova->ant = anterior;

            if (anterior->prox != NULL){
                anterior->prox->ant = nova;
            }

            anterior->prox = nova;
        }
    }
}

void remover(celula** head){
    if (*head == NULL){
        printf("\n Fila vazia");
        return;
    }

    celula* removida = *head;
    *head = (*head)->prox;

    if(*head != NULL){
        (*head)->ant = NULL;
    }

    free(removida);
}

void imprimir(celula* head){
    celula* atual = head;
    while(atual != NULL){
        printf("Dado: %d, Prioridade: %d\n", atual->dado, atual->prioridade);
        atual = atual->prox;
    }
}

int main(void)
{
    celula* fila = NULL;

    inserir(&fila, 5, 2);
    inserir(&fila, 3, 1);
    inserir(&fila, 7, 3);
    inserir(&fila, 1, 0);

    printf("Fila de prioridade:\n");
    imprimir(fila);

    printf("\nRemovendo elemento de maior prioridade:\n");
    remover(&fila);
    imprimir(fila);

    while(fila != NULL){ // libera o restante da fila
        remover(&fila);
    }

    return 0;
}
