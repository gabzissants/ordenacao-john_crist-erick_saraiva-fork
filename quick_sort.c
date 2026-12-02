#include <stddef.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    unsigned long long comparacoes;
    unsigned long long movimentacoes;
    double tempo_ms;
} Metricas;

static inline void trocar(int *a, int *b, Metricas *m) {
    int temp = *a;
    *a = *b;
    *b = temp;
    if (m) m->movimentacoes += 3;
}

static void quick_sort_rec(int *v, size_t esq, size_t dir, Metricas *m) {
    while (esq < dir) {
        size_t meio = esq + (dir - esq) / 2;

        /* Ordenação dos três elementos (mediana de três) */
        if (m) m->comparacoes++;
        if (v[meio] < v[esq]) trocar(&v[esq], &v[meio], m);

        if (m) m->comparacoes++;
        if (v[dir] < v[esq]) trocar(&v[esq], &v[dir], m);

        if (m) m->comparacoes++;
        if (v[dir] < v[meio]) trocar(&v[meio], &v[dir], m);

        int pivo = v[meio];

        /* Particionamento de Hoare com índices seguros */
        size_t i = esq;
        size_t j = dir;

        while (1) {
            while (1) {
                if (m) m->comparacoes++;
                if (v[i] < pivo) {
                    i++;
                } else {
                    break;
                }
            }

            while (1) {
                if (m) m->comparacoes++;
                if (v[j] > pivo) {
                    j--;
                } else {
                    break;
                }
            }

            if (i >= j) break;

            trocar(&v[i], &v[j], m);
            i++;
            j--;
        }

        size_t p = j;

        /* Eliminação de recursão de cauda: recursão sempre na menor metade */
        if (p - esq < dir - (p + 1)) {
            if (esq < p) quick_sort_rec(v, esq, p, m);
            esq = p + 1;
        } else {
            if (p + 1 < dir) quick_sort_rec(v, p + 1, dir, m);
            dir = p;
        }
    }
}

void quick_sort(int *vetor, size_t n, Metricas *m) {
    if (!vetor || n < 2) return;
    quick_sort_rec(vetor, 0, n - 1, m);
}

int main(void) {
    int vetor[] = {42, 17, 8, 99, 23, 4, 16, 15, 1, 73};
    size_t n = sizeof(vetor) / sizeof(vetor[0]);
    Metricas m = {0, 0, 0.0};

    printf("Vetor original: ");
    for (size_t i = 0; i < n; i++) printf("%d ", vetor[i]);
    printf("\n");

    clock_t inicio = clock();
    quick_sort(vetor, n, &m);
    clock_t fim = clock();
    m.tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;

    printf("Vetor ordenado: ");
    for (size_t i = 0; i < n; i++) printf("%d ", vetor[i]);
    printf("\n\n--- Metricas (Quick Sort) ---\n");
    printf("Comparacoes:   %llu\n", m.comparacoes);
    printf("Movimentacoes: %llu\n", m.movimentacoes);
    printf("Tempo (ms):    %.4f\n", m.tempo_ms);

    return 0;
}