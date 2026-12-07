#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void bubblesort(void* base, size_t num, size_t size, int (*compar)(const void*, const void*));

int main(int argc, char* argv[])
{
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

    size_t m = strlen(argv[1]) + 1;

    char* a = (char*) malloc(n * m * sizeof(char));
    if (a == NULL)
    {
        fprintf(stderr, "Fehler bei der Speicherreservierung fuer den String-Block\n");
        return 1;
    }

    srand((unsigned int) time(NULL));

    printf("Unsortiertes Array:\n");
    for (int i = 0; i < n; ++i)
    {
        int r = rand() % n;
        char* current_slot = a + (i * m);

        sprintf(current_slot, "%d", r);
        printf("%s ", current_slot);
    }
    printf("\n");

    bubblesort(a, n, m, (int (*)(const void*, const void*)) strcmp);

    printf("Sortiertes Array:\n");

    size_t ausgabe_groesse = n * m + n + 1;
    char* s = (char*) malloc(ausgabe_groesse * sizeof(char));
    if (s == NULL)
    {
        fprintf(stderr, "Fehler bei der Speicherreservierung fuer den Ausgabestring\n");
        free(a);
        return 1;
    }

    s[0] = '\0';
    strcat(s, a);

    for (int i = 1; i < n; ++i)
    {
        char* current = a + (i * m);
        char* previous = a + ((i - 1) * m);

        if (strcmp(current, previous) == 0)
        {
            strcat(s, "*");
        }
        else
        {
            strcat(s, " ");
            strcat(s, current);
        }
    }

    printf("%s\n", s);

    free(s);
    free(a);

    return 0;
}

void bubblesort(void* base, size_t num, size_t size, int (*compar)(const void*, const void*))
{
    char* base_bytes = (char*) base;

    char* tmp = (char*) malloc(size);
    if (tmp == NULL)
    {
        return;
    }

    for (size_t i = num; i > 1; --i)
    {
        for (size_t j = 0; j < i - 1; ++j)
        {
            char* element_j = base_bytes + (j * size);
            char* element_j1 = base_bytes + ((j + 1) * size);

            if (compar(element_j, element_j1) > 0)
            {
                memcpy(tmp, element_j1, size);
                memcpy(element_j1, element_j, size);
                memcpy(element_j, tmp, size);
            }
        }
    }

    free(tmp);
}