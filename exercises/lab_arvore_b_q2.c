#include "TARVB/TARVB.h"
#include "TLSE/TLSE.h"

// B Tree to Linked List (DECRESCENTE)
void atol(TARVB *a, TLSE **lista) {
    if (!a) return;

    int i, j;

    // Se chegou em uma folha
    if (a->folha) {
        for (j = 0; j < a->nchaves; j++)
            TLSE_insere_inicio(lista, a->chave[j]);

        return;
    } 

    for (i = 0; i < a->nchaves; i++) {
        atol(a->filho[i], lista); // Percorre os filhos
        TLSE_insere_inicio(lista, a->chave[i]); // Adiciona a chave[i] na lista
    }

    atol(a->filho[i], lista); // Percorre o último filho isolado 
}

TLSE* TARVB_arvore_pra_lista(TARVB *a) {
    if (!a) return NULL;

    TLSE *lista = TLSE_inicializa();
    TARVB *aux = a;

    atol(aux, &lista);

    return lista;
}
