// Завдання № 12.1, варіант 26 (мова С)
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void CreateBIN(const char* fname);                               // формування файлу
void PrintBIN(const char* fname);                                // виведення файлу на екран
int  IsNotSinValue(const double x);                              // перевірка числа
void CopyNotSinValuesBIN(const char* fname, const char* gname);  // переписування чисел

int main()
{
    char fname[100]; // ім'я першого файлу
    printf("enter file name 1: "); scanf("%99s", fname);
    CreateBIN(fname);
    PrintBIN(fname);

    char gname[100]; // ім'я результуючого файлу (має відрізнятися від fname)
    printf("enter file name 2: "); scanf("%99s", gname);
    CopyNotSinValuesBIN(fname, gname);
    PrintBIN(gname);

    return 0;
}

// формування бінарного файлу дійсних чисел, введених з клавіатури
void CreateBIN(const char* fname)
{
    FILE* f;
    if ((f = fopen(fname, "wb")) == NULL)
    {
        printf("error: cannot create file %s\n", fname);
        return;
    }
    double x; // чергове число
    char ch;  // відповідь: чи продовжувати введення
    do
    {
        printf("enter number: "); scanf("%lf", &x);
        fwrite(&x, sizeof(x), 1, f);
        printf("continue? (y/n): "); scanf(" %c", &ch);
    } while (ch == 'y' || ch == 'Y');
    fclose(f);
}

// виведення вмісту бінарного файлу на екран
void PrintBIN(const char* fname)
{
    FILE* f;
    if ((f = fopen(fname, "rb")) == NULL)
    {
        printf("error: cannot open file %s\n", fname);
        return;
    }
    printf("\nfile \"%s\":\n", fname);
    double x;
    while (fread(&x, sizeof(x), 1, f) == 1)
        printf("%g\n", x);
    printf("\n");
    fclose(f);
}

// повертає 1, якщо x не може бути значенням sin x (не належить [-1; 1]), інакше 0
int IsNotSinValue(const double x)
{
    return x < -1 || x > 1;
}

// переписування у файл gname чисел, які не можуть бути значеннями sin x
void CopyNotSinValuesBIN(const char* fname, const char* gname)
{
    FILE* f;
    if ((f = fopen(fname, "rb")) == NULL)
    {
        printf("error: cannot open file %s\n", fname);
        return;
    }
    FILE* g;
    if ((g = fopen(gname, "wb")) == NULL)
    {
        printf("error: cannot create file %s\n", gname);
        fclose(f);
        return;
    }
    double x;
    while (fread(&x, sizeof(x), 1, f) == 1)
        if (IsNotSinValue(x))
            fwrite(&x, sizeof(x), 1, g);
    fclose(f);
    fclose(g);
}