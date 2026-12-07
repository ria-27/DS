#include <stdio.h>

#define MAX 100

int main(void) {
    int a[MAX][MAX] = {{0}};
    int visited[MAX] = {0};

    int n, m, directed;
    int i, u, v, start;

    int queue[MAX];
    int front = 0, rear = 0;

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

    printf("Enter number of edges: ");

    if (scanf("%d", &m) != 1 || m < 0) {
        printf("Invalid edge count.\n");
        return 1;
    }

    printf("Enter edges (u v), vertices 0 to %d:\n", n - 1);

    for (i = 0; i < m; i++) {

        if (scanf("%d%d", &u, &v) != 2 ||
            u < 0 || u >= n ||
            v < 0 || v >= n) {

            printf("Invalid edge.\n");
            return 1;
        }

        a[u][v] = 1;

        if (!directed)
            a[v][u] = 1;
    }

    printf("Enter starting vertex (0-%d): ", n - 1);

    if (scanf("%d", &start) != 1 ||
        start < 0 || start >= n) {

        printf("Invalid starting vertex.\n");
        return 1;
    }

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS traversal: ");

    while (front < rear) {

        int current = queue[front++];

        printf("%d ", current);

        for (i = 0; i < n; i++) {

            if (a[current][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    printf("\n");

    return 0;
}
