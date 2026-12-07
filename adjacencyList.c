#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

Node *newNode(int v) {
    Node *p = (Node *)malloc(sizeof(Node));

    if (p == NULL) {
        printf("Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    p->vertex = v;
    p->next = NULL;

    return p;
}

int exists(Node *head, int v) {
    while (head != NULL) {
        if (head->vertex == v)
            return 1;

        head = head->next;
    }

    return 0;
}

void addEdge(Node **adj, int u, int v) {
    if (!exists(adj[u], v)) {
        Node *p = newNode(v);
        p->next = adj[u];
        adj[u] = p;
    }
}

void freeGraph(Node **adj, int n) {
    int i;

    for (i = 0; i < n; i++) {
        Node *p = adj[i];

        while (p != NULL) {
            Node *temp = p;
            p = p->next;
            free(temp);
        }
    }
}

int main(void) {
    int n, m, directed;
    int i, u, v;

    Node **adj;

    printf("Enter number of vertices (1-100): ");

    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        printf("Invalid vertex count.\n");
        return 1;
    }

    printf("Directed graph? Enter 1 for yes, 0 for no: ");

    if (scanf("%d", &directed) != 1 ||
        (directed != 0 && directed != 1)) {
        printf("Enter 1 or 0.\n");
        return 1;
    }

    printf("Enter number of edges (0 or more): ");

    if (scanf("%d", &m) != 1 || m < 0) {
        printf("Invalid edge count.\n");
        return 1;
    }

    adj = (Node **)calloc((size_t)n, sizeof(Node *));

    if (adj == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter each edge as source destination (vertices numbered 0 to %d):\n", n - 1);

    for (i = 0; i < m; i++) {

        if (scanf("%d%d", &u, &v) != 2 ||
            u < 0 || u >= n ||
            v < 0 || v >= n) {

            printf("Invalid edge. Use vertex numbers 0 to %d.\n", n - 1);

            freeGraph(adj, n);
            free(adj);

            return 1;
        }

        addEdge(adj, u, v);

        if (!directed)
            addEdge(adj, v, u);
    }

    printf("Adjacency List:\n");

    for (i = 0; i < n; i++) {

        Node *p = adj[i];

        printf("%d: ", i);

        while (p != NULL) {
            printf("%d -> ", p->vertex);
            p = p->next;
        }

        printf("NULL\n");
    }

    freeGraph(adj, n);
    free(adj);

    return 0;
}
