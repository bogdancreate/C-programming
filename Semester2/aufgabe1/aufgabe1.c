/*
 * aufgabe1.c
 */
#include <stdio.h>
#include <stdbool.h>
#include <stdalign.h>
int main(void)
{
    int zahl_int = 0;
    short int zahl_shortInt = 123;
    long int zahl_longInt = 123L;
    long long int zahl_longLongInt = 123LL;
    unsigned int u_int = 0xffffffffU;
    unsigned short int u_shortInt = 0xffffU;
    unsigned long int u_longInt = 0xFFFFFFFFUL;
    float zahl_float = 3.14F;
    double zahl_double = 3.14;
    long double zahl_longDouble = 3.14L;
    char zeichen = 'a';
    signed char byte_signed = -1;
    unsigned char byte_unsigned = 0xff;
    _Bool ja1 = 1;
    bool ja = true;
    const char *s = "Hallo";

    printf("%-18s | %-5s | %-5s | %-20s | %-18s | %s\n",
           "Adresse", "Size", "Align", "Typ", "Name", "Wert");

    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %d\n", (void *)&zahl_int, sizeof(zahl_int), alignof(int), "int", "zahl_int", zahl_int);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %hd\n", (void *)&zahl_shortInt, sizeof(zahl_shortInt), alignof(short int), "short int", "zahl_shortInt", zahl_shortInt);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %ld\n", (void *)&zahl_longInt, sizeof(zahl_longInt), alignof(long int), "long int", "zahl_longInt", zahl_longInt);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %lld\n", (void *)&zahl_longLongInt, sizeof(zahl_longLongInt), alignof(long long int), "long long int", "zahl_longLongInt", zahl_longLongInt);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %u\n", (void *)&u_int, sizeof(u_int), alignof(unsigned int), "unsigned int", "u_int", u_int);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %hu\n", (void *)&u_shortInt, sizeof(u_shortInt), alignof(unsigned short int), "unsigned short int", "u_shortInt", u_shortInt);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %lu\n", (void *)&u_longInt, sizeof(u_longInt), alignof(unsigned long int), "unsigned long int", "u_longInt", u_longInt);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %.2f\n", (void *)&zahl_float, sizeof(zahl_float), alignof(float), "float", "zahl_float", zahl_float);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %.2f\n", (void *)&zahl_double, sizeof(zahl_double), alignof(double), "double", "zahl_double", zahl_double);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %.2Lf\n", (void *)&zahl_longDouble, sizeof(zahl_longDouble), alignof(long double), "long double", "zahl_longDouble", zahl_longDouble);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %c\n", (void *)&zeichen, sizeof(zeichen), alignof(char), "char", "zeichen", zeichen);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %d\n", (void *)&byte_signed, sizeof(byte_signed), alignof(signed char), "signed char", "byte_signed", byte_signed);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %u\n", (void *)&byte_unsigned, sizeof(byte_unsigned), alignof(unsigned char), "unsigned char", "byte_unsigned", byte_unsigned);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %d\n", (void *)&ja1, sizeof(ja1), alignof(_Bool), "_Bool", "ja1", ja1);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %d\n", (void *)&ja, sizeof(ja), alignof(bool), "bool", "ja", ja);
    printf("%-18p | %-5zu | %-5zu | %-20s | %-18s | %s\n", (void *)&s, sizeof(s), alignof(char *), "const char*", "s", s);
    printf("------------------------------------------------------------------------------\n");

    if (sizeof(int) == 4 && sizeof(long int) == 4 && sizeof(char *) == 4)
    {
        printf("Datenmodell: ILP32\n");
    }
    else if (sizeof(int) == 4 && sizeof(long int) == 8 && sizeof(char *) == 8)
    {
        printf("Datenmodell: LP64\n");
    }
    else if (sizeof(int) == 4 && sizeof(long int) == 4 && sizeof(char *) == 8 && sizeof(long long int) == 8)
    {
        printf("Datenmodell: LLP64\n");
    }
    else
    {
        printf("Datenmodell: unbekannt\n");
    }
}
