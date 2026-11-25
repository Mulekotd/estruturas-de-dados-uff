#include "TARVBM/TARVBM.h"
#include <string.h>

void adiciona_chave(char** str, int chave, int separador) {
    char buffer[32];

    itoa(chave, buffer, 10);

    size_t atual = strlen(*str);
    size_t tamanho = strlen(buffer);
    size_t extra = separador ? 4 : 0; // " -> "

    char* tmp = realloc(*str, atual + tamanho + extra + 1);

    *str = tmp;

    strcat(*str, buffer);

    if (separador)
        strcat(*str, " -> ");
}

void caminho_aux(TARVBM* a, char** str, int x) {
    if (!a) return;

    if (a->folha) {
        for (int i = 0; i < a->nchaves; i++) {
            if (a->chave[i] == x) {
                adiciona_chave(str, x, 0);
                return;
            }
        }

        return;
    }

    int i = 0;

    while (i < a->nchaves && x >= a->chave[i])
        i++;

    if (a->nchaves > 0) {
        int indice = (i == a->nchaves) ? i - 1 : i;
        adiciona_chave(str, a->chave[indice], 1);
    }

    caminho_aux(a->filho[i], str, x);
}

char* caminho(TARVBM* a, int x) {
    if (!a) return NULL;

    char* str = malloc(1);

    str[0] = '\0';

    caminho_aux(a, &str, x);

    return str;
}
