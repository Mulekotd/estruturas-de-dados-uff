#include "TARVB/TARVB.h"

void espelha2(TARVB *a) {
    if (!a) return;

    int i, j;
    int tmp;

    // Inverte as chaves do próprio nó
    for (i = 0, j = a->nchaves - 1; i < j; i++, j--) {
        tmp = a->chave[i];
        a->chave[i] = a->chave[j];
        a->chave[j] = tmp;
    }

    // Inverte os filhos e espelha suas subárvores
    if (!a->folha) {
        for (i = 0, j = a->nchaves; i < j; i++, j--) {
            TARVB *aux = a->filho[i];
            a->filho[i] = a->filho[j];
            a->filho[j] = aux;
        }

        for (i = 0; i <= a->nchaves; i++)
            espelha2(a->filho[i]);
    }
}
