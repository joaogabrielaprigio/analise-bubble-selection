#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void preencherDecrescente(int vetor[], int tamanho) {
    int i;
    for (i = 0; i < tamanho; i++) {
        vetor[i] = tamanho - i;
    }
}

void bubbleSort(int vetor[], int tamanho, long long *comparacoes, long long *movimentacoes) {
    int i, j;
    for (i = 0; i < tamanho - 1; i++) {
        for (j = 0; j < tamanho - 1 - i; j++) {
            (*comparacoes)++;
            if (vetor[j] > vetor[j + 1]) {
                int temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
                (*movimentacoes)++;
            }
        }
    }
}

void selectionSort(int vetor[], int tamanho, long long *comparacoes, long long *movimentacoes) {
    int i, j, min;
    for (i = 0; i < tamanho - 1; i++) {
        min = i;
        for (j = i + 1; j < tamanho; j++) {
            (*comparacoes)++;
            if (vetor[j] < vetor[min]) {
                min = j;
            }
        }
        if (min != i) {
            int temp = vetor[i];
            vetor[i] = vetor[min];
            vetor[min] = temp;
            (*movimentacoes)++;
        }
    }
}

void testarAlgoritmo(void (*algoritmo)(int[], int, long long*, long long*), 
                     char nome[], int tamanho) {

    int *vetor = (int*) malloc(tamanho * sizeof(int));
    long long comparacoes = 0;
    long long movimentacoes = 0;
    clock_t inicio, fim;
    double tempo_ms;

    preencherDecrescente(vetor, tamanho);

    inicio = clock();
    algoritmo(vetor, tamanho, &comparacoes, &movimentacoes);
    fim = clock();

    tempo_ms = (double)(fim - inicio) * 1000 / CLOCKS_PER_SEC;

    printf("%-15s %8d %12.2f %15lld %15lld\n",
           nome, tamanho, tempo_ms, comparacoes, movimentacoes);

    free(vetor);
}

int main() {

    int tamanhos[3] = {100, 1000, 10000};
    int i;

    printf("Algoritmo        Tamanho     Tempo(ms)    Comparacoes    Movimentacoes\n");
    printf("-----------------------------------------------------------------------\n");

    for (i = 0; i < 3; i++) {
        testarAlgoritmo(bubbleSort, "Bubble Sort", tamanhos[i]);
    }

    for (i = 0; i < 3; i++) {
        testarAlgoritmo(selectionSort, "Selection Sort", tamanhos[i]);
    }

    return 0;
}

