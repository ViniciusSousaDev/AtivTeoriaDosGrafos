#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int vertice;
    struct No* prox;
} No;

typedef struct {
    int numVertices;
    No** listaAdj;
} Grafo;

Grafo* criarGrafo(int vertices) {
    Grafo* g = (Grafo*) malloc(sizeof(Grafo));
    g->numVertices = vertices;

    g->listaAdj = (No**) malloc((vertices + 1) * sizeof(No*));

    for (int i = 0; i <= vertices; i++) {
        g->listaAdj[i] = NULL;
    }

    return g;
}

No* criarNo(int v) {
    No* novo = (No*) malloc(sizeof(No));
    novo->vertice = v;
    novo->prox = NULL;
    return novo;
}

void adicionarAresta(Grafo* g, int origem, int destino) {
    No* novo = criarNo(destino);
    novo->prox = g->listaAdj[origem];
    g->listaAdj[origem] = novo;

    novo = criarNo(origem);
    novo->prox = g->listaAdj[destino];
    g->listaAdj[destino] = novo;
}

void bfs(Grafo* g, int origem, int destino) {
    int* visitado = (int*) calloc(g->numVertices + 1, sizeof(int));
    int* fila = (int*) malloc((g->numVertices + 1) * sizeof(int));
    int* pai = (int*) malloc((g->numVertices + 1) * sizeof(int));

    int inicio = 0, fim = 0;

    fila[fim++] = origem;
    visitado[origem] = 1;
    pai[origem] = -1;

    int encontrou = 0;

    while (inicio < fim) {
        int atual = fila[inicio++];

        if (atual == destino) {
            encontrou = 1;
            break;
        }

        No* temp = g->listaAdj[atual];
        while (temp) {
            int v = temp->vertice;

            if (!visitado[v]) {
                fila[fim++] = v;
                visitado[v] = 1;
                pai[v] = atual;
            }

            temp = temp->prox;
        }
    }

    if (encontrou) {
        printf("Caminho: ");
        int caminho[g->numVertices + 1];
        int i = 0;

        for (int v = destino; v != -1; v = pai[v]) {
            caminho[i++] = v;
        }

        for (int j = i - 1; j >= 0; j--) {
            printf("%d ", caminho[j]);
        }
        printf("\n");
    } else {
        printf("Nao existe caminho!\n");
    }

    free(visitado);
    free(fila);
    free(pai);
}

int main() {
    int vertices, arestas;

    printf("Numero de vertices: ");
    scanf("%d", &vertices);

    Grafo* g = criarGrafo(vertices);

    printf("Numero de arestas: ");
    scanf("%d", &arestas);

    printf("Digite as arestas (origem destino):\n");
    for (int i = 0; i < arestas; i++) {
        int o, d;
        scanf("%d %d", &o, &d);

        if (o < 1 || o > vertices || d < 1 || d > vertices) {
            printf("Vertice invalido! Tente novamente.\n");
            i--;
            continue;
        }

        adicionarAresta(g, o, d);
    }

    int origem, destino;

    printf("Vertice de origem: ");
    scanf("%d", &origem);

    printf("Vertice de destino: ");
    scanf("%d", &destino);

    if (origem < 1 || origem > vertices || destino < 1 || destino > vertices) {
        printf("Vertices invalidos!\n");
        return 1;
    }

    bfs(g, origem, destino);

    return 0;
}