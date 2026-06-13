/* ============================================================
   main.c - Menu principal do Sistema de Gestao de Estudantes
   Disciplina: Logica de Programacao II
   Universidade Kimpa Vita
   ============================================================ */

#include "estudantes.h"

/* Flag que indica se a lista esta ordenada por matricula
   (necessaria para autorizar Pesquisa Binaria) */
static int listaOrdenadaPorMatricula = 0;

/* ============================================================
   Utilitarios gerais
   ============================================================ */

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void exibirEstudante(const Estudante *e) {
    printf("  Matricula : %s\n", e->matricula);
    printf("  Nome      : %s\n", e->nome);
    printf("  Nota      : %.2f\n", e->nota);
}


void exibirLista(Estudante lista[], int total) {
    int i;
    if (total == 0) {
        printf("\n  [AVISO] Nenhum estudante carregado em memoria.\n");
        return;
    }
    printf("\n  %-15s %-30s %-6s\n", "Matricula", "Nome", "Nota");
    printf("  %-15s %-30s %-6s\n", "---------------", "------------------------------", "------");
    for (i = 0; i < total; i++) {
        printf("  %-15s %-30s %-6.2f\n",
               lista[i].matricula,
               lista[i].nome,
               lista[i].nota);
    }
    printf("  Total: %d estudante(s)\n", total);
}

/* ============================================================
   Menus de ordenacao e pesquisa
   ============================================================ */

void menuOrdenacao(Estudante lista[], int total) {
    int criterio, algoritmo;

    if (total == 0) {
        printf("\n  [AVISO] Carregue dados antes de ordenar.\n");
        return;
    }

    printf("\n  === ORDENAR POR ===\n");
    printf("  1. Numero de Matricula (crescente)\n");
    printf("  2. Nome (alfabetico crescente)\n");
    printf("  3. Nota (decrescente)\n");
    printf("  Opcao: ");
    scanf("%d", &criterio);
    limparBuffer();

    if (criterio < 1 || criterio > 3) {
        printf("\n  [ERRO] Opcao invalida.\n");
        return;
    }

    printf("\n  === ALGORITMO ===\n");
    printf("  1. Bubble Sort\n");
    printf("  2. Selection Sort\n");
    printf("  3. Insertion Sort\n");
    printf("  Opcao: ");
    scanf("%d", &algoritmo);
    limparBuffer();

    /* Reinicia flag de ordenacao por matricula */
    listaOrdenadaPorMatricula = 0;

    switch (criterio) {
        case 1: /* Matricula */
            if      (algoritmo == 1) bubbleSortMatricula(lista, total);
            else if (algoritmo == 2) selectionSortMatricula(lista, total);
            else if (algoritmo == 3) insertionSortMatricula(lista, total);
            else { printf("\n  [ERRO] Algoritmo invalido.\n"); return; }
            listaOrdenadaPorMatricula = 1; /* permite Pesquisa Binaria */
            break;
        case 2: /* Nome */
            if      (algoritmo == 1) bubbleSortNome(lista, total);
            else if (algoritmo == 2) selectionSortNome(lista, total);
            else if (algoritmo == 3) insertionSortNome(lista, total);
            else { printf("\n  [ERRO] Algoritmo invalido.\n"); return; }
            break;
        case 3: /* Nota */
            if      (algoritmo == 1) bubbleSortNota(lista, total);
            else if (algoritmo == 2) selectionSortNota(lista, total);
            else if (algoritmo == 3) insertionSortNota(lista, total);
            else { printf("\n  [ERRO] Algoritmo invalido.\n"); return; }
            break;
    }

    exibirLista(lista, total);
}

void menuPesquisa(Estudante lista[], int total) {
    int opcao, resultado;
    char termo[TAM_NOME];

    if (total == 0) {
        printf("\n  [AVISO] Carregue dados antes de pesquisar.\n");
        return;
    }

    printf("\n  === PESQUISAR POR ===\n");
    printf("  1. Numero de Matricula - Pesquisa Linear\n");
    if (listaOrdenadaPorMatricula) {
        printf("  2. Numero de Matricula - Pesquisa Binaria [lista ordenada]\n");
    } else {
        printf("  2. Numero de Matricula - Pesquisa Binaria [indisponivel: ordene por matricula primeiro]\n");
    }
    printf("  3. Nome - Pesquisa Linear\n");
    printf("  Opcao: ");
    scanf("%d", &opcao);
    limparBuffer();

    switch (opcao) {
        case 1:
            printf("  Digite a matricula: ");
            fgets(termo, TAM_MATRICULA, stdin);
            termo[strcspn(termo, "\n")] = '\0';
            resultado = pesquisaLinearMatricula(lista, total, termo);
            break;
        case 2:
            if (!listaOrdenadaPorMatricula) {
                printf("\n  [ERRO] Ordene a lista por matricula antes de usar Pesquisa Binaria.\n");
                return;
            }
            printf("  Digite a matricula: ");
            fgets(termo, TAM_MATRICULA, stdin);
            termo[strcspn(termo, "\n")] = '\0';
            resultado = pesquisaBinariaMatricula(lista, total, termo);
            break;
        case 3:
            printf("  Digite o nome completo: ");
            fgets(termo, TAM_NOME, stdin);
            termo[strcspn(termo, "\n")] = '\0';
            resultado = pesquisaLinearNome(lista, total, termo);
            break;
        default:
            printf("\n  [ERRO] Opcao invalida.\n");
            return;
    }

    if (resultado == -1) {
        printf("\n  [RESULTADO] Estudante nao encontrado.\n");
    } else {
        printf("\n  [RESULTADO] Estudante encontrado na posicao %d:\n", resultado + 1);
        printf("  ------------------------------------------\n");
        exibirEstudante(&lista[resultado]);
        printf("  ------------------------------------------\n");
    }
}

void menuGravar(Estudante lista[], int total) {
    int opcao;
    char nomePersonalizado[50];

    if (total == 0) {
        printf("\n  [AVISO] Nao ha dados para gravar.\n");
        return;
    }

    printf("\n  === GRAVAR FICHEIRO ===\n");
    printf("  1. Gravar em ficheiro de texto  (estudantes_saida.txt)\n");
    printf("  2. Gravar em ficheiro binario   (estudantes.bin)\n");
    printf("  3. Gravar em ficheiro texto com nome personalizado\n");
    printf("  Opcao: ");
    scanf("%d", &opcao);
    limparBuffer();

    switch (opcao) {
        case 1:
            gravarFicheiroTexto(lista, total, "estudantes_saida.txt");
            break;
        case 2:
            gravarFicheiroBinario(lista, total, FICHEIRO_BIN);
            break;
        case 3:
            printf("  Nome do ficheiro (sem extensao): ");
            fgets(nomePersonalizado, 40, stdin);
            nomePersonalizado[strcspn(nomePersonalizado, "\n")] = '\0';
            strcat(nomePersonalizado, ".txt");
            gravarFicheiroTexto(lista, total, nomePersonalizado);
            break;
        default:
            printf("\n  [ERRO] Opcao invalida.\n");
    }
}

/* ============================================================
   Menu principal
   ============================================================ */
void exibirMenuPrincipal(void) {
    printf("\n");
    printf("     SISTEMA DE GESTAO DE ESTUDANTES            \n\n");
    
    printf("    1. Carregar dados (ficheiro texto)           \n");
    printf("    2. Carregar dados (ficheiro binario)         \n");
    printf("    3. Exibir lista de estudantes                \n");
    printf("    4. Ordenar estudantes                        \n");
    printf("    5. Pesquisar estudante                       \n");
    printf("    6. Gravar dados em ficheiro                  \n");
    printf("    0. Sair                                      \n");
    printf("  Opcao: ");
}


 
int main(void) {
    Estudante lista[MAX_ESTUDANTES];
    int total = 0;
    int opcao;

    printf("\n  Bem-vindo ao Sistema de Gestao de Estudantes!\n");

    do {
        exibirMenuPrincipal();
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                listaOrdenadaPorMatricula = 0;
                lerFicheiroTexto(lista, &total);
                break;
            case 2:
                listaOrdenadaPorMatricula = 0;
                lerFicheiroBinario(lista, &total, FICHEIRO_BIN);
                break;
            case 3:
                exibirLista(lista, total);
                break;
            case 4:
                menuOrdenacao(lista, total);
                break;
            case 5:
                menuPesquisa(lista, total);
                break;
            case 6:
                menuGravar(lista, total);
                break;
            case 0:
                printf("\n  Encerrando o sistema. Ate breve!\n\n");
                break;
            default:
                printf("\n  [ERRO] Opcao invalida. Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}
