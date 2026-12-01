#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 256

typedef struct node {
    int item;
    long long freq;
    struct node *left, *right;
} t_node;

t_node *criarNo(int item, long long freq, t_node *esq, t_node *dir) {
    t_node *no = malloc(sizeof(t_node));
    no->item = item;
    no->freq = freq;
    no->left = esq;
    no->right = dir;
    return no;
}

void destroy(t_node *no) {
    if (no != NULL) {
        destroy(no->left);
        destroy(no->right);
        free(no);
    }
}

t_node *retirarMenor(t_node *vetor[], int *n) {
    int menor = 0;
    for (int i = 1; i < *n; i++) {
        if (vetor[i]->freq < vetor[menor]->freq ||
            (vetor[i]->freq == vetor[menor]->freq && vetor[i]->item == -1 && vetor[menor]->item != -1)) menor = i;
    }
    t_node *no = vetor[menor];
    for (int i = menor; i < *n - 1; i++) vetor[i] = vetor[i + 1];
    (*n)--;
    return no;
}

t_node *calcular(int freq[]) {
    t_node *vetor[MAX];
    int n = 0;
    for (int i = 0; i < MAX; i++) {
        if (freq[i] > 0) vetor[n++] = criarNo(i, freq[i], NULL, NULL);
    }
    if (n == 0) return NULL;
    while (n > 1) {
        t_node *esq = retirarMenor(vetor, &n);
        t_node *dir = retirarMenor(vetor, &n);
        vetor[n++] = criarNo(-1, esq->freq + dir->freq, esq, dir);
    }
    return vetor[0];
}

void gerarCodigos(t_node *no, char caminho[], int nivel, char codigos[][MAX]) {
    if (no == NULL) return;
    if (no->item != -1) {
        if (nivel == 0) caminho[nivel++] = '0';
        caminho[nivel] = '\0';
        strcpy(codigos[no->item], caminho);
        return;
    }
    caminho[nivel] = '0';
    gerarCodigos(no->left, caminho, nivel + 1, codigos);
    caminho[nivel] = '1';
    gerarCodigos(no->right, caminho, nivel + 1, codigos);
}

void codificar(char texto[], char codigos[][MAX], int freq[]) {
    int n = strlen(texto), total = 0, quantidade = 0, bits = 1;
    for (int i = 0; i < MAX; i++) {
        if (freq[i] > 0) quantidade++;
    }
    while ((1 << bits) < quantidade) bits++;
    for (int i = 0; i < n; i++) {
        unsigned char c = texto[i];
        if (codigos[c][0] == '\0') {
            printf("invalid\n");
            return;
        }
        total += strlen(codigos[c]);
    }
    if (n == 0) return;
    for (int i = 0; i < n; i++) printf("%s", codigos[(unsigned char)texto[i]]);
    printf(" %.2f%% %.2f%%\n", total * 100.0 / (n * 8), total * 100.0 / (n * bits));
}

void decodificar(t_node *raiz, char bits[]) {
    if (raiz == NULL) {
        printf("invalid\n");
        return;
    }
    t_node *no = raiz;
    char texto[4096];
    int n = 0;
    for (int i = 0; bits[i] != '\0'; i++) {
        if (raiz->item != -1 && bits[i] == '0') no = raiz;
        else if (bits[i] == '0') no = no->left;
        else if (bits[i] == '1') no = no->right;
        else no = NULL;
        if (no == NULL) {
            printf("invalid\n");
            return;
        }
        if (no->item != -1) {
            texto[n++] = no->item;
            no = raiz;
        }
    }
    if (no != raiz) printf("invalid\n");
    else {
        texto[n] = '\0';
        printf("%s\n", texto);
    }
}

int main() {
    int freq[MAX] = {0};
    char codigos[MAX][MAX] = {{0}}, caminho[MAX];
    char comando[20], texto[4096], item;
    int valor;
    t_node *raiz = NULL;
    while (scanf("%19s", comando) == 1) {
        if (strcmp(comando, "exit") == 0) break;
        if (strcmp(comando, "add") == 0) {
            if (scanf(" %c %d", &item, &valor) == 2 && valor >= 0) {
                freq[(unsigned char)item] = valor;
                destroy(raiz);
                raiz = NULL;
                memset(codigos, 0, sizeof(codigos));
            }
        } else if (strcmp(comando, "calc") == 0) {
            destroy(raiz);
            raiz = calcular(freq);
            memset(codigos, 0, sizeof(codigos));
            gerarCodigos(raiz, caminho, 0, codigos);
        } else if (strcmp(comando, "print") == 0) {
            for (int i = 0; i < MAX; i++) {
                if (codigos[i][0] != '\0') printf("%c com frequencia %d codificado como %s\n", i, freq[i], codigos[i]);
            }
        } else if (strcmp(comando, "cod") == 0) {
            if (scanf("%4095s", texto) == 1) codificar(texto, codigos, freq);
        } else if (strcmp(comando, "dec") == 0) {
            if (scanf("%4095s", texto) == 1) decodificar(raiz, texto);
        } else if (strcmp(comando, "clear") == 0) {
            memset(freq, 0, sizeof(freq));
            memset(codigos, 0, sizeof(codigos));
            destroy(raiz);
            raiz = NULL;
        }
    }
    destroy(raiz);
    return 0;
}
