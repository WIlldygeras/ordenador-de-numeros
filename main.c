#include <stdio.h>

//nome dos integrantes: Gustavo Augusto Barbara, William leite Batista

// Funções de ordenação
void bubbleSort(int v[], int n) {
    int i, j, aux;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (v[j] > v[j + 1]) {
                aux = v[j]; v[j] = v[j + 1]; v[j + 1] = aux;
            }
}

void insertionSort(int v[], int n) {
    int i, j, chave;
    for (i = 1; i < n; i++) {
        chave = v[i]; j = i - 1;
        while (j >= 0 && v[j] > chave) { v[j + 1] = v[j]; j--; }
        v[j + 1] = chave;
    }
}

void selectionSort(int v[], int n) {
    int i, j, min, aux;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++)
            if (v[j] < v[min]) min = j;
        aux = v[i]; v[i] = v[min]; v[min] = aux;
    }
}

void merge(int v[], int inicio, int meio, int fim) {
    int i = inicio, j = meio + 1, k = 0;
    int aux[fim - inicio + 1];
    while (i <= meio && j <= fim)
        aux[k++] = (v[i] <= v[j]) ? v[i++] : v[j++];
    while (i <= meio) aux[k++] = v[i++];
    while (j <= fim) aux[k++] = v[j++];
    for (i = inicio, k = 0; i <= fim; i++, k++) v[i] = aux[k];
}
void mergeSort(int v[], int inicio, int fim) {
    if (inicio < fim) {
        int meio = (inicio + fim) / 2;
        mergeSort(v, inicio, meio);
        mergeSort(v, meio + 1, fim);
        merge(v, inicio, meio, fim);
    }
}

void quickSort(int v[], int inicio, int fim) {
    int i = inicio, j = fim, pivo = v[(inicio + fim) / 2], aux;
    while (i <= j) {
        while (v[i] < pivo) i++;
        while (v[j] > pivo) j--;
        if (i <= j) { aux = v[i]; v[i] = v[j]; v[j] = aux; i++; j--; }
    }
    if (inicio < j) quickSort(v, inicio, j);
    if (i < fim) quickSort(v, i, fim);
}

// Função para salvar vetor em arquivo
void salvarArquivo(const char *nomeArquivo, int v[], int n) {
    FILE *arquivo = fopen(nomeArquivo, "w");
    if (!arquivo) { printf("Erro ao criar %s!\n", nomeArquivo); return; }
    for (int i = 0; i < n; i++) fprintf(arquivo, "%d ", v[i]);
    fclose(arquivo);
}

int main() {
    int opcao, n = 7;
    int v[7];

    printf("Escolha um algoritmo:\n1-Bubble\n2-Insertion\n3-Selection\n4-Merge\n5-Quick\nOpcao: ");
    scanf("%d", &opcao);

    // Sequências diferentes para cada algoritmo
    int bubbleSeq[7]    = {13, 6, 23, 45, 7, 14, 9};
    int insertionSeq[7] = {14, 23, 9, 6, 7, 45, 13};
    int selectionSeq[7] = {45, 23, 13, 7, 6, 9, 14};
    int mergeSeq[7]     = {6, 14, 7, 23, 9, 45, 13};
    int quickSeq[7]     = {23, 6, 45, 13, 9, 14, 7};

    switch(opcao) {
        case 1:
            for(int i=0;i<n;i++) v[i]=bubbleSeq[i];
            salvarArquivo("entrada.txt", v, n);
            bubbleSort(v, n);
            salvarArquivo("saida.txt", v, n);
            break;
        case 2:
            for(int i=0;i<n;i++) v[i]=insertionSeq[i];
            salvarArquivo("entrada.txt", v, n);
            insertionSort(v, n);
            salvarArquivo("saida.txt", v, n);
            break;
        case 3:
            for(int i=0;i<n;i++) v[i]=selectionSeq[i];
            salvarArquivo("entrada.txt", v, n);
            selectionSort(v, n);
            salvarArquivo("saida.txt", v, n);
            break;
        case 4:
            for(int i=0;i<n;i++) v[i]=mergeSeq[i];
            salvarArquivo("entrada.txt", v, n);
            mergeSort(v, 0, n-1);
            salvarArquivo("saida.txt", v, n);
            break;
        case 5:
            for(int i=0;i<n;i++) v[i]=quickSeq[i];
            salvarArquivo("entrada.txt", v, n);
            quickSort(v, 0, n-1);
            salvarArquivo("saida.txt", v, n);
            break;
        default:
            printf("Opcao invalida.\n");
            return 0;
    }

    printf("Arquivos 'entrada.txt' e 'saida.txt' gerados com sucesso!\n");
    return 0;
}