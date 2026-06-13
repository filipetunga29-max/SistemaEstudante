#ifndef ESTUDANTES_H
#define ESTUDANTES_H

/* ============================================================
   Trabalho Pratico - Sistema de Gestao de Dados de Estudantes
   Disciplina: Logica de Programacao II
   Universidade Kimpa Vita
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- Constantes ---------- */
#define MAX_ESTUDANTES 100
#define TAM_NOME       50
#define TAM_MATRICULA  15
#define FICHEIRO_TXT   "estudantes.txt"
#define FICHEIRO_BIN   "estudantes.bin"

/* ---------- Estrutura principal ---------- */
typedef struct {
    char matricula[TAM_MATRICULA];
    char nome[TAM_NOME];
    float nota;
} Estudante;

/* ---------- Prototipos: ficheiros.c ---------- */
int lerFicheiroTexto(Estudante lista[], int *total);
int gravarFicheiroTexto(Estudante lista[], int total, const char *nomeFicheiro);
int gravarFicheiroBinario(Estudante lista[], int total, const char *nomeFicheiro);
int lerFicheiroBinario(Estudante lista[], int *total, const char *nomeFicheiro);

/* ---------- Prototipos: ordenacao.c ---------- */
void bubbleSortMatricula(Estudante lista[], int total);
void bubbleSortNome(Estudante lista[], int total);
void bubbleSortNota(Estudante lista[], int total);

void selectionSortMatricula(Estudante lista[], int total);
void selectionSortNome(Estudante lista[], int total);
void selectionSortNota(Estudante lista[], int total);

void insertionSortMatricula(Estudante lista[], int total);
void insertionSortNome(Estudante lista[], int total);
void insertionSortNota(Estudante lista[], int total);

/* ---------- Prototipos: pesquisa.c ---------- */
int pesquisaLinearMatricula(Estudante lista[], int total, const char *matricula);
int pesquisaLinearNome(Estudante lista[], int total, const char *nome);
int pesquisaBinariaMatricula(Estudante lista[], int total, const char *matricula);

/* ---------- Prototipos: main.c (utilitarios) ---------- */
void exibirEstudante(const Estudante *e);
void exibirLista(Estudante lista[], int total);
void limparBuffer(void);

#endif /* ESTUDANTES_H */
