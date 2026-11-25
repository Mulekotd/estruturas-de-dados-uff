#include "TARVB/TARVB.h"
#include "TLSE/TLSE.h"

void find_index_aux(TARVB *a, int index, int *tam_vet, TLSE **lista) {
    if (!a) return;

    // Verifica se o índice existe no nó
    if (index >= 0 && index < a->nchaves) {
        (*tam_vet)++;
        *lista = TLSE_insere(*lista, a->chave[index]);
    }

    // Percorre todos os filhos, caso não seja folha
    if (!a->folha) {
        for (int i = 0; i <= a->nchaves; i++)
            find_index_aux(a->filho[i], index, tam_vet, lista);
    }
}

int* todos_ind(TARVB *a, int ind, int *tam_vet) {
    *tam_vet = 0;
    
    if (!a) return NULL;

    TLSE *lista = TLSE_inicializa();
    find_index_aux(a, ind, tam_vet, &lista);

    int *v = (int*) malloc(sizeof(int) * (*tam_vet));
    TLSE *tmp = lista; // Ponteiro temporário para a lista

    for (int i = 0; tmp; i++, tmp = tmp->prox)
        v[i] = tmp->info;

    TLSE_libera(lista);

    return v;
}
