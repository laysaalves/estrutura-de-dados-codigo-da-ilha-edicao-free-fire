#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ITENS 10
#define MAX_NOME 50
#define MAX_TIPO 30

enum CriterioOrdenacao {
    POR_NOME = 1,
    POR_TIPO = 2,
    POR_PRIORIDADE = 3
};

typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int quantidade;
    int prioridade;
} Item;

Item mochila[MAX_ITENS];
int totalItens = 0;
bool estaOrdenadoPorNome = false;

void adicionarItem();
void removerItem();
void listarItens();
void buscarItem();
void menuOrdenacao();
void ordenarPorNome();
void ordenarPorTipo();
void ordenarPorPrioridade();
int buscaBinaria(char* nome);
void limparBuffer();

int main() {
    int opcao;
    
    do {
        printf("\n=== MOCHILA VIRTUAL - FREE FIRE ===\n");
        printf("1. Adicionar item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar item\n");
        printf("5. Ordenar itens\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                adicionarItem();
                break;
            case 2:
                removerItem();
                break;
            case 3:
                listarItens();
                break;
            case 4:
                buscarItem();
                break;
            case 5:
                menuOrdenacao();
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void adicionarItem() {
    if (totalItens >= MAX_ITENS) {
        printf("Mochila cheia!\n");
        return;
    }

    Item novoItem;
    
    printf("Nome do item: ");
    fgets(novoItem.nome, MAX_NOME, stdin);
    novoItem.nome[strcspn(novoItem.nome, "\n")] = 0;
    
    printf("Tipo do item: ");
    fgets(novoItem.tipo, MAX_TIPO, stdin);
    novoItem.tipo[strcspn(novoItem.tipo, "\n")] = 0;
    
    printf("Quantidade: ");
    scanf("%d", &novoItem.quantidade);
    
    do {
        printf("Prioridade (1-5): ");
        scanf("%d", &novoItem.prioridade);
        if (novoItem.prioridade < 1 || novoItem.prioridade > 5) {
            printf("Prioridade deve estar entre 1 e 5!\n");
        }
    } while (novoItem.prioridade < 1 || novoItem.prioridade > 5);

    mochila[totalItens] = novoItem;
    totalItens++;
    estaOrdenadoPorNome = false;
    printf("Item adicionado com sucesso!\n");
    limparBuffer();
}

void removerItem() {
    if (totalItens == 0) {
        printf("Mochila vazia!\n");
        return;
    }

    char nome[MAX_NOME];
    printf("Digite o nome do item a remover: ");
    fgets(nome, MAX_NOME, stdin);
    nome[strcspn(nome, "\n")] = 0;

    int posicao = -1;
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) {
            posicao = i;
            break;
        }
    }

    if (posicao == -1) {
        printf("Item nao encontrado!\n");
        return;
    }

    for (int i = posicao; i < totalItens - 1; i++) {
        mochila[i] = mochila[i + 1];
    }

    totalItens--;
    printf("Item removido com sucesso!\n");
}

void listarItens() {
    if (totalItens == 0) {
        printf("Mochila vazia!\n");
        return;
    }

    printf("\n=== ITENS NA MOCHILA ===\n");
    printf("%-20s %-15s %-10s %-10s\n", "Nome", "Tipo", "Quantidade", "Prioridade");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < totalItens; i++) {
        printf("%-20s %-15s %-10d %-10d\n", 
            mochila[i].nome, 
            mochila[i].tipo, 
            mochila[i].quantidade,
            mochila[i].prioridade);
    }
}

void buscarItem() {
    if (totalItens == 0) {
        printf("Mochila vazia!\n");
        return;
    }

    char nome[MAX_NOME];
    printf("Digite o nome do item a buscar: ");
    fgets(nome, MAX_NOME, stdin);
    nome[strcspn(nome, "\n")] = 0;

    int posicao;
    if (estaOrdenadoPorNome) {
        posicao = buscaBinaria(nome);
    } else {
        printf("Lista nao esta ordenada por nome. Realizando busca sequencial...\n");
        posicao = -1;
        for (int i = 0; i < totalItens; i++) {
            if (strcmp(mochila[i].nome, nome) == 0) {
                posicao = i;
                break;
            }
        }
    }

    if (posicao == -1) {
        printf("Item nao encontrado!\n");
        return;
    }

    printf("\n=== ITEM ENCONTRADO ===\n");
    printf("Nome: %s\n", mochila[posicao].nome);
    printf("Tipo: %s\n", mochila[posicao].tipo);
    printf("Quantidade: %d\n", mochila[posicao].quantidade);
    printf("Prioridade: %d\n", mochila[posicao].prioridade);
}

void menuOrdenacao() {
    int opcao;
    int comparacoes = 0;
    
    printf("\n=== ORDENACAO ===\n");
    printf("1. Ordenar por nome\n");
    printf("2. Ordenar por tipo\n");
    printf("3. Ordenar por prioridade\n");
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    limparBuffer();

    switch (opcao) {
        case POR_NOME:
            ordenarPorNome();
            break;
        case POR_TIPO:
            ordenarPorTipo();
            break;
        case POR_PRIORIDADE:
            ordenarPorPrioridade();
            break;
        default:
            printf("Opcao invalida!\n");
            return;
    }
}

void ordenarPorNome() {
    int comparacoes = 0;
    Item chave;
    int j;

    for (int i = 1; i < totalItens; i++) {
        chave = mochila[i];
        j = i - 1;
        comparacoes++;

        while (j >= 0 && strcmp(mochila[j].nome, chave.nome) > 0) {
            mochila[j + 1] = mochila[j];
            j--;
            comparacoes++;
        }
        mochila[j + 1] = chave;
    }

    estaOrdenadoPorNome = true;
    printf("Itens ordenados por nome! Comparacoes realizadas: %d\n", comparacoes);
}

void ordenarPorTipo() {
    int comparacoes = 0;
    Item chave;
    int j;

    for (int i = 1; i < totalItens; i++) {
        chave = mochila[i];
        j = i - 1;
        comparacoes++;

        while (j >= 0 && strcmp(mochila[j].tipo, chave.tipo) > 0) {
            mochila[j + 1] = mochila[j];
            j--;
            comparacoes++;
        }
        mochila[j + 1] = chave;
    }

    estaOrdenadoPorNome = false;
    printf("Itens ordenados por tipo! Comparacoes realizadas: %d\n", comparacoes);
}

void ordenarPorPrioridade() {
    int comparacoes = 0;
    Item chave;
    int j;

    for (int i = 1; i < totalItens; i++) {
        chave = mochila[i];
        j = i - 1;
        comparacoes++;

        while (j >= 0 && mochila[j].prioridade < chave.prioridade) {
            mochila[j + 1] = mochila[j];
            j--;
            comparacoes++;
        }
        mochila[j + 1] = chave;
    }

    estaOrdenadoPorNome = false;
    printf("Itens ordenados por prioridade! Comparacoes realizadas: %d\n", comparacoes);
}

int buscaBinaria(char* nome) {
    int inicio = 0;
    int fim = totalItens - 1;
    
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        int comparacao = strcmp(mochila[meio].nome, nome);
        
        if (comparacao == 0) {
            return meio;
        }
        if (comparacao < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    
    return -1;
}