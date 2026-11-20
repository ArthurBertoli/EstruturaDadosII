#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

typedef struct {
    char nome[50];
    char telefone[20];
    int dn_dia, dn_mes, dn_ano;
    char cidade[30];
    char cep[12];
    char email[50];
} Contato;

// Descarta o restante da linha digitada
void descartarLinha(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

// Lê uma linha sem o '\n' (o que passar do tamanho é descartado)
void lerLinha(char *buf, size_t tam) {
    if (fgets(buf, (int) tam, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t n = strcspn(buf, "\n");
    if (buf[n] == '\n') {
        buf[n] = '\0';
    } else {
        descartarLinha();
    }
}

// Compara duas strings ignorando maiúsculas/minúsculas
// (substitui strcasecmp, que é POSIX e não existe em todos os compiladores)
int comparaSemCaixa(const char *a, const char *b) {
    while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b)) {
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

// Função para comparação ignorando maiúsculas/minúsculas
int comparar(const void *a, const void *b) {
    return comparaSemCaixa(((const Contato *)a)->nome, ((const Contato *)b)->nome);
}

// Carrega todos os contatos do arquivo (no máximo MAX)
int carregarContatos(const char *arquivo, Contato contatos[], int *qtd) {
    *qtd = 0; // sem arquivo, a agenda começa vazia (antes qtd ficava sem valor)
    FILE *f = fopen(arquivo, "rb");
    if (!f) return 0;

    while (*qtd < MAX && fread(&contatos[*qtd], sizeof(Contato), 1, f) == 1) {
        (*qtd)++;
    }
    fclose(f);
    return 1;
}

// Salva todos os contatos no arquivo
void salvarContatos(const char *arquivo, Contato contatos[], int qtd) {
    FILE *f = fopen(arquivo, "wb");
    if (!f) {
        perror("Erro ao gravar o arquivo");
        return;
    }

    fwrite(contatos, sizeof(Contato), (size_t)qtd, f);
    fclose(f);
}

// Buscar por nome (retorna índice ou -1)
int buscarContato(Contato contatos[], int qtd, const char *nome) {
    for (int i = 0; i < qtd; i++) {
        if (comparaSemCaixa(contatos[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

void imprimirContato(Contato *c) {
    printf("\nNome: %s\nTelefone: %s\nData Nasc: %02d/%02d/%04d\nCidade: %s\nCEP: %s\nEmail: %s\n",
        c->nome, c->telefone, c->dn_dia, c->dn_mes, c->dn_ano, c->cidade, c->cep, c->email);
}

void incluirContato(const char *arquivo) {
    Contato contatos[MAX];
    int qtd;

    carregarContatos(arquivo, contatos, &qtd);
    if (qtd >= MAX) {
        printf("Agenda cheia (limite de %d contatos).\n", MAX);
        return;
    }

    Contato novo;
    memset(&novo, 0, sizeof(Contato));
    printf("Nome: "); lerLinha(novo.nome, sizeof(novo.nome));
    printf("Telefone: "); lerLinha(novo.telefone, sizeof(novo.telefone));
    printf("Data Nasc (dd mm aaaa): ");
    if (scanf("%d %d %d", &novo.dn_dia, &novo.dn_mes, &novo.dn_ano) != 3) {
        novo.dn_dia = novo.dn_mes = novo.dn_ano = 0;
    }
    descartarLinha();
    printf("Cidade: "); lerLinha(novo.cidade, sizeof(novo.cidade));
    printf("CEP: "); lerLinha(novo.cep, sizeof(novo.cep));
    printf("Email: "); lerLinha(novo.email, sizeof(novo.email));

    contatos[qtd++] = novo;

    qsort(contatos, (size_t)qtd, sizeof(Contato), comparar);
    salvarContatos(arquivo, contatos, qtd);
    printf("Contato adicionado e arquivo reordenado.\n");
}

void excluirContato(const char *arquivo) {
    Contato contatos[MAX];
    int qtd;

    carregarContatos(arquivo, contatos, &qtd);

    char nome[50];
    printf("Nome a excluir: ");
    lerLinha(nome, sizeof(nome));

    int i = buscarContato(contatos, qtd, nome);
    if (i == -1) {
        printf("Contato não encontrado.\n");
        return;
    }

    for (; i < qtd - 1; i++) {
        contatos[i] = contatos[i + 1];
    }
    qtd--;

    salvarContatos(arquivo, contatos, qtd);
    printf("Contato removido com sucesso.\n");
}

void buscar(const char *arquivo) {
    Contato contatos[MAX];
    int qtd;
    carregarContatos(arquivo, contatos, &qtd);

    char nome[50];
    printf("Nome a buscar: ");
    lerLinha(nome, sizeof(nome));

    int i = buscarContato(contatos, qtd, nome);
    if (i != -1) {
        imprimirContato(&contatos[i]);
    } else {
        printf("Contato não encontrado.\n");
    }
}

int main(void) {
    const char *arquivo = "agenda_ordenada.dat";
    int opcao = 0;

    do {
        printf("\n1 - Incluir\n2 - Buscar\n3 - Excluir\n0 - Sair\nEscolha: ");
        if (scanf("%d", &opcao) != 1) {
            opcao = feof(stdin) ? 0 : -1; // fim da entrada encerra; texto inválido cai no default
        }
        descartarLinha();

        switch (opcao) {
            case 1: incluirContato(arquivo); break;
            case 2: buscar(arquivo); break;
            case 3: excluirContato(arquivo); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opção inválida\n");
        }
    } while (opcao != 0);

    return 0;
}
