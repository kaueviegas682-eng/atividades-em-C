
#include <stdio.h>
#include <string.h>
#include <math.h>

#define PARTICIPANTES 4
#define MAX 100

typedef struct {
    char nome[100];
    int idade;
    unsigned long long id;
    int quantidade;
    float valores[MAX];
    double media;
} Participante;

// Funcao para calcular fatorial
unsigned long long fatorial(int n) {

    unsigned long long resultado = 1;
    int i;

    for (i = 1; i <= n; i++) {

        if (resultado > 1000000000000000000ULL / i) {
            return 1000000000000000000ULL;
        }

        resultado *= i;
    }

    return resultado;
}

// Funcao para calcular potencia
unsigned long long potencia(unsigned long long base, int expoente) {

    unsigned long long resultado = 1;
    int i;

    for (i = 0; i < expoente; i++) {

        if (base != 0 &&
            resultado > 1000000000000000000ULL / base) {
            return 1000000000000000000ULL;
        }

        resultado *= base;
    }

    return resultado;
}

// Funcao para verificar se o ID ja existe
int idExiste(Participante p[], int limite,
             unsigned long long id) {

    int i;

    for (i = 0; i < limite; i++) {
        if (p[i].id == id) {
            return 1;
        }
    }

    return 0;
}

// Funcao para calcular media ponderada
double mediaPonderada(float valores[], int quantidade) {

    double soma = 0;
    int somaPesos = 0;
    int i;

    for (i = 0; i < quantidade; i++) {

        soma += valores[i] * (i + 1);
        somaPesos += i + 1;
    }

    if (somaPesos == 0) {
        return 0;
    }

    return soma / somaPesos;
}

int main() {

    Participante p[PARTICIPANTES];
    Participante temp;

    float diagonalValores[2];
    int qtdDiagonal = 0;

    double diagonal = 0;

    int i, j;
    int encontrouDiagonal = 0;

    // 1. Cadastro dos participantes
    for (i = 0; i < PARTICIPANTES; i++) {

        printf("\n===== PARTICIPANTE %d =====\n", i + 1);

        printf("Nome: ");
        scanf(" %99[^\n]", p[i].nome);

        printf("Idade: ");
        scanf("%d", &p[i].idade);

        while (p[i].idade < 0) {
            printf("Idade invalida. Digite novamente: ");
            scanf("%d", &p[i].idade);
        }

        printf("Quantidade de valores: ");
        scanf("%d", &p[i].quantidade);

        while (p[i].quantidade < 0 ||
               p[i].quantidade > MAX) {

            printf("Quantidade invalida. Digite novamente: ");
            scanf("%d", &p[i].quantidade);
        }

        // ID inicial
        p[i].id = fatorial(p[i].idade) / 2;

        // Recalculo em caso de duplicidade
        if (idExiste(p, i, p[i].id)) {

            p[i].id = potencia(
                fatorial(p[i].idade / 2),
                p[i].quantidade
            );
        }

        // Garantir IDs exclusivos
        while (idExiste(p, i, p[i].id)) {
            p[i].id++;
        }
    }

    // 2. Captura dos valores
    for (i = 0; i < PARTICIPANTES; i++) {

        printf("\nValores de %s:\n", p[i].nome);

        for (j = 0; j < p[i].quantidade; j++) {

            printf("Valor %d: ", j + 1);
            scanf("%f", &p[i].valores[j]);

            // Identificar os dois primeiros valores nao negativos
            if (p[i].valores[j] >= 0 &&
                qtdDiagonal < 2) {

                diagonalValores[qtdDiagonal] =
                    p[i].valores[j];

                qtdDiagonal++;
            }
        }

        // Calcular media ponderada
        p[i].media = mediaPonderada(
            p[i].valores,
            p[i].quantidade
        );
    }

    // 3. Calcular diagonal do retangulo
    if (qtdDiagonal == 2) {

        diagonal = sqrt(
            pow(diagonalValores[0], 2) +
            pow(diagonalValores[1], 2)
        );

        encontrouDiagonal = 1;

        printf("\nDiagonal do retangulo: %.2lf\n",
               diagonal);

    } else {

        printf("\nNao foi possivel calcular a diagonal.\n");
    }

    // 4. Ordenar participantes em ordem alfabetica
    for (i = 0; i < PARTICIPANTES - 1; i++) {

        for (j = i + 1; j < PARTICIPANTES; j++) {

            if (strcmp(p[i].nome, p[j].nome) > 0) {

                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // 5. Apresentar participantes e classificacoes
    printf("\n========== CLASSIFICACAO FINAL ==========\n");

    for (i = 0; i < PARTICIPANTES; i++) {

        printf("\nNome: %s\n", p[i].nome);

        printf("Idade: %d\n", p[i].idade);

        printf("ID: %llu\n", p[i].id);

        printf("Media ponderada: %.2lf\n", p[i].media);

        if (encontrouDiagonal) {

            if (fabs(p[i].media - diagonal) < 0.000001) {

                printf("Classificacao: SOBRE A DIAGONAL\n");

            } else if (p[i].media > diagonal) {

                printf("Classificacao: ACIMA DA DIAGONAL\n");

            } else {

                printf("Classificacao: ABAIXO DA DIAGONAL\n");
            }

        } else {

            printf("Classificacao: Diagonal nao calculada\n");
        }
    }

    printf("\n=========================================\n");

    return 0;
}
