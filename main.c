#include <stdio.h>
#include <stdlib.h>

#define MAX_CAPACITY 50

int inserirOrdenado(int vetor[], int *tamanhoAtual, int valor) {
    if (*tamanhoAtual >= MAX_CAPACITY) {
        printf("Erro: Capacidade maxima do vetor atingida!\n");
        return 0;
    }
    int i = *tamanhoAtual - 1;
    while (i >= 0 && vetor[i] > valor) {
        vetor[i + 1] = vetor[i];
        i--;
    }
    vetor[i + 1] = valor;
    (*tamanhoAtual)++;
    return 1;
}

int buscaBinaria(int vetor[], int tamanho, int valor) {
    int esquerda = 0;
    int direita = tamanho - 1;
    
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        
        if (vetor[meio] == valor) return meio;
        if (vetor[meio] < valor) esquerda = meio + 1;
        else direita = meio - 1;
    }
    return -1; 
}

void removerElemento(int vetor[], int *tamanhoAtual, int valor) {
    int pos = buscaBinaria(vetor, *tamanhoAtual, valor);
    
    if (pos == -1) {
        printf("Elemento %d nao encontrado.\n", valor);
        return;
    }
    for (int i = pos; i < *tamanhoAtual - 1; i++) {
        vetor[i] = vetor[i + 1];
    }
    
    (*tamanhoAtual)--;
    printf("Elemento removido com sucesso.\n");
}

void imprimirVetor(int vetor[], int tamanho) {
    if (tamanho == 0) {
        printf("O vetor esta vazio.\n");
        return;
    }
    printf("Vetor atual [%d elementos]: ", tamanho);
    for (int i = 0; i < tamanho; i++) {
        printf("%d ", vetor[i]);
    }
    printf("\n");
}
int main() {
    int vetor[MAX_CAPACITY];
    int tamanhoAtual = 0;
    int qtdInicial, valor, opcao;
    do {
        printf("Digite a quantidade inicial de elementos do vetor (entre 3 e 50): ");
        scanf("%d", &qtdInicial);
        
        if (qtdInicial < 3) {
            printf("Erro: Tamanho muito pequeno! O minimo exigido eh 3.\n\n");
        } else if (qtdInicial > 50) {
            printf("Erro: Tamanho muito grande! A capacidade maxima eh 50.\n\n");
        }
    } while (qtdInicial < 3 || qtdInicial > 50);
    printf("Digite os %d valores inteiros:\n", qtdInicial);
    for (int i = 0; i < qtdInicial; i++) {
        scanf("%d", &valor);
        inserirOrdenado(vetor, &tamanhoAtual, valor);
    }
    do {
        printf("\n--- MENU ---\n");
        printf("1. Imprimir todo o vetor\n");
        printf("2. Consultar um elemento\n");
        printf("3. Remover um elemento\n");
        printf("4. Inserir um novo valor\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                imprimirVetor(vetor, tamanhoAtual);
                break;
            case 2:
                printf("Digite o valor para buscar: ");
                scanf("%d", &valor);
                int pos = buscaBinaria(vetor, tamanhoAtual, valor);
                if (pos != -1) {
                    printf("Elemento encontrado na posicao: %d (indice %d)\n", pos + 1, pos);
                } else {
                    printf("Resultado: -1 (Nao encontrado)\n");
                }
                break;
            case 3:
                printf("Digite o valor para remover: ");
                scanf("%d", &valor);
                removerElemento(vetor, &tamanhoAtual, valor);
                break;
            case 4:
                printf("Digite o valor para inserir: ");
                scanf("%d", &valor);
                if (inserirOrdenado(vetor, &tamanhoAtual, valor)) {
                    printf("Elemento inserido com sucesso.\n");
                }
                break;
            case 0:
                printf("Saindo do programa...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}
