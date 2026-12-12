#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "funcs.h"

/*
Математичний рівень:
Обчислення значення функції 9 варіанта:
f(x) = 4 * (x / 10 - 2)^3 - 15*x + 12.

Алгоритмічний рівень:
Отримати аргумент x, підставити його у формулу функції
та повернути обчислене значення.

Програмний рівень:
Функція типу double приймає параметр x типу double.
Функція pow() з бібліотеки math.h використовується
для піднесення виразу до третього степеня.
Оператор return повертає результат обчислення.
*/
double math_function(double x)
{
    return 4.0 * pow(x / 10.0 - 2.0, 3.0) - 15.0 * x + 12.0;
}

/*
Математичний рівень:
Отримання набору початкових даних для побудови таблиці функції:
початкового та кінцевого значень аргументу, кількості точок,
кроку зміни аргументу, шифру групи та імені з прізвищем студента.

Алгоритмічний рівень:
Відкрити текстовий файл у режимі читання, послідовно зчитати
числові та текстові дані, перевірити успішність зчитування
і закрити файл.

Програмний рівень:
Функція типу int приймає назву файлу та вказівник на структуру LabData.
Для відкриття файлу використовується fopen(), для зчитування — fscanf(),
для закриття — fclose(). Повертає 1 у разі успіху та 0 у разі помилки.
*/
int read_input_file(const char *filename, LabData *data)
{
    FILE *file;
    int scanned;

    file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Error: cannot open input file %s.\n", filename);
        return 0;
    }

    scanned = fscanf(file, "%lf%lf%d%lf%39s", 
                     &data->x_start, &data->x_end,
                     &data->points, &data->step, data->group);

    if (scanned != 5)
    {
        printf("Error: incorrect numeric data or group code in input file.\n");
        fclose(file);
        return 0;
    }

    if (fscanf(file, " %99[^\r\n]", data->student) != 1)
    {
        printf("Error: student name is missing in input file.\n");
        fclose(file);
        return 0;
    }

    /* Видаляємо символ нового рядка наприкінці імені, якщо він є. */
    data->student[strcspn(data->student, "\r\n")] = '\0';

    fclose(file);
    return 1;
}

/*
Математичний рівень:
Перевірка умов побудови таблиці на заданому проміжку.
Кількість точок має бути не меншою за дві, крок — додатним,
а остання точка X1 + (N - 1) * delta має збігатися з X2.

Алгоритмічний рівень:
Перевірити межі проміжку, кількість точок і крок.
Обчислити очікуване останнє значення аргументу та порівняти
його з кінцевим значенням X2 з урахуванням малої похибки.

Програмний рівень:
Функція типу int приймає вказівник на константну структуру LabData.
Використовуються умовні оператори if, математична функція fabs()
та оператор return для повернення результату перевірки.
*/
int validate_input(const LabData *data)
{
    double calculated_end;
    double tolerance;

    if (data->points < 2)
    {
        printf("Error: number of points must be at least 2.\n");
        return 0;
    }

    if (data->step <= 0.0 || data->x_start >= data->x_end)
    {
        printf("Error: invalid interval or step.\n");
        return 0;
    }

    calculated_end = data->x_start + (data->points - 1) * data->step;
    tolerance = 1e-8 * fmax(1.0, fabs(data->x_end));

    if (fabs(calculated_end - data->x_end) > tolerance)
    {
        printf("Error: X2 must equal X1 + (N - 1) * delta.\n");
        printf("Calculated X2 = %.10lf\n", calculated_end);
        return 0;
    }

    if (data->group[0] == '\0' || data->student[0] == '\0')
    {
        printf("Error: group or student name is empty.\n");
        return 0;
    }

    return 1;
}

/*
Математичний рівень:
Формування текстової таблиці з парами значень x та f(x)
для всіх N точок заданого проміжку.

Алгоритмічний рівень:
Створити текстовий файл, записати заголовок таблиці,
послідовно обчислити x та f(x) для кожної точки,
записати результати, а наприкінці додати шифр групи
і прізвище та ім'я студента.

Програмний рівень:
Функція типу int приймає назву файлу та вказівник на константну структуру LabData.
Використовуються fopen() у режимі "w", fprintf(), fclose()
та цикл for. Повертається 1 у разі успішного запису або 0 у разі помилки.
*/
int create_text_output(const char *filename, const LabData *data)
{
    FILE *file;
    int i;
    double x;
    double fx;

    file = fopen(filename, "w");
    if (file == NULL)
    {
        printf("Error: cannot create text output file %s.\n", filename);
        return 0;
    }

    fprintf(file, "TABLE OF FUNCTION f(x)\n");
    fprintf(file, "Variant: 9\n");
    fprintf(file, "Point\tX\t\t f(x)\n");
    fprintf(file, "---------------------------------------------\n");

    for (i = 0; i < data->points; i++)
    {
        x = data->x_start + i * data->step;
        fx = math_function(x);
        fprintf(file, "%d\t%.10lf\t%.10lf\n", i + 1, x, fx);
    }

    fprintf(file, "\nGroup: %s\n", data->group);
    fprintf(file, "Student: %s\n", data->student);

    if (fclose(file) != 0)
    {
        printf("Error: cannot close text output file.\n");
        return 0;
    }

    return 1;
}

/*
Математичний рівень:
Збереження кількості точок N та послідовності пар чисел
(x, f(x)) для кожної точки таблиці у двійковому файлі.

Алгоритмічний рівень:
Відкрити бінарний файл для запису, записати кількість точок,
потім для кожної точки обчислити аргумент і значення функції
та послідовно записати обидва значення у файл.

Програмний рівень:
Функція типу int приймає назву файлу та вказівник на константну структуру LabData.
Для роботи з файлом використовуються fopen() у режимі "wb",
fwrite() та fclose(). Повертається 1 у разі успіху та 0 у разі помилки.
*/
int create_binary_output(const char *filename, const LabData *data)
{
    FILE *file;
    int i;
    double x;
    double fx;

    file = fopen(filename, "wb");
    if (file == NULL)
    {
        printf("Error: cannot create binary file %s.\n", filename);
        return 0;
    }

    if (fwrite(&data->points, sizeof(int), 1, file) != 1)
    {
        printf("Error: cannot write number of points.\n");
        fclose(file);
        return 0;
    }

    for (i = 0; i < data->points; i++)
    {
        x = data->x_start + i * data->step;
        fx = math_function(x);

        if (fwrite(&x, sizeof(double), 1, file) != 1 ||
            fwrite(&fx, sizeof(double), 1, file) != 1)
        {
            printf("Error: cannot write table data to binary file.\n");
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0)
    {
        printf("Error: cannot close binary file.\n");
        return 0;
    }

    return 1;
}

/*
Математичний рівень:
Отримання кількості рядків N, збереженої на початку бінарного файлу.

Алгоритмічний рівень:
Відкрити бінарний файл для читання, зчитати перше значення типу int,
закрити файл і повернути отриману кількість рядків.

Програмний рівень:
Функція типу int приймає назву файлу.
Використовуються FILE*, fopen() у режимі "rb", fread() та fclose().
У разі помилки повертається 0.
*/
int read_binary_count(const char *filename)
{
    FILE *file;
    int rows;

    file = fopen(filename, "rb");
    if (file == NULL)
    {
        printf("Error: cannot open binary file %s.\n", filename);
        return 0;
    }

    if (fread(&rows, sizeof(int), 1, file) != 1 || rows < 1)
    {
        printf("Error: cannot read number of rows from binary file.\n");
        fclose(file);
        return 0;
    }

    fclose(file);
    return rows;
}

/*
Математичний рівень:
Створення динамічного масиву з 2N елементів для збереження
послідовності пар значень x та f(x), прочитаних із бінарного файлу.

Алгоритмічний рівень:
Відкрити бінарний файл, перевірити кількість рядків,
виділити пам'ять для 2N значень типу double,
зчитати всі пари чисел у масив та закрити файл.

Програмний рівень:
Функція типу double* повертає адресу динамічного масиву.
Для виділення пам'яті використовується malloc(), для читання — fread(),
для перевірки та звільнення пам'яті — free(). У разі помилки повертається NULL.
*/
double *read_binary_table(const char *filename, int expected_rows)
{
    FILE *file;
    int rows;
    double *table;
    size_t values_count;

    if (expected_rows < 1)
    {
        return NULL;
    }

    file = fopen(filename, "rb");
    if (file == NULL)
    {
        printf("Error: cannot open binary file %s.\n", filename);
        return NULL;
    }

    if (fread(&rows, sizeof(int), 1, file) != 1 || rows != expected_rows)
    {
        printf("Error: binary file contains an unexpected number of rows.\n");
        fclose(file);
        return NULL;
    }

    values_count = (size_t)rows * 2;
    table = (double *)malloc(values_count * sizeof(double));

    if (table == NULL)
    {
        printf("Error: memory allocation failed.\n");
        fclose(file);
        return NULL;
    }

    if (fread(table, sizeof(double), values_count, file) != values_count)
    {
        printf("Error: cannot read all values from binary file.\n");
        free(table);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return table;
}

/*
Математичний рівень:
Відображення таблиці пар значень аргументу x та функції f(x).

Алгоритмічний рівень:
Послідовно перебрати всі N рядків динамічного масиву,
для кожного рядка вивести номер точки, аргумент та значення функції.

Програмний рівень:
Функція типу void приймає константний вказівник на масив double
та кількість рядків. Використовується цикл for і функція printf().
*/
void print_table(const double *table, int rows)
{
    int i;

    printf("\nTABLE READ FROM BINARY FILE\n");
    printf("------------------------------------------------\n");
    printf("| Point |         X         |       f(x)       |\n");
    printf("------------------------------------------------\n");

    for (i = 0; i < rows; i++)
    {
        printf("| %5d | %17.8lf | %16.8lf |\n",
               i + 1, table[2 * i], table[2 * i + 1]);
    }

    printf("------------------------------------------------\n");
}
