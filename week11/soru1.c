#include <stdio.h>

#define N1 6
#define N2 6
#define INF 999999

/* =========================================================
   SORU 1 - BIPARTITE GRAPH
   Dugumler: 1, 2, 3, 4, 5, 6
   Kenarlar: (1,2), (1,4), (2,3), (3,4), (3,6), (4,5), (5,6)
   ========================================================= */

void addEdge(int g[N1][N1], int u, int v)
{
    g[u - 1][v - 1] = 1;
    g[v - 1][u - 1] = 1;
}

void printDegrees(int g[N1][N1])
{
    int totalDegree = 0, maxDegree = 0;

    printf("Dugum dereceleri:\n");
    for (int i = 0; i < N1; i++)
    {
        int degree = 0;
        for (int j = 0; j < N1; j++)
            degree += g[i][j];

        printf("%d. dugum: %d\n", i + 1, degree);
        totalDegree += degree;
        if (degree > maxDegree)
            maxDegree = degree;
    }

    printf("Grafin toplam derece degeri: %d\n", totalDegree);
    printf("En buyuk dugum derecesi: %d\n", maxDegree);
}

int isBipartite(int g[N1][N1], int showColors)
{
    int color[N1];
    int queue[N1];

    for (int i = 0; i < N1; i++)
        color[i] = -1;

    /* Baslangic dugumu 1, renk/parite 0 */
    int front = 0, rear = 0;
    color[0] = 0;
    queue[rear++] = 0;

    while (front < rear)
    {
        int u = queue[front++];

        for (int v = 0; v < N1; v++)
        {
            if (g[u][v])
            {
                if (color[v] == -1)
                {
                    color[v] = 1 - color[u];
                    queue[rear++] = v;
                }
                else if (color[v] == color[u])
                {
                    if (showColors)
                        printf("Ayni renkte komsu dugum bulundu: %d ve %d\n", u + 1, v + 1);
                    return 0;
                }
            }
        }
    }

    if (showColors)
    {
        printf("Dugum renkleri (0 ve 1):\n");
        for (int i = 0; i < N1; i++)
            printf("%d. dugum: %d\n", i + 1, color[i]);
    }

    return 1;
}

void question1(void)
{
    int g[N1][N1] = { 0 };

    addEdge(g, 1, 2);
    addEdge(g, 1, 4);
    addEdge(g, 2, 3);
    addEdge(g, 3, 4);
    addEdge(g, 3, 6);
    addEdge(g, 4, 5);
    addEdge(g, 5, 6);