#include <stdlib.h>
#include <stdio.h>

//lista encadeada -> linked list
//ordenada, ponteiro, nós
//le = nó cabeça (não guarda valor), os elementos começam em le->prox

struct st_no
{
    int valor;
    struct st_no *prox;
};

typedef struct st_no no;

int vazia(no *le){
    if(le->prox == NULL){
        return 1;
    }else{
        return 0;
    }
}

void inicia(no *le){
    le->prox = NULL;
}

void libera(no *le){
    if(!vazia(le)){
        no *proxNo, *atual;
        atual = le->prox;
        while (atual != NULL){
            proxNo = atual->prox;
            free(atual);
            atual = proxNo;
        }
        le->prox = NULL; // a lista fica vazia (sem ponteiro para nós já liberados)
    }
}

void exibe(no *le){
    if(vazia(le)){
        printf("\nA lista esta vazia...");
        return;
    }

    no *temp;
    temp = le->prox;

    printf("\nLista: ");
    while (temp != NULL){
        printf("%d ", temp->valor);
        temp = temp->prox;
    }
    printf("\n\n");
}

void insereInicio(no *le){
    no *novo = (no*)malloc(sizeof(no));
    if(!novo){
        printf("\nMemória indisponível...");
        exit(1);
    }
    printf("\nInforme o valor: ");
    if(scanf("%d", &novo->valor) != 1){
        printf("\nValor inválido...");
        free(novo);
        return;
    }

    no *oldHead = le->prox;
    le->prox = novo;
    novo->prox = oldHead;
}

void insereFim(no *le){
    no *novo = (no*)malloc(sizeof(no));
    if(!novo){
        printf("\nMemória indisponível...");
        exit(1);
    }
    printf("\nInforme o valor: ");
    if(scanf("%d", &novo->valor) != 1){
        printf("\nValor inválido...");
        free(novo);
        return;
    }

    novo->prox = NULL;

    if(vazia(le)){
        le->prox = novo;
    }else{
        no *temp = le->prox;

        while (temp->prox != NULL)
        {
            temp = temp->prox;
        }
        temp->prox = novo;
    }
}

void opcao(no *le, int op){
    switch (op)
    {
    case 0:
        libera(le);
        break;
    case 1:
        exibe(le);
        break;
    case 2:
        insereInicio(le);
        break;
    case 3:
        insereFim(le);
        break;
    case 4:
        libera(le); // zerar: libera os nós antes de reiniciar (só inicia vazava memória)
        inicia(le);
        break;
    default:
        printf("\nNúmero inválido...");
        break;
    }
}

int menu(void){
    int opt;
    printf("\nEscolha:");
    printf("\n0. libera (e sai)");
    printf("\n1. exibe");
    printf("\n2. insere inicio");
    printf("\n3. insere fim");
    printf("\n4. zerar");
    printf("\nOpção: ");

    // antes a função não lia nada e devolvia opt sem valor
    if(scanf("%d", &opt) != 1){
        int c;
        while((c = getchar()) != '\n' && c != EOF){}
        if(c == EOF) return 0; // fim da entrada: libera e sai
        return -1;             // entrada inválida
    }
    return opt;
}

int main(void){
    no *le = (no*)malloc(sizeof(no));

    if(!le){
        printf("Sem memoria");
        exit(1);
    }
    inicia(le);
    int opt;

    do{
        opt = menu();
        opcao(le, opt);
    }while(opt);
    free(le);
    return 0;
}
