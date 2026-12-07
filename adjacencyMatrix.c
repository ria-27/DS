#include <stdio.h>

#define MAX 50

int main(void) {
    int a[MAX][MAX] = {{0}};
    int n, m, directed;
    int i, j, u, v;

    printf("Enter number of vertices (1-%d): ", MAX);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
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

    printf("Enter each edge as source destination (vertices numbered 0 to %d):\n", n - 1);

    for (i = 0; i < m; i++) {

        if (scanf("%d%d", &u, &v) != 2 ||
            u < 0 || u >= n ||
            v < 0 || v >= n) {

            printf("Invalid edge. Use vertex numbers 0 to %d.\n", n - 1);
            return 1;
        }

        a[u][v] = 1;

        if (!directed)
            a[v][u] = 1;
    }

    printf("Adjacency Matrix:\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    return 0;
}
