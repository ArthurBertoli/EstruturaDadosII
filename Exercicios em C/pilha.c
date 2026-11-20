#include <stdlib.h>
#include <stdio.h>

//pilha
//FILO -> first in last out

#define TAMPILHA 10

int pilha[TAMPILHA] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int topo = 0;

void listaPilha(void); // protótipo: push e pop usam listaPilha antes da definição

void push(void){
    int val;
    printf("\nInforme o valor:" );
    if(scanf("%d", &val) != 1){
        printf("\nValor invalido...");
        return;
    }
    if(topo < TAMPILHA){
        pilha[topo] = val;
        topo = topo + 1;
        listaPilha();
    }else{
        printf("\nPilha cheia...");
    }
}

void pop(void){
    if(topo > 0){ // com topo == 0 a pilha está vazia (antes acessava pilha[-1])
        pilha[topo - 1] = 0;
        topo = topo -1;
        listaPilha();
    }else{
        printf("\nPilha vazia...");
    }
}

void clear(void){
    for(int i = 0; i < TAMPILHA; i++){
        pilha[i] = 0;
    }
    topo = 0;
}

void listaPilha(void){
    printf("\nPilha atual: ");
    for(int i = 0; i< TAMPILHA; i++){
        printf("-");
        printf("|%d|", pilha[i]);
        printf("-");
    }
    printf("\nTopo: %d", topo);
    printf("\n\n");
}

int main(void){

    int opcao = 0;

    do{
        printf("\nSelecione a opção:");
        printf("\n1. Empilhar (push)");
        printf("\n2. Desempilhar (pop)");
        printf("\n3. Limpar a pilha");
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
            push();
            break;

            case 2:
            pop();
            break;

            case 3:
            clear();
            break;

            case 4:
            listaPilha();
            break;

            case -1:
            break;

            default:
            printf("\nDigite um numero valido");
        }

    }while(opcao != -1);

    return 0;
}
