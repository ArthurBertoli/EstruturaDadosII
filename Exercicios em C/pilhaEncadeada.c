#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//exercicio pilha implementada em uma lista encadeada
//Exercício 1, usei de base o que estava no texto:
typedef struct celula {
    char conteudo;
    struct celula *prox;
} celula;

celula *topo = NULL;

void empilha (char conteudo) {
    celula *nova;
    nova = malloc (sizeof (celula));
    if(nova == NULL){
        printf("\nErro ao alocar memória...");
        exit(1);
    }
    nova->conteudo = conteudo;
    nova->prox = topo;
    topo = nova;
}

// só deve ser chamada com a pilha não vazia
char desempilha (void) {
    celula *p;
    p = topo;
    char x = p->conteudo;
    topo = topo->prox;
    free (p);
    return x;
}

int pilhavazia (void) {
    return topo == NULL;
}

void esvaziaPilha (void) {
    while (!pilhavazia())
        desempilha();
}

//Remodelagem da função bemFormada:
//empilha apenas '(' e '[', então outros caracteres (letras, operadores) são ignorados
int bemFormada (char s[]){
    int resultado = 1;
    esvaziaPilha();
    for (int i = 0; s[i] != '\0' && resultado; ++i) {
        char c;
        switch (s[i]) {
        case ')':
            if (pilhavazia()) { resultado = 0; break; }
            c = desempilha();
            if (c != '(') resultado = 0;
            break;
        case ']':
            if (pilhavazia()) { resultado = 0; break; }
            c = desempilha();
            if (c != '[') resultado = 0;
            break;
        case '(':
        case '[':
            empilha (s[i]);
            break;
        default:
            break;
        }
    }
    if (resultado) resultado = pilhavazia();
    esvaziaPilha(); // não deixa sobras na pilha para a próxima chamada
    return resultado;
}

//Remodelagem da função infixaParaPosfixa:
//a expressão deve estar bem formada; como no texto base, pode vir toda entre parênteses
char *infixaParaPosfixa (char *inf) {
    size_t n = strlen (inf);
    char *posf;
    posf = malloc ((n+1) * sizeof (char));
    if (posf == NULL) {
        printf("\nErro ao alocar memória...");
        exit(1);
    }

    esvaziaPilha();
    int j = 0;
    char x;
    for (int i = 0; inf[i] != '\0'; ++i) {
        switch (inf[i]) {
            case '(':
                empilha (inf[i]);
                break;
            case ')':
                while (!pilhavazia() && (x = desempilha ()) != '(') {
                    posf[j++] = x;
                }
                break;
            case '+':
            case '-':
                // desempilha até o '(' (sem retirá-lo); antes desempilhava a pilha vazia
                while (!pilhavazia() && topo->conteudo != '(') {
                    posf[j++] = desempilha ();
                }
                empilha (inf[i]);
                break;
            case '*':
            case '/':
                if(topo != NULL && (topo->conteudo == '*' || topo->conteudo == '/')){
                    x = desempilha ();
                    posf[j++] = x;
                }
                empilha (inf[i]);
                break;
            default:
                posf[j++] = inf[i];
        }
    }
    while (topo != NULL){
        x = desempilha();
        if (x != '(') posf[j++] = x;
    }
    posf[j] = '\0';
    return posf;
}

int main (void) {
    char *testes[] = { "([()])", "(()]", "((a+b)*[c])", ")(" };
    int qtd = (int)(sizeof(testes) / sizeof(testes[0]));

    printf("bemFormada:\n");
    for (int i = 0; i < qtd; i++) {
        printf("  %-14s -> %s\n", testes[i], bemFormada(testes[i]) ? "bem formada" : "mal formada");
    }

    char expressao[] = "(A*(B+C)/D-E)";
    char *posfixa = infixaParaPosfixa(expressao);
    printf("\ninfixa:  %s\nposfixa: %s\n", expressao, posfixa); // esperado: ABC+*D/E-
    free(posfixa);

    return 0;
}
