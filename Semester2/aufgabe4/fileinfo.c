#include "fileinfo.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static fileinfo *list_directory(void);
static void print_regular(const char *name, off_t size);
static void print_directory(const char *path, const char *name, const fileinfo *list);
static void print_other(const char *name);


// 1. Erstellt die Struktur für eine Datei oder ein Verzeichnis
fileinfo *fileinfo_create(const char *name)
{
    if (strlen(name) > NAME_MAX)
    {
        errno = ENAMETOOLONG;
        return NULL;
    }

    // Dateiinformationen vom Betriebssystem abfragen 
    struct stat file_stats;
    if (lstat(name, &file_stats) == -1)
    {
        return NULL; // errno wird automatisch von lstat gesetzt
    }

    // Speicher für die neue Struktur
    fileinfo *new_node = malloc(sizeof * new_node);
    if (new_node == NULL)
    {
        return NULL;
    }

    new_node->next = NULL;
    strcpy(new_node->name, name);

    // Daten je nach Dateityp eintragen
    if (S_ISREG(file_stats.st_mode))
    {
        new_node->type = filetype_regular;
        new_node->size = file_stats.st_size;
    }
    else if (S_ISDIR(file_stats.st_mode))
    {
        new_node->type = filetype_directory;

        // In das Verzeichnis hineinspringen
        if (chdir(name) == -1)
        {
            free(new_node);
            return NULL;
        }

        // Alle Dateien innerhalb dieses Ordners lesen
        new_node->list = list_directory();

        // Wieder ein Verzeichnis nach oben zurückgehen
        if (chdir("..") == -1)
        {
        }
    }
    else
    {
        new_node->type = filetype_other;
    }

    return new_node;
}


// 2. Liest den Inhalt des aktuellen Verzeichnisses
static fileinfo *list_directory(void)
{
    DIR *dir_stream = opendir(".");
    if (dir_stream == NULL)
    {
        return NULL;
    }

    fileinfo *head = NULL;
    struct dirent *entry;

    // Dateien im Ordner nacheinander auslesen 
    while ((entry = readdir(dir_stream)) != NULL)
    {
        //  "." und ".." überspringen
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
        {
            continue;
        }

        // Struktur für die gefundene Datei 
        fileinfo *new_file = fileinfo_create(entry->d_name);
        if (new_file == NULL)
        {
            continue;
        }

        // Element am Ende der Liste anhängen 
        if (head == NULL)
        {
            head = new_file; //erste Element der Liste
        }
        else
        {
            fileinfo *current = head;
            while (current->next != NULL)
            {
                current = current->next; //Ende der Liste suchen
            }
            current->next = new_file; // Am Ende anhängen
        }
    }

    closedir(dir_stream);
    return head;
}

//3. Funktionen für Drucken

void fileinfo_print(const fileinfo *info)
{
    if (info == NULL) return;

    switch (info->type)
    {
    case filetype_regular:
        print_regular(info->name, info->size);
        break;
    case filetype_directory:
        print_directory("", info->name, info->list);
        break;
    case filetype_other:
        print_other(info->name);
        break;
    }
}

static void print_regular(const char *name, off_t size)
{
    printf("%s (regular, %lld Byte)\n", name, (long long)size);
}

static void print_other(const char *name)
{
    printf("%s (other)\n", name);
}

static void print_directory(const char *path, const char *name, const fileinfo *list)
{
    // Überschrift für den aktuellen Ordner ausgeben
    printf("%s%s:\n", path, name);

    // Schritt 1: Liste aller Dateien in diesem Ordner drucken
    for (const fileinfo *current = list; current != NULL; current = current->next)
    {
        switch (current->type)
        {
        case filetype_regular:
            print_regular(current->name, current->size);
            break;
        case filetype_directory:
            printf("%s (directory)\n", current->name);
            break;
        case filetype_other:
            print_other(current->name);
            break;
        }
    }

    // Schritt 2: Pfad für Unterordner erstellen und rekursiv hineingehen
    char sub_path[PATH_MAX];
    snprintf(sub_path, sizeof sub_path, "%s%s/", path, name);

    for (const fileinfo *current = list; current != NULL; current = current->next)
    {
        if (current->type == filetype_directory)
        {
            printf("\n");
            print_directory(sub_path, current->name, current->list);
        }
    }
}

//4. Speicherplatz freigebe
void fileinfo_destroy(fileinfo *info)
{
    if (info == NULL)
    {
        return;
    }

    /* Wenn es ein Ordner ist, zuerst rekursiv den Inhalt löschen */
    if (info->type == filetype_directory)
    {
        fileinfo *current = info->list;
        while (current != NULL)
        {
            fileinfo *next_node = current->next;
            fileinfo_destroy(current);
            current = next_node;
        }
    }

    free(info);
}
