#include "TARVB/TARVB.h"

// Conta quantos nós possuem uma chave no índice solicitado
void conta_ind_B(TARVB *a, int ind, int *total) {
    if (!a) return;

    if (ind >= 0 && ind < a->nchaves)
        (*total)++;

    if (!a->folha) {
        for (int i = 0; i <= a->nchaves; i++)
            conta_ind_B(a->filho[i], ind, total);
    }
}

// Preenche o vetor em ordem crescente
void preenche_ind_B(TARVB *a, int ind, int *vet, int *pos) {
    if (!a) return;

    if (a->folha) {
        if (ind >= 0 && ind < a->nchaves)
            vet[(*pos)++] = a->chave[ind];

        return;
    }

    for (int i = 0; i <= a->nchaves; i++) {
        preenche_ind_B(a->filho[i], ind, vet, pos);

        if (i == ind)
            vet[(*pos)++] = a->chave[i];
    }
}

int* todos_ind2(TARVB *a, int ind, int *tam_vet) {
    *tam_vet = 0;

    conta_ind_B(a, ind, tam_vet);

    int *v = malloc(sizeof(int) * (*tam_vet));
    int pos = 0;

    preenche_ind_B(a, ind, v, &pos);

    return v;
}
