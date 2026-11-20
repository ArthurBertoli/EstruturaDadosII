#include <stdlib.h>
#include <stdio.h>

//fila -> fila de banco, ordem de chegada, entra primeiro sai primeiro, elemento adicionado vai para o final.
//FIFO -> first in first out
//head/tail, head = primeiro elemento, tail = elementos da fila
//obs.: fila estática simples (não circular): depois que tail chega em TAMFILA,
//é preciso limpar a fila (opção 3) para voltar a inserir.
#define TAMFILA 10

int fila[TAMFILA] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int head = 0;
int tail = 0;

void lista_elementos(void){
    printf("\nLista atual:");
    for(int i = 0; i < TAMFILA; i++){
        printf("-");
        printf("|%d|", fila[i]);
        printf("-");
    }
    printf("\nHead: %d\n", head);
    printf("Tail: %d\n", tail);
    printf("\n\n");
}

void enqueue(void){
    int val;
    if(tail < TAMFILA){
        printf("\nInforme o valor: ");
        if(scanf("%d", &val) != 1){
            printf("\nValor invalido..");
            return;
        }
        fila[tail] = val;
        tail = tail + 1;
        lista_elementos();
    }else{
        printf("\nA fila esta cheia..");
    }
}

void dequeue(void){
    if(head < tail){
        fila[head] = 0;
        head = head + 1;
        lista_elementos();
    }else{
        printf("\nA fila esta vazia..");
    }
}

void clear(void){
    for(int i = 0; i < TAMFILA; i++){
        fila[i] = 0;
    }
    head = 0;
    tail = 0;
}


int main(void){

    int opcao = 0;

    do{
        printf("\nSelecione a opção:");
        printf("\n1. Inserir");
        printf("\n2. Remover");
        printf("\n3. Limpar a fila");
        printf("\n4. Listar");
        printf("\n-1 Sair");
        printf("\nOpção: ");
        if(scanf("%d", &opcao) != 1){
            int c;
            while((c = getchar()) != '\n' && c != EOF){}
            if(c == EOF) break; // fim da entrada
            opcao = 0;          // entrada inválida cai no default
        }

        switch (opcao){
            case 1:
            enqueue();
            break;

            case 2:
            dequeue();
            break;

            case 3:
            clear();
            break;

            case 4:
            lista_elementos();
            break;

            case -1:
            break;

            default:
            printf("\nDigite um numero valido");
        }


    }while(opcao != -1);

    return 0;
}
