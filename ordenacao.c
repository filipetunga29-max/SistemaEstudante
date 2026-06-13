/* ============================================================
   ordenacao.c - Bubble Sort, Selection Sort, Insertion Sort
   Criterios: Matricula (crescente), Nome (alfabetico), Nota (decrescente)
   ============================================================ */

#include "estudantes.h"

/* ============================================================
   Funcao auxiliar: troca dois estudantes na lista
   ============================================================ */
static void trocar(Estudante *a, Estudante *b) {
    Estudante temp = *a;
    *a = *b;
    *b = temp;
}

/* ============================================================
   BUBBLE SORT
   Percorre a lista repetidamente, trocando elementos adjacentes
   Complexidade: O(n^2) no pior caso
   ============================================================ */

/* Ordena por Numero de Matricula (crescente) */
void bubbleSortMatricula(Estudante lista[], int total) {
    int i, j;
    for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - i - 1; j++) {
            if (strcmp(lista[j].matricula, lista[j+1].matricula) > 0) {
                trocar(&lista[j], &lista[j+1]);
            }
        }
    }
    printf("\n[OK] Lista ordenada por Matricula (Bubble Sort).\n");
}

/* Ordena por Nome (ordem alfabetica crescente) */
void bubbleSortNome(Estudante lista[], int total) {
    int i, j;
    for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - i - 1; j++) {
            if (strcmp(lista[j].nome, lista[j+1].nome) > 0) {
                trocar(&lista[j], &lista[j+1]);
            }
        }
    }
    printf("\n[OK] Lista ordenada por Nome (Bubble Sort).\n");
}

/* Ordena por Nota (decrescente - maior nota primeiro) */
void bubbleSortNota(Estudante lista[], int total) {
    int i, j;
    for (i = 0; i < total - 1; i++) {
        for (j = 0; j < total - i - 1; j++) {
            if (lista[j].nota < lista[j+1].nota) {
                trocar(&lista[j], &lista[j+1]);
            }
        }
    }
    printf("\n[OK] Lista ordenada por Nota decrescente (Bubble Sort).\n");
}

/* ============================================================
   SELECTION SORT
   Encontra o menor/maior elemento e coloca na posicao correcta
   Complexidade: O(n^2) em todos os casos
   ============================================================ */

/* Ordena por Numero de Matricula (crescente) */
void selectionSortMatricula(Estudante lista[], int total) {
    int i, j, idxMin;
    for (i = 0; i < total - 1; i++) {
        idxMin = i;
        for (j = i + 1; j < total; j++) {
            if (strcmp(lista[j].matricula, lista[idxMin].matricula) < 0) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            trocar(&lista[i], &lista[idxMin]);
        }
    }
    printf("\n[OK] Lista ordenada por Matricula (Selection Sort).\n");
}

/* Ordena por Nome (ordem alfabetica crescente) */
void selectionSortNome(Estudante lista[], int total) {
    int i, j, idxMin;
    for (i = 0; i < total - 1; i++) {
        idxMin = i;
        for (j = i + 1; j < total; j++) {
            if (strcmp(lista[j].nome, lista[idxMin].nome) < 0) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            trocar(&lista[i], &lista[idxMin]);
        }
    }
    printf("\n[OK] Lista ordenada por Nome (Selection Sort).\n");
}

/* Ordena por Nota (decrescente) */
void selectionSortNota(Estudante lista[], int total) {
    int i, j, idxMax;
    for (i = 0; i < total - 1; i++) {
        idxMax = i;
        for (j = i + 1; j < total; j++) {
            if (lista[j].nota > lista[idxMax].nota) {
                idxMax = j;
            }
        }
        if (idxMax != i) {
            trocar(&lista[i], &lista[idxMax]);
        }
    }
    printf("\n[OK] Lista ordenada por Nota decrescente (Selection Sort).\n");
}

/* ============================================================
   INSERTION SORT
   Insere cada elemento na posicao correcta da parte ja ordenada
   Complexidade: O(n^2) pior caso, O(n) melhor caso (ja ordenado)
   ============================================================ */

/* Ordena por Numero de Matricula (crescente) */
void insertionSortMatricula(Estudante lista[], int total) {
    int i, j;
    Estudante chave;
    for (i = 1; i < total; i++) {
        chave = lista[i];
        j = i - 1;
        while (j >= 0 && strcmp(lista[j].matricula, chave.matricula) > 0) {
            lista[j+1] = lista[j];
            j--;
        }
        lista[j+1] = chave;
    }
    printf("\n[OK] Lista ordenada por Matricula (Insertion Sort).\n");
}

/* Ordena por Nome (ordem alfabetica crescente) */
void insertionSortNome(Estudante lista[], int total) {
    int i, j;
    Estudante chave;
    for (i = 1; i < total; i++) {
        chave = lista[i];
        j = i - 1;
        while (j >= 0 && strcmp(lista[j].nome, chave.nome) > 0) {
            lista[j+1] = lista[j];
            j--;
        }
        lista[j+1] = chave;
    }
    printf("\n[OK] Lista ordenada por Nome (Insertion Sort).\n");
}

/* Ordena por Nota (decrescente) */
void insertionSortNota(Estudante lista[], int total) {
    int i, j;
    Estudante chave;
    for (i = 1; i < total; i++) {
        chave = lista[i];
        j = i - 1;
        while (j >= 0 && lista[j].nota < chave.nota) {
            lista[j+1] = lista[j];
            j--;
        }
        lista[j+1] = chave;
    }
    printf("\n[OK] Lista ordenada por Nota decrescente (Insertion Sort).\n");
}
