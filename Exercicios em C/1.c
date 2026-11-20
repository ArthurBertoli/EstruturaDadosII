#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void adicionarContato(const char* nome_arquivo) {
    FILE *file = fopen(nome_arquivo, "ab");
    if (!file) {
        perror("Erro ao abrir o arquivo");
        return;
    }

    Contato c;
    memset(&c, 0, sizeof(Contato));
    printf("Nome: ");
    lerLinha(c.nome, sizeof(c.nome));

    printf("Telefone: ");
    lerLinha(c.telefone, sizeof(c.telefone));

    printf("Data de nascimento (dia mes ano): ");
    if (scanf("%d %d %d", &c.dn_dia, &c.dn_mes, &c.dn_ano) != 3) {
        c.dn_dia = c.dn_mes = c.dn_ano = 0;
    }
    descartarLinha(); // Consumir o resto da linha do scanf

    printf("Cidade: ");
    lerLinha(c.cidade, sizeof(c.cidade));

    printf("CEP: ");
    lerLinha(c.cep, sizeof(c.cep));

    printf("Email: ");
    lerLinha(c.email, sizeof(c.email));

    fwrite(&c, sizeof(Contato), 1, file);
    fclose(file);
    printf("Contato salvo com sucesso.\n");
}

void buscarContato(const char* nome_arquivo) {
    FILE *file = fopen(nome_arquivo, "rb");
    if (!file) {
        perror("Erro ao abrir o arquivo");
        return;
    }

    char nome_busca[50];
    printf("Digite o nome a buscar: ");
    lerLinha(nome_busca, sizeof(nome_busca));

    Contato c;
    int encontrado = 0;
    while (fread(&c, sizeof(Contato), 1, file) == 1) {
        if (strcmp(c.nome, nome_busca) == 0) {
            printf("\nContato encontrado:\n");
            printf("Nome: %s\nTelefone: %s\nData de nascimento: %02d/%02d/%04d\nCidade: %s\nCEP: %s\nEmail: %s\n",
                c.nome, c.telefone, c.dn_dia, c.dn_mes, c.dn_ano, c.cidade, c.cep, c.email);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Contato não encontrado.\n");
    }

    fclose(file);
}

int main(void) {
    const char* nome_arquivo = "agenda.dat";
    int opcao = 0;

    do {
        printf("\n1 - Adicionar contato\n2 - Buscar contato\n0 - Sair\nEscolha: ");
        if (scanf("%d", &opcao) != 1) {
            opcao = feof(stdin) ? 0 : -1; // fim da entrada encerra; texto inválido cai no default
        }
        descartarLinha(); // Consumir o resto da linha do scanf

        switch(opcao) {
            case 1:
                adicionarContato(nome_arquivo);
                break;
            case 2:
                buscarContato(nome_arquivo);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opção inválida.\n");
        }
    } while(opcao != 0);

    return 0;
}

//gcc 1.c -o agenda
//./agenda
