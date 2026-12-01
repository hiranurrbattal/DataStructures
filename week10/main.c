#include <stdio.h>

#define V 5

/*
    10. Hafta Odev - BFS ve DFS

    Sehirler:
    A: Istanbul
    B: Ankara
    C: Izmir
    D: Bursa
    E: Antalya

    Baglantilar (yonsüz):
    A-B, A-D, B-C, B-E, D-E

    Graf:
        C
        |
    A--B
    |  |
    D--E

    Baslangic sehri: A (Istanbul)
*/

char sehirler[V] = { 'A', 'B', 'C', 'D', 'E' };

/* Komşuluk matrisi: 1 varsa iki sehir arasinda baglanti vardir. */
int graf[V][V] = {
    /* A  B  C  D  E */
    {  0, 1, 0, 1, 0 }, /* A */
    {  1, 0, 1, 0, 1 }, /* B */
    {  0, 1, 0, 0, 0 }, /* C */
    {  1, 0, 0, 0, 1 }, /* D */
    {  0, 1, 0, 1, 0 }  /* E */
};

void BFS(int baslangic)
{
    int ziyaret[V] = { 0 };
    int kuyruk[V];
    int on = 0, arka = 0;

    ziyaret[baslangic] = 1;
    kuyruk[arka++] = baslangic;

    printf("BFS dolasim sirasi: ");

    while (on < arka)
    {
        int mevcut = kuyruk[on++];
        printf("%c ", sehirler[mevcut]);

        for (int i = 0; i < V; i++)
        {
            if (graf[mevcut][i] == 1 && ziyaret[i] == 0)
            {
                ziyaret[i] = 1;
                kuyruk[arka++] = i;
            }
        }
    }

    printf("\n");
}

void DFS(int dugum, int ziyaret[])
{
    ziyaret[dugum] = 1;
    printf("%c ", sehirler[dugum]);

    for (int i = 0; i < V; i++)
    {
        if (graf[dugum][i] == 1 && ziyaret[i] == 0)
        {
            DFS(i, ziyaret);
        }
    }
}

int main(void)
{
    int ziyaret[V] = { 0 };

    printf("Sehirler: A-Istanbul, B-Ankara, C-Izmir, D-Bursa, E-Antalya\n");

    /* BFS fonksiyonu kendi ziyaret dizisini kullanir. */
    BFS(0);

    printf("DFS dolasim sirasi: ");
    DFS(0, ziyaret);
    printf("\n");

    return 0;
}
