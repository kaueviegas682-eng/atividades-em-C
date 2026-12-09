
#include <stdio.h>
#include <string.h>

#define TAM 12

typedef struct {
    char nome[100];
    float preco;
} Produto;

int main() {

    int vetor[TAM];
    int distintos[TAM];
    int ocorrencias[TAM];

    int pares[TAM];
    int qtdDistintos = 0;
    int qtdPares = 0;

    Produto produtos[TAM];
    int qtdProdutos = 0;

    int i, j, k;

    // 1. Leitura dos 12 numeros
    printf("Digite 12 numeros inteiros:\n");

    for (i = 0; i < TAM; i++) {
        printf("Numero %d: ", i + 1);
        scanf("%d", &vetor[i]);
    }

    // 2. Identificar numeros distintos e contar ocorrencias
    for (i = 0; i < TAM; i++) {

        int encontrou = 0;

        for (j = 0; j < qtdDistintos; j++) {
            if (vetor[i] == distintos[j]) {
                encontrou = 1;
                ocorrencias[j]++;
                break;
            }
        }

        if (encontrou == 0) {
            distintos[qtdDistintos] = vetor[i];
            ocorrencias[qtdDistintos] = 1;
            qtdDistintos++;
        }
    }

    // 3. Separar numeros com ocorrencias pares
    for (i = 0; i < qtdDistintos; i++) {

        if (ocorrencias[i] % 2 == 0) {
            pares[qtdPares] = distintos[i];
            qtdPares++;
        }
    }

    // 4. Ordenar numeros pares em ordem decrescente
    for (i = 0; i < qtdPares - 1; i++) {
        for (j = i + 1; j < qtdPares; j++) {

            if (pares[i] < pares[j]) {
                int temp = pares[i];
                pares[i] = pares[j];
                pares[j] = temp;
            }
        }
    }

    // 5. Cadastrar produtos para ocorrencias impares
    for (i = 0; i < qtdDistintos; i++) {

        if (ocorrencias[i] % 2 != 0) {

            printf("\nNumero %d aparece %d vezes.\n",
                   distintos[i], ocorrencias[i]);

            for (j = 0; j < ocorrencias[i]; j++) {

                printf("\nCadastro do produto %d:\n", j + 1);

                printf("Nome: ");
                scanf(" %99[^\n]", produtos[qtdProdutos].nome);

                printf("Preco unitario: R$ ");
                scanf("%f", &produtos[qtdProdutos].preco);

                qtdProdutos++;
            }
        }
    }

    // 6. Ordenar produtos em ordem alfabetica
    for (i = 0; i < qtdProdutos - 1; i++) {
        for (j = i + 1; j < qtdProdutos; j++) {

            if (strcmp(produtos[i].nome,
                       produtos[j].nome) > 0) {

                Produto temp = produtos[i];
                produtos[i] = produtos[j];
                produtos[j] = temp;
            }
        }
    }

    // 7. Apresentar os 12 numeros informados
    printf("\n===== NUMEROS INFORMADOS =====\n");

    for (i = 0; i < TAM; i++) {
        printf("%d ", vetor[i]);
    }

    // 8. Apresentar ocorrencias
    printf("\n\n===== OCORRENCIAS =====\n");

    for (i = 0; i < qtdDistintos; i++) {
        printf("Numero %d: %d ocorrencia(s)\n",
               distintos[i], ocorrencias[i]);
    }

    // 9. Apresentar produtos em ordem alfabetica
    printf("\n===== PRODUTOS CADASTRADOS =====\n");

    if (qtdProdutos == 0) {
        printf("Nenhum produto cadastrado.\n");
    }

    for (i = 0; i < qtdProdutos; i++) {
        printf("Nome: %s | Preco: R$ %.2f\n",
               produtos[i].nome,
               produtos[i].preco);
    }

    // 10. Apresentar numeros com ocorrencias pares
    printf("\n===== NUMEROS COM OCORRENCIAS PARES =====\n");

    if (qtdPares == 0) {
        printf("Nenhum numero com ocorrencia par.\n");
    }

    for (i = 0; i < qtdPares; i++) {
        printf("%d ", pares[i]);
    }

    printf("\n");

    return 0;
}
