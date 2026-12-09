
#include <stdio.h>

int main() {

    int numeros[10];
    int positivosPares[10];
    int negativosImpares[10];

    int qtdPares = 0;
    int qtdImpares = 0;

    int i, j, temp;

    // Leitura dos 10 valores
    for (i = 0; i < 10; i++) {
        printf("Digite o valor %d: ", i + 1);
        scanf("%d", &numeros[i]);

        // Separacao dos valores
        if (numeros[i] > 0 && numeros[i] % 2 == 0) {
            positivosPares[qtdPares] = numeros[i];
            qtdPares++;
        }

        if (numeros[i] < 0 && numeros[i] % 2 != 0) {
            negativosImpares[qtdImpares] = numeros[i];
            qtdImpares++;
        }
    }

    // Ordenar positivos pares em ordem crescente
    for (i = 0; i < qtdPares - 1; i++) {
        for (j = i + 1; j < qtdPares; j++) {

            if (positivosPares[i] > positivosPares[j]) {
                temp = positivosPares[i];
                positivosPares[i] = positivosPares[j];
                positivosPares[j] = temp;
            }
        }
    }

    // Ordenar negativos impares em ordem crescente
    for (i = 0; i < qtdImpares - 1; i++) {
        for (j = i + 1; j < qtdImpares; j++) {

            if (negativosImpares[i] > negativosImpares[j]) {
                temp = negativosImpares[i];
                negativosImpares[i] = negativosImpares[j];
                negativosImpares[j] = temp;
            }
        }
    }

    // Apresentar positivos e pares
    printf("\n===== POSITIVOS E PARES =====\n");

    if (qtdPares == 0) {
        printf("Nenhum valor encontrado.\n");
    }

    for (i = 0; i < qtdPares; i++) {
        printf("%d ", positivosPares[i]);
    }

    // Apresentar negativos e impares
    printf("\n\n===== NEGATIVOS E IMPARES =====\n");

    if (qtdImpares == 0) {
        printf("Nenhum valor encontrado.\n");
    }

    for (i = 0; i < qtdImpares; i++) {
        printf("%d ", negativosImpares[i]);
    }

    printf("\n");

    return 0;
}
