
#include <stdio.h>
#include <stdlib.h>

#define N2 6
#define INF 999999

char names[N2] = { 'A', 'B', 'C', 'D', 'E', 'F' };

void dijkstra(int graph[N2][N2], int start,
    int dist[N2], int prev[N2], int known[N2])
{
    for (int i = 0; i < N2; i++)
    {
        dist[i] = INF;
        prev[i] = -1;
        known[i] = 0;
    }

    dist[start] = 0;

    for (int count = 0; count < N2; count++)
    {
        int u = -1;
        int best = INF;

        for (int i = 0; i < N2; i++)
        {
            if (!known[i] && dist[i] < best)
            {
                best = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        known[u] = 1;

        for (int v = 0; v < N2; v++)
        {
            if (graph[u][v] > 0 && !known[v] &&
                dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
                prev[v] = u;
            }
        }
    }
}

void printPath(int prev[N2], int node)
{
    if (prev[node] != -1)
    {
        printPath(prev, prev[node]);
        printf(" -> ");
    }

    printf("%c", names[node]);
}

void question2(void)
{
    int graph[N2][N2] = { 0 };

    graph[0][1] = graph[1][0] = 7;
    graph[0][2] = graph[2][0] = 5;
    graph[0][5] = graph[5][0] = 1;
    graph[1][2] = graph[2][1] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[1][4] = graph[4][1] = 3;
    graph[2][3] = graph[3][2] = 2;
    graph[2][4] = graph[4][2] = 1;
    graph[3][5] = graph[5][3] = 7;
    graph[4][5] = graph[5][4] = 2;

    int dist[N2], prev[N2], known[N2];
    char rootChar;

    printf("\n========== SORU 2: DIJKSTRA ==========\n");
    printf("Kok dugumu giriniz (A-F): ");

    if (scanf(" %c", &rootChar) != 1)
        rootChar = 'A';

    if (rootChar >= 'a' && rootChar <= 'f')
        rootChar = rootChar - 'a' + 'A';

    if (rootChar < 'A' || rootChar > 'F')
        rootChar = 'A';

    dijkstra(graph, rootChar - 'A', dist, prev, known);

    printf("%c dugumu icin Dijkstra tablosu:\n", rootChar);
    printf("Dugum\tKnown\tDistance\tPath\n");

    for (int i = 0; i < N2; i++)
    {
        printf("%c\t%s\t", names[i],
            known[i] ? "Evet" : "Hayir");

        if (dist[i] >= INF)
            printf("Yok\t\t");
        else
            printf("%d\t\t", dist[i]);

        if (dist[i] < INF)
            printPath(prev, i);
        else
            printf("Ulasilamiyor");

        printf("\n");
    }

    dijkstra(graph, 0, dist, prev, known);

    printf("\nA dugumunden en kisa yollar:\n");

    printf("A -> B: ");
    printPath(prev, 1);
    printf(" | Toplam maliyet: %d\n", dist[1]);

    printf("A -> D: ");
    printPath(prev, 3);
    printf(" | Toplam maliyet: %d\n", dist[3]);

    printf("\nTum dugumlerin toplam maliyetleri:\n");

    int bestSum = INF;

    for (int s = 0; s < N2; s++)
    {
        dijkstra(graph, s, dist, prev, known);

        int sum = 0;

        for (int i = 0; i < N2; i++)
            sum += dist[i];

        printf("%c dugumu: %d\n", names[s], sum);

        if (sum < bestSum)
            bestSum = sum;
    }

    printf("En merkezi dugum(ler): ");

    for (int s = 0; s < N2; s++)
    {
        dijkstra(graph, s, dist, prev, known);

        int sum = 0;

        for (int i = 0; i < N2; i++)
            sum += dist[i];

        if (sum == bestSum)
            printf("%c ", names[s]);
    }

    printf("\nEn dusuk toplam maliyet: %d\n", bestSum);
}

int main(void)
{
    question2();
    return 0;
}
