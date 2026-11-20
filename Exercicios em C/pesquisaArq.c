#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FILE_SIZE 100000 // numero de registros no arquivo (há ainda 1 registro extra, a sentinela)

unsigned int id_min_value, id_max_value; // valor do primeiro e último id criado

typedef struct t_register { // registro grande para fazer o arquivo ficar grande
	unsigned int id_person;
	char name[80];
	char phone_number[30];
	struct s_address {
		int type; // rua, avenida,...
		unsigned int number;
		char street[80];
		char zip_code[10];
		char state_province[50];
		int city[40];
	} address;
} Register;

int generateFile(void);
int linearSearch(unsigned int key);
int sentinelLinearSearch(unsigned int key);
int binarySearch(unsigned int key);
int interpolationSearch(unsigned int key);

int main(void) {
    int i;

    srand((unsigned) time(NULL));

    printf("Criando arquivo...");
    if(generateFile())
		return 1; // saida com erro ao tentar criar o arquivo

	for(i=0; i<20; i++) {
		unsigned int key = (unsigned int) rand() % id_max_value;
		printf("\nProcurando chave %u :\n", key);
		printf("Pesquisa Sequencial: ");
		linearSearch(key);
		printf("Pesquisa Sequencial com Sentinela: ");
		sentinelLinearSearch(key);
		printf("Pesquisa Binária: ");
		binarySearch(key);
        printf("Pesquisa por Interpolação: ");
        interpolationSearch(key);
	}
	return 0;
}

int generateFile(void) {
	FILE *fileOut;
	FILE *fileIn;
	Register r;
	int i;

	memset(&r, 0, sizeof(Register));

	// fopen no lugar de access() (unistd.h), que não existe em todos os compiladores
	if ((fileIn = fopen("arquivo.bin", "rb")) != NULL) {
		printf("\rArquivo já criado anteriormente!\n");

        // armazena primeiro e último id para pesquisa por interpolação
        // (o último registro real fica na posição FILE_SIZE-1; o registro seguinte é a
        // sentinela, que é sobrescrita a cada pesquisa com sentinela)
        if (fread(&r, sizeof(Register), 1, fileIn) != 1) {
            printf("Erro na leitura do arquivo! Apague arquivo.bin e execute novamente.\n");
            fclose(fileIn);
            return 1;
        }
        id_min_value = r.id_person;
        fseek(fileIn, (long)(FILE_SIZE - 1) * (long)sizeof(Register), SEEK_SET);
        if (fread(&r, sizeof(Register), 1, fileIn) != 1) {
            printf("Erro na leitura do arquivo! Apague arquivo.bin e execute novamente.\n");
            fclose(fileIn);
            return 1;
        }
        id_max_value = r.id_person;
        fclose(fileIn);
    } else {
        // cria arquivo ordenado para pesquisas
        if((fileOut = fopen("arquivo.bin", "wb")) == NULL) {
            printf("Erro na abertura do arquivo de saída!");
            return 1; // saída com erro
        }
        id_max_value = 0;
        for(i=0; i<FILE_SIZE; i++) {
            id_max_value = r.id_person = id_max_value + 1 + (unsigned int)(rand() % 5); // próximo id aleatório em sequencia
            if(i==0) id_min_value = r.id_person; // guarda primeiro id para pesquisa por interpolação
            if (fwrite(&r, sizeof(Register), 1, fileOut) != 1) {
                printf("Erro na gravação do arquivo!\n");
                fclose(fileOut);
                return 1;
            }
        }
        fwrite(&r, sizeof(Register), 1, fileOut); // registro extra para sentinela
        fclose(fileOut);
        printf("Arquivo criado com sucesso.\n");
    }
	return 0; // saida sem erro
}

int linearSearch(unsigned int key) {
	FILE *fileIn;
	Register r;
	int count=0;

	if((fileIn = fopen("arquivo.bin", "rb")) == NULL) {
		printf("Erro na abertura do arquivo de entrada!");
		return 2;
	}
	// percorre só os FILE_SIZE registros reais (sem a sentinela) e para se a leitura falhar
	while( count < FILE_SIZE && fread(&r, sizeof(Register), 1, fileIn) == 1 ) {
		if(r.id_person == key) {
			printf("registro %u localizado na posição %d do arquivo!\n", key, count);
			fclose(fileIn);
			return 0; // saída sem erro - registro localizado
		}
        count++;
	}
	fclose(fileIn);
	printf("registro %u NÃO localizado!\n", key);
	return 1; // saida com erro
}

int sentinelLinearSearch(unsigned int key) {
	FILE *fileIn;
	Register r;
	int count=0;

	if((fileIn = fopen("arquivo.bin", "r+b")) == NULL) {
		printf("Erro na abertura do arquivo de entrada!");
		return 1;
	}

	// marca sentinela (chave de busca) no final do arquivo
	memset(&r, 0, sizeof(Register));
	fseek(fileIn, (long)FILE_SIZE * (long)sizeof(Register), SEEK_SET);
	r.id_person = key;
	fwrite(&r, sizeof(Register), 1, fileIn); // TODO: testar se conseguiu gravar
	fseek(fileIn, 0L, SEEK_SET);

	// pesquisa até encontrar registro (a sentinela garante a parada; o teste do fread evita laço infinito)
	while( fread(&r, sizeof(Register), 1, fileIn) == 1 && r.id_person != key ) {
		count++;
	}
	fclose(fileIn);
	if(count < FILE_SIZE) {
		printf("registro %u localizado na posição %d do arquivo!\n", key, count);
		return 0; // saída sem erro - registro localizado
	}
	printf("registro %u NÃO localizado!\n", key);
	return 1; // saida com erro
}

int binarySearch(unsigned int key) {
    // índices com sinal: com unsigned, "middle - 1" com middle == 0 dava a volta
    long low = 0, high = FILE_SIZE - 1; // FILE_SIZE seria a sentinela, que não faz parte dos dados
    FILE *fileIn;
    Register r;
    int count=0;

    if((fileIn = fopen("arquivo.bin", "rb")) == NULL) {
        printf("Erro na abertura do arquivo de entrada!");
        return 2;
    }
    while(low <= high) {
        long middle = (low + high) / 2;
        count++;
        fseek(fileIn, middle * (long)sizeof(Register), SEEK_SET);
        if (fread(&r, sizeof(Register), 1, fileIn) != 1) break;
        if(r.id_person == key) {
            printf("registro %u localizado na posição %ld do arquivo em %d passos!\n", key, middle, count);
            fclose(fileIn);
            return 0; // saída sem erro - registro localizado
        } else if (key < r.id_person) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }
    fclose(fileIn);
    printf("registro %u NÃO localizado - %d passos!\n", key, count);
    return 1; // saida com erro
}

int interpolationSearch(unsigned int key) {
    long low = 0, high = FILE_SIZE - 1;
    unsigned int min = id_min_value, max = id_max_value;
    FILE *fileIn;
    Register r;
    int count=0;

    if((fileIn = fopen("arquivo.bin", "rb")) == NULL) {
        printf("Erro na abertura do arquivo de entrada!");
        return 2;
    }
    // a chave precisa estar entre min e max: fora disso a interpolação sai do intervalo
    while(low <= high && key >= min && key <= max) {
        long middle;
        if (max == min) {
            middle = low; // evita divisão por zero
        } else {
            middle = low + (long)(((double) (high - low) / (max - min)) * (key - min));
        }
        count++;
        fseek(fileIn, middle * (long)sizeof(Register), SEEK_SET);
        if (fread(&r, sizeof(Register), 1, fileIn) != 1) break; // deveria testar se conseguiu ler (arquivo manipulado/removido durante leitura)
        if(r.id_person == key) {
            printf("registro %u localizado na posição %ld do arquivo em %d passos!\n", key, middle, count);
            fclose(fileIn);
            return 0; // saída sem erro - registro localizado
        } else if (key < r.id_person) {
            high = middle - 1;
            max = r.id_person;
        } else {
            low = middle + 1;
            min = r.id_person;
        }
    }
    fclose(fileIn);
    printf("registro %u NÃO localizado - %d passos!\n", key, count);
    return 1; // saida com erro
}
