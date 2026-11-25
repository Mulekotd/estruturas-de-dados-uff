#include "TARVBM/TARVBM.h"

int* todos_ind2(TARVBM *a, int ind, int *tam_vet) {
    *tam_vet = 0;

    // Encontra a primeira folha
    while (!a->folha) a = a->filho[0];

    TARVBM *primeira = a;

    // Conta quantas folhas possuem o índice solicitado
    while (a) {
        if (ind < a->nchaves)
            (*tam_vet)++;

        a = a->prox;
    }

    int *v = malloc(sizeof(int) * (*tam_vet));

    // Preenche o vetor percorrendo as folhas em ordem crescente
    a = primeira;

    int i = 0;

    while (a) {
        if (ind < a->nchaves)
            v[i++] = a->chave[ind];

        a = a->prox;
    }

    return v;
}
