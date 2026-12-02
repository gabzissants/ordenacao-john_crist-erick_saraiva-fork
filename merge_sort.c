#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    unsigned long long comparacoes;
    unsigned long long movimentacoes;
    double tempo_ms;
} Metricas;

static void intercalar(int *v, int *aux, size_t esq, size_t meio, size_t dir, Metricas *m) {
    for (size_t k = esq; k <= dir; k++) {
        aux[k] = v[k];
        if (m) m->movimentacoes++;
    }

    size_t i = esq;
    size_t j = meio + 1;

    for (size_t k = esq; k <= dir; k++) {
        if (i > meio) {
            v[k] = aux[j++];
            if (m) m->movimentacoes++;
        } else if (j > dir) {
            v[k] = aux[i++];
            if (m) m->movimentacoes++;
        } else {
            if (m) m->comparacoes++;
            if (aux[i] <= aux[j]) {
                v[k] = aux[i++];
            } else {
                v[k] = aux[j++];
            }
            if (m) m->movimentacoes++;
        }
    }
}

static void merge_sort_rec(int *v, int *aux, size_t esq, size_t dir, Metricas *m) {
    if (esq >= dir) return;

    size_t meio = esq + (dir - esq) / 2;

    merge_sort_rec(v, aux, esq, meio, m);
    merge_sort_rec(v, aux, meio + 1, dir, m);

    /* Atalho de pré-ordenação */
    if (m) m->comparacoes++;
    if (v[meio] <= v[meio + 1]) {
        return;
    }

    intercalar(v, aux, esq, meio, dir, m);
}

void merge_sort(int *vetor, size_t n, Metricas *m) {
    if (!vetor || n < 2) return;

    int *aux = malloc(n * sizeof(int));
    if (!aux) return;

    merge_sort_rec(vetor, aux, 0, n - 1, m);

    free(aux);
}

int main(void) {
    int vetor[] = {42, 17, 8, 99, 23, 4, 16, 15, 1, 73};
    size_t n = sizeof(vetor) / sizeof(vetor[0]);
    Metricas m = {0, 0, 0.0};

    printf("Vetor original: ");
    for (size_t i = 0; i < n; i++) printf("%d ", vetor[i]);
    printf("\n");

    clock_t inicio = clock();
    merge_sort(vetor, n, &m);
    clock_t fim = clock();
    m.tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;

    printf("Vetor ordenado: ");
    for (size_t i = 0; i < n; i++) printf("%d ", vetor[i]);
    printf("\n\n--- Metricas (Merge Sort) ---\n");
    printf("Comparacoes:   %llu\n", m.comparacoes);
    printf("Movimentacoes: %llu\n", m.movimentacoes);
    printf("Tempo (ms):    %.4f\n", m.tempo_ms);

    return 0;
}