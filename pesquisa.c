/* ============================================================
   pesquisa.c - Pesquisa Linear e Pesquisa Binaria
   ============================================================ */

#include "estudantes.h"

/* ============================================================
   PESQUISA LINEAR POR MATRICULA
   Percorre toda a lista elemento a elemento
   Complexidade: O(n) - nao exige lista ordenada
   Retorna o indice do estudante ou -1 se nao encontrado
   ============================================================ */
int pesquisaLinearMatricula(Estudante lista[], int total, const char *matricula) {
    int i;
    for (i = 0; i < total; i++) {
        if (strcmp(lista[i].matricula, matricula) == 0) {
            return i; /* encontrado */
        }
    }
    return -1; /* nao encontrado */
}

/* ============================================================
   PESQUISA LINEAR POR NOME
   Percorre toda a lista elemento a elemento
   Complexidade: O(n) - nao exige lista ordenada
   Retorna o indice do estudante ou -1 se nao encontrado
   ============================================================ */
int pesquisaLinearNome(Estudante lista[], int total, const char *nome) {
    int i;
    for (i = 0; i < total; i++) {
        if (strcmp(lista[i].nome, nome) == 0) {
            return i; /* encontrado */
        }
    }
    return -1; /* nao encontrado */
}

/* ============================================================
   PESQUISA BINARIA POR MATRICULA
   ATENCAO: a lista DEVE estar ordenada por matricula antes
   Divide o espaco de busca ao meio em cada iteracao
   Complexidade: O(log n) - muito mais eficiente para listas grandes
   Retorna o indice do estudante ou -1 se nao encontrado
   ============================================================ */
int pesquisaBinariaMatricula(Estudante lista[], int total, const char *matricula) {
    int inicio = 0;
    int fim    = total - 1;
    int meio;
    int cmp;

    while (inicio <= fim) {
        meio = (inicio + fim) / 2;
        cmp  = strcmp(lista[meio].matricula, matricula);

        if (cmp == 0) {
            return meio; /* encontrado exactamente no meio */
        } else if (cmp < 0) {
            inicio = meio + 1; /* procura na metade direita */
        } else {
            fim = meio - 1;    /* procura na metade esquerda */
        }
    }

    return -1; /* nao encontrado */
}
