
#include <stdio.h>
#include <string.h>

#define TAM 5

typedef struct {
    char nome[100];
    int numero;
    long long resultado;
    int premiado;
} Apostador;

// Funcao para calcular a soma de Fibonacci
long long fibonacci(int n) {

    long long a = 0, b = 1, soma = 0, temp;
    int i;

    for (i = 0; i < n; i++) {
        soma += a;

        temp = a + b;
        a = b;
        b = temp;
    }

    return soma;
}

// Funcao para verificar se um numero e primo
int primo(long long n) {

    long long i;

    if (n < 2) {
        return 0;
    }

    for (i = 2; i <= n / i; i++) {
        if (n % i == 0) {
            return 0;
        }
    }

    return 1;
}

int main() {

    Apostador apostadores[TAM];

    long long soma = 0;
    double media;

    int i;
    int primeiro = -1;
    int segundo = -1;
    int terceiro = -1;

    // Cadastro dos apostadores
    for (i = 0; i < TAM; i++) {

        printf("\nNome do apostador: ");
        scanf(" %99[^\n]", apostadores[i].nome);

        do {
            printf("Digite um numero inteiro positivo: ");
            scanf("%d", &apostadores[i].numero);
        } while (apostadores[i].numero <= 0);

        apostadores[i].resultado =
            fibonacci(apostadores[i].numero);

        apostadores[i].premiado = 0;

        soma += apostadores[i].resultado;
    }

    // Calcular media
    media = (double)soma / TAM;

    // 1 Lugar: maior resultado primo
    for (i = 0; i < TAM; i++) {

        if (primo(apostadores[i].resultado)) {

            if (primeiro == -1 ||
                apostadores[i].resultado >
                apostadores[primeiro].resultado) {

                primeiro = i;
            }
        }
    }

    if (primeiro != -1) {
        apostadores[primeiro].premiado = 1;
    }

    // 2 Lugar: maior resultado par
    for (i = 0; i < TAM; i++) {

        if (!apostadores[i].premiado &&
            apostadores[i].resultado % 2 == 0) {

            if (segundo == -1 ||
                apostadores[i].resultado >
                apostadores[segundo].resultado) {

                segundo = i;
            }
        }
    }

    if (segundo != -1) {
        apostadores[segundo].premiado = 1;
    }

    // 3 Lugar: maior resultado acima da media
    for (i = 0; i < TAM; i++) {

        if (!apostadores[i].premiado &&
            apostadores[i].resultado > media) {

            if (terceiro == -1 ||
                apostadores[i].resultado >
                apostadores[terceiro].resultado) {

                terceiro = i;
            }
        }
    }

    // Apresentar vencedores
    printf("\n===== RESULTADO DA COMPETICAO =====\n");

    if (primeiro != -1) {
        printf("1 Lugar: %s\n",
               apostadores[primeiro].nome);
    } else {
        printf("1 Lugar: Sem vencedor\n");
    }

    if (segundo != -1) {
        printf("2 Lugar: %s\n",
               apostadores[segundo].nome);
    } else {
        printf("2 Lugar: Sem vencedor\n");
    }

    if (terceiro != -1) {
        printf("3 Lugar: %s\n",
               apostadores[terceiro].nome);
    } else {
        printf("3 Lugar: Sem vencedor\n");
    }

    return 0;
}
