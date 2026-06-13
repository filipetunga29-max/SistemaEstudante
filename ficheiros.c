/* ============================================================
   ficheiros.c - Leitura e escrita de dados de estudantes
   ============================================================ */

#include "estudantes.h"

/* ------------------------------------------------------------
   Le estudantes de um ficheiro de texto (estudantes.txt)
   Formato de cada linha: MATRICULA;NOME;NOTA
   Retorna 1 em sucesso, 0 em falha
   ------------------------------------------------------------ */
int lerFicheiroTexto(Estudante lista[], int *total) {
    FILE *fp = fopen(FICHEIRO_TXT, "r");
    if (fp == NULL) {
        printf("\n[ERRO] Nao foi possivel abrir o ficheiro '%s'.\n", FICHEIRO_TXT);
        printf("       Verifique se o ficheiro existe na mesma pasta do programa.\n");
        return 0;
    }

    *total = 0;
    while (*total < MAX_ESTUDANTES) {
        Estudante e;
        /* Le cada campo separado por ponto e virgula */
        if (fscanf(fp, " %14[^;];%49[^;];%f",
                   e.matricula, e.nome, &e.nota) != 3) {
            break; /* fim do ficheiro ou linha invalida */
        }
        lista[(*total)++] = e;
    }

    fclose(fp);

    if (*total == 0) {
        printf("\n[AVISO] O ficheiro esta vazio ou com formato invalido.\n");
        return 0;
    }

    printf("\n[OK] %d estudante(s) carregado(s) com sucesso!\n", *total);
    return 1;
}

/* ------------------------------------------------------------
   Grava estudantes num ficheiro de texto
   Retorna 1 em sucesso, 0 em falha
   ------------------------------------------------------------ */
int gravarFicheiroTexto(Estudante lista[], int total, const char *nomeFicheiro) {
    FILE *fp = fopen(nomeFicheiro, "w");
    if (fp == NULL) {
        printf("\n[ERRO] Nao foi possivel criar/abrir '%s' para escrita.\n", nomeFicheiro);
        return 0;
    }

    int i;
    for (i = 0; i < total; i++) {
        fprintf(fp, "%s;%s;%.2f\n",
                lista[i].matricula,
                lista[i].nome,
                lista[i].nota);
    }

    fclose(fp);
    printf("\n[OK] %d estudante(s) gravado(s) em '%s'.\n", total, nomeFicheiro);
    return 1;
}

/* ------------------------------------------------------------
   Grava estudantes num ficheiro binario
   Retorna 1 em sucesso, 0 em falha
   ------------------------------------------------------------ */
int gravarFicheiroBinario(Estudante lista[], int total, const char *nomeFicheiro) {
    FILE *fp = fopen(nomeFicheiro, "wb");
    if (fp == NULL) {
        printf("\n[ERRO] Nao foi possivel criar '%s' para escrita binaria.\n", nomeFicheiro);
        return 0;
    }

    /* Grava o numero total de estudantes primeiro */
    fwrite(&total, sizeof(int), 1, fp);
    /* Grava todos os registos de uma vez */
    fwrite(lista, sizeof(Estudante), total, fp);

    fclose(fp);
    printf("\n[OK] %d estudante(s) gravado(s) em formato binario em '%s'.\n", total, nomeFicheiro);
    return 1;
}

/* ------------------------------------------------------------
   Le estudantes de um ficheiro binario
   Retorna 1 em sucesso, 0 em falha
   ------------------------------------------------------------ */
int lerFicheiroBinario(Estudante lista[], int *total, const char *nomeFicheiro) {
    FILE *fp = fopen(nomeFicheiro, "rb");
    if (fp == NULL) {
        printf("\n[ERRO] Nao foi possivel abrir '%s' para leitura binaria.\n", nomeFicheiro);
        return 0;
    }

    fread(total, sizeof(int), 1, fp);

    if (*total <= 0 || *total > MAX_ESTUDANTES) {
        printf("\n[ERRO] Ficheiro binario corrompido ou invalido.\n");
        fclose(fp);
        return 0;
    }

    fread(lista, sizeof(Estudante), *total, fp);
    fclose(fp);

    printf("\n[OK] %d estudante(s) carregado(s) do ficheiro binario!\n", *total);
    return 1;
}
