#include "TARVBM/TARVBM.h"

// Espelha as chaves e os filhos da própria árvore
void espelha2_aux(TARVBM *a) {
    if (!a) return;

    int i, j;
    int tmp;

    // Inverte as chaves
    for (i = 0, j = a->nchaves - 1; i < j; i++, j--) {
        tmp = a->chave[i];
        a->chave[i] = a->chave[j];
        a->chave[j] = tmp;
    }

    // Inverte os filhos e espelha suas subárvores
    if (!a->folha) {
        for (i = 0, j = a->nchaves; i < j; i++, j--) {
            TARVBM *aux = a->filho[i];
            a->filho[i] = a->filho[j];
            a->filho[j] = aux;
        }

        for (i = 0; i <= a->nchaves; i++)
            espelha2_aux(a->filho[i]);
    }
}

// Reconstrói o encadeamento das folhas
void encadeia_folhas(TARVBM *a, TARVBM **anterior) {
    if (!a) return;

    if (a->folha) {
        if (*anterior)
            (*anterior)->prox = a;

        *anterior = a;
        a->prox = NULL;

        return;
    }

    for (int i = 0; i <= a->nchaves; i++)
        encadeia_folhas(a->filho[i], anterior);
}

void espelha2_bmais(TARVBM *a) {
    if (!a) return;

    espelha2_aux(a);

    TARVBM *anterior = NULL;
    encadeia_folhas(a, &anterior);
}
