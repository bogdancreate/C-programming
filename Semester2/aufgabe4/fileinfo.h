#ifndef FILEINFO_H
#define FILEINFO_H

#define _POSIX_C_SOURCE 200809L

#include <limits.h>     // Für NAME_MAX
#include <sys/types.h>  // Für off_t 

typedef enum filetype
{
    filetype_regular,
    filetype_directory,
    filetype_other
} filetype;


typedef struct fileinfo
{
    struct fileinfo *next;         // Zeiger auf das nächste Element in der Liste
    char name[NAME_MAX + 1];       // Reiner Dateinameohne Pfad
    filetype type;
    union
    {
        off_t size;                // Wenn reguläre Datei
        struct fileinfo *list;     // Wenn Verzeichnis
    };
} fileinfo;

// Prototypen der Hauptfunktionen
fileinfo *fileinfo_create(const char *name);
void fileinfo_print(const fileinfo *info);
void fileinfo_destroy(fileinfo *info);

#endif 
