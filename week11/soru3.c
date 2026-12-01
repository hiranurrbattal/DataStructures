
#include <stdio.h>
#include <stdlib.h>

#define COURSES 6
#define STUDENTS 4

void addConflict(int g[COURSES][COURSES], int a, int b)
{
    g[a][b] = 1;
    g[b][a] = 1;
}

void buildConflictGraph(int g[COURSES][COURSES],
    int dropStudent4D4)
{
    int courses[STUDENTS][3] = {
        {0, 1, 4},
        {0, 2, 4},
        {2, 3, 5},
        {3, 4, 5}
    };

    for (int i = 0; i < COURSES; i++)
        for (int j = 0; j < COURSES; j++)
            g[i][j] = 0;

    for (int s = 0; s < STUDENTS; s++)
    {
        if (dropStudent4D4 && s == 3)
        {
            addConflict(g, 3, 5);
            continue;
        }

        for (int i = 0; i < 3; i++)
        {
            for (int j = i + 1; j < 3; j++)
            {
                addConflict(g, courses[s][i],
                    courses[s][j]);
            }
        }
    }
}

void welchPowell(int g[COURSES][COURSES],
    int color[COURSES],
    int* colorCount)
{
    int degree[COURSES];
    int order[COURSES];

    for (int i = 0; i < COURSES; i++)
    {
        degree[i] = 0;
        order[i] = i;
        color[i] = -1;

        for (int j = 0; j < COURSES; j++)
            degree[i] += g[i][j];
    }

    for (int i = 0; i < COURSES - 1; i++)
    {
        for (int j = i + 1; j < COURSES; j++)
        {
            if (degree[order[j]] > degree[order[i]])
            {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    int colorNo = 0;
    int uncolored = COURSES;

    while (uncolored > 0)
    {
        int chosen[COURSES] = { 0 };

        for (int k = 0; k < COURSES; k++)
        {
            int v = order[k];

            if (color[v] != -1)
                continue;

            int canColor = 1;

            for (int u = 0; u < COURSES; u++)
            {
                if (chosen[u] && g[v][u])
                {
                    canColor = 0;
                    break;
                }
            }

            if (canColor)
            {
                color[v] = colorNo;
                chosen[v] = 1;
                uncolored--;
            }
        }

        colorNo++;
    }

    *colorCount = colorNo;
}

void printSchedule(int g[COURSES][COURSES],
    const char* title)
{
    int color[COURSES], colorCount;
    int degree[COURSES];

    welchPowell(g, color, &colorCount);

    printf("\n%s\n", title);
    printf("Ders dereceleri:\n");

    for (int i = 0; i < COURSES; i++)
    {
        degree[i] = 0;

        for (int j = 0; j < COURSES; j++)
            degree[i] += g[i][j];

        printf("d%d: %d\n", i, degree[i]);
    }

    printf("Minimum sinav oturumu: %d\n", colorCount);

    for (int c = 0; c < colorCount; c++)
    {
        printf("Oturum %d: ", c + 1);

        for (int i = 0; i < COURSES; i++)
        {
            if (color[i] == c)
                printf("d%d ", i);
        }

        printf("\n");
    }
}

void question3(void)
{
    int graph[COURSES][COURSES];

    printf("\n========== SORU 3: WELCH-POWELL ==========\n");

    buildConflictGraph(graph, 0);

    printSchedule(graph,
        "Ilk ders cakisma grafigi:");

    buildConflictGraph(graph, 1);

    printSchedule(graph,
        "Ogrenci-4 d4 dersini biraktiktan sonraki durum:");
}

int main(void)
{
    question3();
    return 0;
}
