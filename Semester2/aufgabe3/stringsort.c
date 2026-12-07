#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void bubblesort(char* a[], int n);

int main(int argc, char* argv[])
{
    //--------------------------------------------- Arraygroesse bestimmen
    if (argc != 1 + 1)
    {
        fprintf(stderr, "Aufruf: %s Anzahl\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n < 1)
    {
        fprintf(stderr, "Anzahl muss mindestens 1 sein\n");
        return 1;
    }

    //--------------------------------------------------- Strings wuerfeln
    // Speicher fuer das Array von String-Zeigern reservieren
    char** a = (char**) malloc(n * sizeof(char*));
    if (a == NULL)
    {
        fprintf(stderr, "Fehler bei der Speicherreservierung fuer das Array\n");
        return 1;
    }

    // Zufallsgenerator initialisieren (analog zu Java)
    srand((unsigned int) time(NULL));

    // Bestimmung der benoetigten Laenge m fuer jeden einzelnen String
    size_t m = strlen(argv[1]) + 1;

    printf("Unsortiertes Array:\n");
    for (int i = 0; i < n; ++i)
    {
        int r = rand() % n; // Zufallszahl von 0 bis n-1

        // Speicher fuer den einzelnen String reservieren
        a[i] = (char*) malloc(m * sizeof(char));
        if (a[i] == NULL)
        {
            fprintf(stderr, "Fehler bei der Speicherreservierung fuer String %d\n", i);
            // Bereits reservierten Speicher aufraeumen vor dem Abbruch
            for (int j = 0; j < i; ++j)
            {
                free(a[j]);
            }
            free(a);
            return 1;
        }

        // Zahl in String umwandeln und im reservierten Speicher ablegen
        sprintf(a[i], "%d", r);
        printf("%s ", a[i]);
    }
    printf("\n");

    //-------------------------------------------------- Strings sortieren
    bubblesort(a, n);

    //--------------------------------------------------- Strings ausgeben
    printf("Sortiertes Array:\n");

    /* Platzbedarf fuer den Ausgabestring berechnen:
     * Im schlimmsten Fall ist kein Element ein Duplikat. Dann brauchen wir:
     * n * (Laenge eines Elements) + (n - 1) Leerzeichen + 1 fuer '\0'.
     * Da m gross genug fuer jedes Element ist, ist (n * m) absolut sicher.
     */
    size_t ausgabe_groesse = n * m + n + 1;
    char* s = (char*) malloc(ausgabe_groesse * sizeof(char));
    if (s == NULL)
    {
        fprintf(stderr, "Fehler bei der Speicherreservierung fuer den Ausgabestring\n");
        for (int i = 0; i < n; ++i)
        {
            free(a[i]);
        }
        free(a);
        return 1;
    }

    // String initialisieren
    s[0] = '\0';

    // Das erste Element kopieren (analog zu s.append(a[0]))
    strcat(s, a[0]);

    for (int i = 1; i < n; ++i)
    {
        if (strcmp(a[i], a[i - 1]) == 0)
        {
            strcat(s, "*");
        }
        else
        {
            strcat(s, " ");
            strcat(s, a[i]);
        }
    }

    // Den zusammengesetzten String ausgeben
    printf("%s\n", s);

    //--------------------------------------------------- Speicher freigeben
    free(s);
    for (int i = 0; i < n; ++i)
    {
        free(a[i]);
    }
    free(a);

    return 0;
}

// bubblesort implementiert den Sortieralgorithmus fuer ein String-Array
void bubblesort(char* a[], int n)
{
    for (int i = n; i > 1; --i)
    {
        // groessten Wert nach hinten schieben
        for (int j = 0; j < i - 1; ++j)
        {
            // strcmp liefert > 0, wenn a[j] alphabetisch nach a[j+1] kommt
            if (strcmp(a[j], a[j + 1]) > 0)
            {
                // Zeiger tauschen (sehr effizient, da keine Strings kopiert werden)
                char* tmp = a[j + 1];
                a[j + 1] = a[j];
                a[j] = tmp;
            }
        }
    }
}