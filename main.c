#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20
#define TAM_NOME 30
#define TAM_TIPO 20

// -------------------------------------------------
// Struct Componente
// -------------------------------------------------
typedef struct {
    char nome[TAM_NOME];
    char tipo[TAM_TIPO];
    int prioridade; // 1..10
} Componente;

// -------------------------------------------------
// Protótipos (funções obrigatórias)
 // ordenadores recebem (arr, n, &comparacoes)
void bubbleSortNome(Componente arr[], int n, long *comparacoes);
void insertionSortTipo(Componente arr[], int n, long *comparacoes);
void selectionSortPrioridade(Componente arr[], int n, long *comparacoes);

int buscaBinariaPorNome(Componente arr[], int n, const char chave[], long *comparacoes);

void mostrarComponentes(Componente arr[], int n);

// medirTempo: executa algoritmo passado e retorna tempo em segundos;
// o algoritmo deve preencher o contador de comparações via ponteiro.
double medirTempo(void (*algoritmo)(Componente[], int, long*),
                  Componente arr[], int n, long *comparacoes);

// utilitários
void limparEntrada();
void lerStringSeguro(char buffer[], int tamanho);

// -------------------------------------------------
// Implementação
// -------------------------------------------------

int main() {
    Componente componentes[MAX_COMPONENTES];
    int total = 0;
    int opcao;
    int ordenadoPorNome = 0; // flag para permitir busca binária apenas se ordenado por nome

    printf("=== Módulo de Priorização - Torre de Resgate ===\n");

    do {
        printf("\nMenu principal:\n");
        printf("1 - Cadastrar componente (max %d)\n", MAX_COMPONENTES);
        printf("2 - Listar componentes\n");
        printf("3 - Ordenar com Bubble Sort (por NOME)\n");
        printf("4 - Ordenar com Insertion Sort (por TIPO)\n");
        printf("5 - Ordenar com Selection Sort (por PRIORIDADE)\n");
        printf("6 - Busca binária por NOME (somente após ordenar por NOME)\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        if (scanf("%d", &opcao) != 1) { limparEntrada(); opcao = -1; }
        limparEntrada();

        if (opcao == 1) {
            if (total >= MAX_COMPONENTES) {
                printf("Limite atingido. Remova componentes antes de adicionar.\n");
                continue;
            }
            Componente c;
            printf("Nome do componente: ");
            lerStringSeguro(c.nome, TAM_NOME);
            printf("Tipo do componente (ex: controle/suporte/propulsao): ");
            lerStringSeguro(c.tipo, TAM_TIPO);
            do {
                printf("Prioridade (1 a 10): ");
                if (scanf("%d", &c.prioridade) != 1) { limparEntrada(); c.prioridade = -1; }
                limparEntrada();
            } while (c.prioridade < 1 || c.prioridade > 10);

            componentes[total++] = c;
            ordenadoPorNome = 0; // inserção quebra a ordenação
            printf("Componente cadastrado com sucesso!\n");

        } else if (opcao == 2) {
            mostrarComponentes(componentes, total);

        } else if (opcao == 3) {
            if (total == 0) { printf("Nenhum componente cadastrado.\n"); continue; }
            long compar = 0;
            // medir tempo e mostrar resultados
            double secs = medirTempo(bubbleSortNome, componentes, total, &compar);
            printf("\nBubble Sort (por NOME) concluído: comparações = %ld, tempo = %.6f s\n", compar, secs);
            mostrarComponentes(componentes, total);
            ordenadoPorNome = 1;

        } else if (opcao == 4) {
            if (total == 0) { printf("Nenhum componente cadastrado.\n"); continue; }
            long compar = 0;
            double secs = medirTempo(insertionSortTipo, componentes, total, &compar);
            printf("\nInsertion Sort (por TIPO) concluído: comparações = %ld, tempo = %.6f s\n", compar, secs);
            mostrarComponentes(componentes, total);
            ordenadoPorNome = 0;

        } else if (opcao == 5) {
            if (total == 0) { printf("Nenhum componente cadastrado.\n"); continue; }
            long compar = 0;
            double secs = medirTempo(selectionSortPrioridade, componentes, total, &compar);
            printf("\nSelection Sort (por PRIORIDADE) concluído: comparações = %ld, tempo = %.6f s\n", compar, secs);
            mostrarComponentes(componentes, total);
            ordenadoPorNome = 0;

        } else if (opcao == 6) {
            if (!ordenadoPorNome) {
                printf("Para fazer busca binária, ordene primeiro por NOME (opção 3).\n");
                continue;
            }
            if (total == 0) { printf("Nenhum componente cadastrado.\n"); continue; }
            char chave[TAM_NOME];
            printf("Nome do componente-chave a buscar: ");
            lerStringSeguro(chave, TAM_NOME);
            long compar = 0;
            int pos = buscaBinariaPorNome(componentes, total, chave, &compar);
            if (pos >= 0) {
                printf("Componente-chave encontrado na posição %d:\n", pos);
                printf("  Nome: %s | Tipo: %s | Prioridade: %d\n",
                       componentes[pos].nome, componentes[pos].tipo, componentes[pos].prioridade);
            } else {
                printf("Componente não encontrado.\n");
            }
            printf("Comparações (busca binária): %ld\n", compar);
        } else if (opcao == 0) {
            printf("Encerrando módulo. Boa sorte!\n");
        } else {
            printf("Opção inválida.\n");
        }

    } while (opcao != 0);

    return 0;
}

// -------------------------------------------------
// Funções de ordenação e busca
// Cada algoritmo incrementa *comparacoes sempre que realiza
// uma comparação 'logicamente relevante' entre chaves.
// -------------------------------------------------

// Bubble sort por nome (string)
void bubbleSortNome(Componente arr[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        int trocou = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            (*comparacoes)++; // comparando arr[j].nome com arr[j+1].nome
            if (strcmp(arr[j].nome, arr[j+1].nome) > 0) {
                Componente tmp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = tmp;
                trocou = 1;
            }
        }
        if (!trocou) break; // otimização comum
    }
}

// Insertion sort por tipo (string)
void insertionSortTipo(Componente arr[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 1; i < n; i++) {
        Componente chave = arr[i];
        int j = i - 1;
        // enquanto j>=0 e arr[j].tipo > chave.tipo
        while (j >= 0) {
            (*comparacoes)++;
            if (strcmp(arr[j].tipo, chave.tipo) > 0) {
                arr[j+1] = arr[j];
                j--;
            } else {
                break;
            }
        }
        arr[j+1] = chave;
    }
}

// Selection sort por prioridade (int) - menor prioridade primeiro (1..10)
void selectionSortPrioridade(Componente arr[], int n, long *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < n - 1; i++) {
        int idxMin = i;
        for (int j = i + 1; j < n; j++) {
            (*comparacoes)++;
            if (arr[j].prioridade < arr[idxMin].prioridade) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            Componente tmp = arr[i];
            arr[i] = arr[idxMin];
            arr[idxMin] = tmp;
        }
    }
}

// Busca binária por nome (assume arr[] ordenado por nome).
// Retorna índice ou -1. Comparações incrementadas.
int buscaBinariaPorNome(Componente arr[], int n, const char chave[], long *comparacoes) {
    int inicio = 0, fim = n - 1;
    *comparacoes = 0;
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        (*comparacoes)++;
        int cmp = strcmp(arr[meio].nome, chave);
        if (cmp == 0) return meio;
        else if (cmp < 0) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}

// -------------------------------------------------
// Função medirTempo: executa algoritmo e devolve tempo em segundos.
// -------------------------------------------------
double medirTempo(void (*algoritmo)(Componente[], int, long*),
                  Componente arr[], int n, long *comparacoes) {
    clock_t inicio, fim;
    inicio = clock();
    algoritmo(arr, n, comparacoes);
    fim = clock();
    return (double)(fim - inicio) / CLOCKS_PER_SEC;
}

// -------------------------------------------------
// Mostrar componentes formatado
// -------------------------------------------------
void mostrarComponentes(Componente arr[], int n) {
    if (n == 0) {
        printf("Nenhum componente cadastrado.\n");
        return;
    }
    printf("\n--- Lista de componentes (%d) ---\n", n);
    printf("%-3s | %-28s | %-12s | %s\n", "Idx", "Nome", "Tipo", "Prioridade");
    printf("----+------------------------------+--------------+----------\n");
    for (int i = 0; i < n; i++) {
        printf("%-3d | %-28s | %-12s | %d\n",
               i, arr[i].nome, arr[i].tipo, arr[i].prioridade);
    }
}

// -------------------------------------------------
// Utilitários para entrada segura
// -------------------------------------------------
void limparEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) ; // esvazia stdin
}

void lerStringSeguro(char buffer[], int tamanho) {
    if (fgets(buffer, tamanho, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    // remove newline final, se existir
    buffer[strcspn(buffer, "\n")] = '\0';
}
