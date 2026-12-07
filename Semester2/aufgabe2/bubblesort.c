#include <stdio.h>
#include <stdlib.h>  // calloc, malloc, free, ...
#include <stddef.h> // NULL, size_t, ...
#include <time.h>

int main(int argc, const char *argv[])
{
    //---------------------------------------------- Arraygroesse einlesen
    if (argc != 2)
    {
        fprintf(stderr, "Aufruf: %s Anzahl\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0)
    {
        fprintf(stderr, "Fehler: Anzahl muss groesser als 0 sein.\n");
        return 1;
    }

    int *a = (int*)malloc(n * sizeof(int));
    if (a == NULL)
    {
        fprintf(stderr, "Fehler: Arbeitsspeicher konnte nicht reserviert werden.\n");
        return 1;
    }

    // Initialisierung des Zufallsgenerators
    srand((unsigned int)time(NULL));

    //---------------------------------------------------- Zahlen einlesen
    printf("Bitte %d ganze Zahlen eingeben: ", n);
    int k = 0;

    for (int i = 0; i < n; ++i)
    {
        if (scanf("%d", &a[i]) == 1)
        {
            ++k;
        }
        else
        {
            break;
        }
    }

    for (int i = k; i < n; ++i)
    {
        a[i] = rand();
        printf("%d\n", a[i]);
    }

    //--------------------------------------------------- Zahlen sortieren
    for (int i = n; i > 1; --i)
    {
        // groessten Wert nach hinten schieben
        for (int j = 0; j < i - 1; ++j)
        {
            if (a[j] > a[j + 1])
            {
                // Werte tauschen
                int tmp = a[j + 1];
                a[j + 1] = a[j];
                a[j] = tmp;
            }
        }
    }

    // ---------------------------------------------------- Zahlen ausgeben
    printf("Sortierte Zahlenfolge: \n");
    for (int i = 0; i < n; ++i)
    {
        printf("%d\n", a[i]);
    }

    free(a);
    return 0;
}