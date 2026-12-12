#include <stdio.h>
#include <stdlib.h>
#include "funcs.h"

/*
Математичний рівень:
Побудова таблиці значень функції 9 варіанта на заданому проміжку,
запис результатів у текстовий і бінарний файли та повторне
зчитування пар значень x та f(x) з бінарного файлу.

Алгоритмічний рівень:
1. Зчитати початкові дані з input.txt.
2. Перевірити правильність початкових даних.
3. Створити текстовий файл із таблицею та даними студента.
4. Створити бінарний файл із кількістю точок і парами x та f(x).
5. Зчитати кількість рядків із бінарного файлу.
6. Виділити динамічну пам'ять для 2N значень типу double.
7. Зчитати дані з бінарного файлу та вивести таблицю на екран.
8. Звільнити виділену динамічну пам'ять.

Програмний рівень:
Головна функція типу int використовує локальні змінні та структуру LabData.
Викликаються функції читання, перевірки, запису та зчитування файлів,
а також функція виведення таблиці. Після завершення роботи програми
динамічна пам'ять звільняється за допомогою free().
*/
int main(void)
{
    LabData data;
    int rows;
    double *table;
    const char input_file[] = "input.txt";
    const char text_file[] = "results.txt";
    const char binary_file[] = "table.bin";

    printf("LABORATORY WORK 5 - FILE OPERATIONS\n");
    printf("Variant 9\n\n");

    /* Зчитування та перевірка початкових даних. */
    if (!read_input_file(input_file, &data))
    {
        return 1;
    }

    if (!validate_input(&data))
    {
        return 1;
    }

    printf("Input data loaded successfully.\n");
    printf("X1 = %.6lf\n", data.x_start);
    printf("X2 = %.6lf\n", data.x_end);
    printf("N = %d\n", data.points);
    printf("Delta = %.6lf\n", data.step);
    printf("Group = %s\n", data.group);
    printf("Student = %s\n", data.student);

    /* Створення текстового файлу з результатами. */
    if (!create_text_output(text_file, &data))
    {
        return 1;
    }
    printf("\nText file %s has been created.\n", text_file);

    /* Створення бінарного файлу з кількістю точок та парами x, f(x). */
    if (!create_binary_output(binary_file, &data))
    {
        return 1;
    }
    printf("Binary file %s has been created.\n", binary_file);

    /* Зчитування кількості рядків і таблиці з бінарного файлу. */
    rows = read_binary_count(binary_file);
    if (rows == 0)
    {
        return 1;
    }

    table = read_binary_table(binary_file, rows);
    if (table == NULL)
    {
        return 1;
    }

    print_table(table, rows);

    /* Звільнення динамічної пам'яті після завершення роботи з масивом. */
    free(table);
    table = NULL;

    printf("\nDynamic memory has been released.\n");
    printf("Program finished successfully.\n");

    return 0;
}
