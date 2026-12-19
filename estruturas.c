#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Absolute zero: no temperature can be lower than this. */
#define ZERO_ABSOLUTO_CELSIUS (-273.15)

/* Reads one whole line, discarding the rest if it does not fit.
   Returns 0 on end of input (EOF) before any character was read. */
static int ler_linha(char *buffer, size_t tamanho) {
    if (fgets(buffer, (int)tamanho, stdin) == NULL) {
        return 0;
    }
    if (strchr(buffer, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* discard the remainder of an overlong line */
        }
    }
    return 1;
}

/* Asks until a valid temperature is typed. Returns 0 on EOF. */
static int ler_temperatura(double *celsius) {
    char linha[128];

    for (;;) {
        char *fim;
        double valor;

        printf("Digite a temperatura em Celsius: ");
        fflush(stdout);
        if (!ler_linha(linha, sizeof linha)) {
            printf("\n");
            return 0;
        }

        valor = strtod(linha, &fim);
        while (isspace((unsigned char)*fim)) {
            fim++;
        }
        if (fim == linha || *fim != '\0') {
            printf("Entrada invalida: digite apenas um numero.\n");
            continue;
        }
        if (!isfinite(valor)) {
            printf("Entrada invalida: a temperatura deve ser um numero finito.\n");
            continue;
        }
        if (valor < ZERO_ABSOLUTO_CELSIUS) {
            printf("Entrada invalida: nao existe temperatura abaixo de %.2f C (zero absoluto).\n",
                   ZERO_ABSOLUTO_CELSIUS);
            continue;
        }

        *celsius = valor;
        return 1;
    }
}

/* Returns 1 to repeat, 0 to stop (including EOF). */
static int deseja_repetir(void) {
    char linha[128];

    for (;;) {
        char *p = linha;

        printf("Deseja repetir (s/n)? ");
        fflush(stdout);
        if (!ler_linha(linha, sizeof linha)) {
            printf("\n");
            return 0;
        }

        while (isspace((unsigned char)*p)) {
            p++;
        }
        if ((p[0] == 's' || p[0] == 'S') &&
            (p[1] == '\0' || isspace((unsigned char)p[1]))) {
            return 1;
        }
        if ((p[0] == 'n' || p[0] == 'N') &&
            (p[1] == '\0' || isspace((unsigned char)p[1]))) {
            return 0;
        }
        printf("Responda apenas s ou n.\n");
    }
}

int main(void) {
    double celsius;

    while (ler_temperatura(&celsius)) {
        double fahrenheit = 9.0 * celsius / 5.0 + 32.0;
        printf("Equivalente em Fahrenheit: %.1f\n", fahrenheit);

        if (!deseja_repetir()) {
            break;
        }
    }

    return 0;
}
