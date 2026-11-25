#include "TARVBM/TARVBM.h"
#include "TLSE/TLSE.h"

void find_index_aux(TARVBM *a, int index, int *tam_vet, TLSE **lista) {
    if (!a) return;

    int i = 0;

    while (!a->folha) a = a->filho[i]; // Caminha até a folha

    // Verifica se o índice existe no nó
    while (a) {
        if (index >= 0 && index < a->nchaves) {
            (*tam_vet)++;
            *lista = TLSE_insere(*lista, a->chave[index]);
        }

        a = a->prox;
    }
}

int* todos_ind(TARVBM *a, int ind, int *tam_vet) {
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
