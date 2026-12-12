/* Структура для збереження даних, зчитаних із вхідного текстового файлу. */
typedef struct
{
    double x_start;
    double x_end;
    int points;
    double step;
    char group[40];
    char student[100];
} LabData;

/**
 * @brief Обчислює значення математичної функції для 9 варіанта.
 * @param x Значення аргументу функції.
 * @return Значення функції f(x).
 */
double math_function(double x);

/**
 * @brief Зчитує початкові дані з текстового файлу.
 * @param filename Назва вхідного файлу.
 * @param data Адреса структури для збереження зчитаних даних.
 * @return 1, якщо дані успішно зчитані; 0, якщо сталася помилка.
 */
int read_input_file(const char *filename, LabData *data);

/**
 * @brief Перевіряє правильність початкових даних і узгодженість кроку з кількістю точок.
 * @param data Адреса структури з початковими даними.
 * @return 1, якщо дані коректні; 0, якщо знайдено помилку.
 */
int validate_input(const LabData *data);

/**
 * @brief Створює текстовий файл із таблицею значень функції та даними студента.
 * @param filename Назва вихідного текстового файлу.
 * @param data Адреса структури з початковими даними.
 * @return 1, якщо файл успішно записано; 0, якщо сталася помилка.
 */
int create_text_output(const char *filename, const LabData *data);

/**
 * @brief Створює бінарний файл із кількістю рядків і парами значень x та f(x).
 * @param filename Назва бінарного файлу.
 * @param data Адреса структури з початковими даними.
 * @return 1, якщо файл успішно записано; 0, якщо сталася помилка.
 */
int create_binary_output(const char *filename, const LabData *data);

/**
 * @brief Зчитує з бінарного файлу кількість рядків таблиці.
 * @param filename Назва бінарного файлу.
 * @return Кількість рядків або 0 у разі помилки.
 */
int read_binary_count(const char *filename);

/**
 * @brief Виділяє динамічну пам'ять і зчитує пари x та f(x) з бінарного файлу.
 * @param filename Назва бінарного файлу.
 * @param expected_rows Очікувана кількість рядків таблиці.
 * @return Вказівник на масив із 2 * expected_rows значень або NULL у разі помилки.
 */
double *read_binary_table(const char *filename, int expected_rows);

/**
 * @brief Виводить таблицю значень, зчитаних із бінарного файлу.
 * @param table Динамічний масив, у якому послідовно зберігаються x та f(x).
 * @param rows Кількість рядків таблиці.
 */
void print_table(const double *table, int rows);

