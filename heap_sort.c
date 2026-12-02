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

static void sift_down(int *v, size_t n, size_t raiz, Metricas *m) {
    int valor = v[raiz];
    if (m) m->movimentacoes++;

    while (2 * raiz + 1 < n) {
        size_t filho = 2 * raiz + 1;

        if (filho + 1 < n) {
            if (m) m->comparacoes++;
            if (v[filho + 1] > v[filho]) {
                filho++;
            }
        }

        if (m) m->comparacoes++;
        if (v[filho] <= valor) {
            break;
        }

        v[raiz] = v[filho];
        if (m) m->movimentacoes++;
        raiz = filho;
    }

    v[raiz] = valor;
    if (m) m->movimentacoes++;
}

void heap_sort(int *vetor, size_t n, Metricas *m) {
    if (!vetor || n < 2) return;

    /* Construção do Max-Heap (Bottom-Up de Floyd) */
    for (size_t i = n / 2; i > 0; i--) {
        sift_down(vetor, n, i - 1, m);
    }

    /* Extração ordenada */
    for (size_t fim = n - 1; fim > 0; fim--) {
        trocar(&vetor[0], &vetor[fim], m);
        sift_down(vetor, fim, 0, m);
    }
}

int main(void) {
    int vetor[] = {42, 17, 8, 99, 23, 4, 16, 15, 1, 73};
    size_t n = sizeof(vetor) / sizeof(vetor[0]);
    Metricas m = {0, 0, 0.0};

    printf("Vetor original: ");
    for (size_t i = 0; i < n; i++) printf("%d ", vetor[i]);
    printf("\n");

    clock_t inicio = clock();
    heap_sort(vetor, n, &m);
    clock_t fim = clock();
    m.tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;

    printf("Vetor ordenado: ");
    for (size_t i = 0; i < n; i++) printf("%d ", vetor[i]);
    printf("\n\n--- Metricas (Heap Sort) ---\n");
    printf("Comparacoes:   %llu\n", m.comparacoes);
    printf("Movimentacoes: %llu\n", m.movimentacoes);
    printf("Tempo (ms):    %.4f\n", m.tempo_ms);

    return 0;
}