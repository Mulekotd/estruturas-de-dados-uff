#include "TARVBM/TARVBM.h"
#include "TLSE/TLSE.h"

// Inverter Árvore B+

TARVBM* TARVBM_espelha_aux(TARVBM *a, int t) {
    if (!a) return NULL;

    TARVBM *aux = TARVBM_Cria(t);
    aux->nchaves = a->nchaves;
    aux->folha = a->folha;
    aux->prox = NULL;

    // Inverte as chaves dentro do nó
    for (int i = 0; i < a->nchaves; i++)
        aux->chave[i] = a->chave[a->nchaves - 1 - i];

    // Inverte recursivamente a ordem dos filhos
    if (!a->folha) {
        for (int i = 0; i <= a->nchaves; i++)
            aux->filho[i] = TARVBM_espelha_aux(a->filho[a->nchaves - i], t);
    }

    return aux;
}

// Reconstrói o encadeamento das folhas
void TARVBM_encadeia_folhas(TARVBM *a, TARVBM **anterior) {
    if (!a) return;

    if (a->folha) {
        if (*anterior)
            (*anterior)->prox = a;

        *anterior = a;
        a->prox = NULL;

        return;
    }

    // Percorre as folhas da esquerda para a direita
    for (int i = 0; i <= a->nchaves; i++)
        TARVBM_encadeia_folhas(a->filho[i], anterior);
}

// Função principal.
TARVBM* TARVBM_espelha(TARVBM *a, int t) {
    if (!a) return NULL;

    TARVBM *espelhada = TARVBM_espelha_aux(a, t);

    if (!espelhada) return NULL;

    TARVBM *anterior = NULL;

    TARVBM_encadeia_folhas(espelhada, &anterior);

    return espelhada;
}

// Árvore B+ para Lista Encadeada (DECRESCENTE)
void atol(TARVBM *a, TLSE **lista) {
    if (!a) return;

    int i = 0, j = 0;

    while (!a->folha) a = a->filho[i]; // Percorre os filhos até chegar à folha

    while (j < a->nchaves) {
        TLSE_insere_inicio(lista, a->chave[j]); // Insere a chave[i] no ínicio da
        
        // Se cheguei no final de uma folha mas ainda há um nó próximo
        if ((j == a->nchaves - 1) && a->prox) {
            a = a->prox; // Move a para o próximo nó
            j = 0; // Reinicia o loop
        } else {
            j++;
        }
    }
}

TLSE* TARVBM_arvore_pra_lista(TARVBM *a) {
    if (!a) return NULL;

    TLSE *lista = TLSE_inicializa();
    TARVBM *aux = a;

    atol(aux, &lista);

    return lista;
}
