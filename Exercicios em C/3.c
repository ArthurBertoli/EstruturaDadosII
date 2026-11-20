#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define ARQUIVO "dados.dat"

typedef struct {
    char nome[50];
    char telefone[20];
    int dn_dia, dn_mes, dn_ano;
    char cidade[30];
    char cep[12];
    char email[50];
} Contato;

typedef struct {
    char cidade[30];
    int posicoes[MAX];
    int qtd;
} IndiceCidade;

IndiceCidade indices[MAX];
int totalIndices = 0;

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

// Função para (re)carregar o índice invertido a partir do arquivo
void carregarIndice(void) {
    totalIndices = 0; // descarta o índice anterior

    FILE *fp = fopen(ARQUIVO, "rb");
    if (!fp) return;

    Contato c;
    int pos = 0;
    while (fread(&c, sizeof(Contato), 1, fp) == 1) {
        if (strcmp(c.nome, "__REMOVIDO__") == 0) {
            pos++;
            continue;
        }

        int i;
        for (i = 0; i < totalIndices; i++) {
            if (strcmp(indices[i].cidade, c.cidade) == 0) break;
        }

        if (i == totalIndices) {
            if (totalIndices >= MAX) { // sem espaço para uma nova cidade
                printf("Aviso: limite de %d cidades no índice atingido.\n", MAX);
                pos++;
                continue;
            }
            strcpy(indices[totalIndices].cidade, c.cidade);
            indices[totalIndices].qtd = 0;
            totalIndices++;
        }

        if (indices[i].qtd < MAX) {
            indices[i].posicoes[indices[i].qtd++] = pos;
        } else {
            printf("Aviso: limite de %d registros para a cidade %s atingido.\n", MAX, c.cidade);
        }
        pos++;
    }
    fclose(fp);
}

// Listar pessoas por cidade
void listarPorCidade(char cidade[]) {
    int i;
    for (i = 0; i < totalIndices; i++) {
        if (strcmp(indices[i].cidade, cidade) == 0) break;
    }

    if (i == totalIndices) {
        printf("Nenhum registro encontrado para a cidade %s\n", cidade);
        return;
    }

    FILE *fp = fopen(ARQUIVO, "rb");
    if (!fp) {
        perror("Erro ao abrir o arquivo");
        return;
    }
    Contato c;
    for (int j = 0; j < indices[i].qtd; j++) {
        fseek(fp, (long)indices[i].posicoes[j] * (long)sizeof(Contato), SEEK_SET);
        if (fread(&c, sizeof(Contato), 1, fp) == 1) {
            printf("Nome: %s, Email: %s\n", c.nome, c.email);
        }
    }
    fclose(fp);
}

// Adicionar novo contato
void adicionarContato(void) {
    FILE *fp = fopen(ARQUIVO, "ab");
    if (!fp) {
        perror("Erro ao abrir o arquivo");
        return;
    }
    Contato c;
    memset(&c, 0, sizeof(Contato));

    printf("Nome: "); lerLinha(c.nome, sizeof(c.nome));
    printf("Telefone: "); lerLinha(c.telefone, sizeof(c.telefone));
    printf("Nascimento (dia mes ano): ");
    if (scanf("%d %d %d", &c.dn_dia, &c.dn_mes, &c.dn_ano) != 3) {
        c.dn_dia = c.dn_mes = c.dn_ano = 0;
    }
    descartarLinha();
    printf("Cidade: "); lerLinha(c.cidade, sizeof(c.cidade));
    printf("CEP: "); lerLinha(c.cep, sizeof(c.cep));
    printf("Email: "); lerLinha(c.email, sizeof(c.email));

    fwrite(&c, sizeof(Contato), 1, fp);
    fclose(fp);

    printf("Contato adicionado com sucesso!\n");
}

// Excluir contato por nome (exclusão lógica)
void excluirContato(char nome[]) {
    FILE *fp = fopen(ARQUIVO, "r+b");
    if (!fp) {
        printf("Contato não encontrado.\n");
        return;
    }

    Contato c;
    int pos = 0;
    while (fread(&c, sizeof(Contato), 1, fp) == 1) {
        if (strcmp(c.nome, nome) == 0) {
            strcpy(c.nome, "__REMOVIDO__");
            fseek(fp, (long)pos * (long)sizeof(Contato), SEEK_SET);
            fwrite(&c, sizeof(Contato), 1, fp);
            printf("Contato excluído com sucesso.\n");
            fclose(fp);
            return;
        }
        pos++;
    }

    printf("Contato não encontrado.\n");
    fclose(fp);
}

int main(void) {
    int opcao = 0;
    char entrada[50];

    carregarIndice();

    do {
        printf("\n=== MENU ===\n");
        printf("1. Listar por cidade\n");
        printf("2. Adicionar contato\n");
        printf("3. Excluir contato por nome\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        if (scanf("%d", &opcao) != 1) {
            opcao = feof(stdin) ? 0 : -1; // fim da entrada encerra; texto inválido cai no default
        }
        descartarLinha(); // limpar buffer

        switch (opcao) {
            case 1:
                printf("Digite a cidade: ");
                lerLinha(entrada, 30);
                listarPorCidade(entrada);
                break;

            case 2:
                adicionarContato();
                carregarIndice(); // mantém o índice atualizado com o novo registro
                break;

            case 3:
                printf("Digite o nome da pessoa a excluir: ");
                lerLinha(entrada, sizeof(entrada));
                excluirContato(entrada);
                carregarIndice(); // remove do índice o registro excluído
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    return 0;
}
