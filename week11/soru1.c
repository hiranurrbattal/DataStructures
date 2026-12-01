
#include <stdio.h>

#define N 6

void addEdge(int g[N][N], int u, int v)
{
    g[u - 1][v - 1] = 1;
    g[v - 1][u - 1] = 1;
}

void printMatrix(int g[N][N])
{
    printf("\nKomþuluk Matrisi:\n");

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%d ", g[i][j]);

        printf("\n");
    }
}

void printDegrees(int g[N][N])
{
    int totalDegree = 0;

    printf("\nDugum Dereceleri:\n");

    for (int i = 0; i < N; i++)
    {
        int degree = 0;

        for (int j = 0; j < N; j++)
            degree += g[i][j];

        printf("%d. dugum: %d\n", i + 1, degree);
        totalDegree += degree;
    }

    printf("Grafin genel derece toplami: %d\n", totalDegree);
}

int isBipartite(int g[N][N])
{
    int color[N];
    int queue[N];

    for (int i = 0; i < N; i++)
        color[i] = -1;

    int front = 0, rear = 0;

    color[0] = 0;
    queue[rear++] = 0;

    while (front < rear)
    {
        int u = queue[front++];

        for (int v = 0; v < N; v++)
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
                    return 0;
                }
            }
        }
    }

    printf("\nDugum Renkleri:\n");

    for (int i = 0; i < N; i++)
        printf("%d. dugum: %d\n", i + 1, color[i]);

    return 1;
}

int main(void)
{
    int g[N][N] = { 0 };

    addEdge(g, 1, 2);
    addEdge(g, 1, 4);
    addEdge(g, 2, 3);
    addEdge(g, 3, 4);
    addEdge(g, 3, 6);
    addEdge(g, 4, 5);
    addEdge(g, 5, 6);

    printf("ILK GRAF\n");

    printMatrix(g);
    printDegrees(g);

    if (isBipartite(g))
        printf("\nGraf iki parcalidir (Bipartite).\n");
    else
        printf("\nGraf iki parcalý degildir.\n");

    printf("\n(2,4) KENARI EKLENIYOR...\n");

    addEdge(g, 2, 4);

    printMatrix(g);

    if (isBipartite(g))
        printf("\nYeni graf iki parcalidir.\n");
    else
        printf("\nYeni graf iki parcalý degildir (Bipartite degil).\n");

    return 0;
}
