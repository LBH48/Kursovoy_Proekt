#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define X_MIN 10.0
#define X_MAX 70.0
#define UCL 64.32
#define INPUT_SIZE 1024
#define DEFAULT_FILENAME "measurements.txt"

enum process_state { NORMAL, ALARM };

enum line_status
{
    LINE_OK,
    LINE_INVALID,
    LINE_END,
    LINE_IO_ERROR
};

/* Читает одну строку целиком и возвращает состояние чтения. */
enum line_status read_line(FILE *stream, char *line, size_t capacity);

/* Читает температуру из строки. Возвращает 1 при успехе и 0 при ошибке. */
int read_temperature(const char *input, double *temperature);

/* Вычисляет Q для температуры из допустимого диапазона [X_MIN, X_MAX]. */
double compute_q(double temperature);

/* Возвращает 1 при превышении UCL и 0 в остальных случаях. */
int check_control(double q_value);
enum process_state get_state(int exceeded);

/* Обрабатывает открытый файл и возвращает код завершения программы. */
int process_measurements(FILE *file, int stop_on_error);

int main(void)
{
    char filename[INPUT_SIZE];
    char mode[INPUT_SIZE];
    const char *path;
    FILE *file;
    int result;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(GetACP());
#endif

    puts("Программа мониторинга температуры сырья.");
    printf("Верхняя контрольная граница UCL = %.2f.\n", UCL);
    printf("Путь к файлу (Enter — %s): ", DEFAULT_FILENAME);
    fflush(stdout);

    if (read_line(stdin, filename, sizeof filename) != LINE_OK)
    {
        fputs("Не удалось прочитать путь к файлу.\n", stderr);
        return EXIT_FAILURE;
    }
    path = filename[0] == '\0' ? DEFAULT_FILENAME : filename;

    puts("1 — пропускать ошибочные строки (по умолчанию).");
    puts("2 — остановиться на первой ошибочной строке.");
    printf("Режим обработки: ");
    fflush(stdout);

    if (read_line(stdin, mode, sizeof mode) != LINE_OK ||
        (mode[0] != '\0' && strcmp(mode, "1") != 0 && strcmp(mode, "2") != 0))
    {
        fputs("Неизвестный режим. Введите 1 или 2.\n", stderr);
        return EXIT_FAILURE;
    }

    file = fopen(path, "rb");
    if (file == NULL)
    {
        fprintf(stderr, "Не удалось открыть файл «%s». Проверьте путь и доступ.\n", path);
        return EXIT_FAILURE;
    }

    result = process_measurements(file, strcmp(mode, "2") == 0);
    if (fclose(file) != 0)
    {
        fputs("Ошибка при закрытии файла.\n", stderr);
        return EXIT_FAILURE;
    }
    return result;
}

enum line_status read_line(FILE *stream, char *line, size_t capacity)
{
    size_t length = 0;
    int character;
    int invalid = 0;

    while ((character = fgetc(stream)) != EOF && character != '\n')
    {
        if (character == '\0' || length == capacity - 1)
        {
            invalid = 1;
        }
        else
        {
            line[length++] = (char)character;
        }
    }

    if (ferror(stream))
    {
        return LINE_IO_ERROR;
    }
    if (character == EOF && length == 0 && !invalid)
    {
        return LINE_END;
    }
    if (length > 0 && line[length - 1] == '\r')
    {
        length--;
    }

    line[length] = '\0';
    return invalid ? LINE_INVALID : LINE_OK;
}

int process_measurements(FILE *file, int stop_on_error)
{
    char line[INPUT_SIZE];
    const char *record;
    enum line_status status;
    size_t line_number = 0;
    size_t valid_count = 0;
    size_t invalid_count = 0;
    double temperature;
    double q_value;
    enum process_state state;

    while ((status = read_line(file, line, sizeof line)) != LINE_END)
    {
        if (status == LINE_IO_ERROR)
        {
            fputs("Ошибка чтения файла.\n", stderr);
            return EXIT_FAILURE;
        }

        record = line;
        if (status == LINE_OK && line_number == 0 && strncmp(line, "\xEF\xBB\xBF", 3) == 0)
        {
            record += 3;
            if (*record == '\0' && feof(file))
            {
                break;
            }
        }

        line_number++;
        if (status == LINE_INVALID || !read_temperature(record, &temperature))
        {
            fprintf(stderr, "Строка %zu: ожидается одно число от %.0f до %.0f °C.\n",
                    line_number, X_MIN, X_MAX);
            if (stop_on_error)
            {
                return EXIT_FAILURE;
            }
            invalid_count++;
            continue;
        }

        q_value = compute_q(temperature);
        state = get_state(check_control(q_value));
        printf("Строка %zu | X = %.2f °C | Q = %.2f | %s\n", line_number,
               temperature, q_value,
               state == ALARM ? "ALARM: превышение UCL" : "NORMAL: граница не превышена");
        valid_count++;
    }

    if (line_number == 0)
    {
        fputs("Входной файл пуст.\n", stderr);
        return EXIT_FAILURE;
    }

    printf("Конец файла. Обработано: %zu. Пропущено: %zu.\n", valid_count, invalid_count);
    if (valid_count == 0)
    {
        fputs("В файле нет корректных измерений.\n", stderr);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

int read_temperature(const char *input, double *temperature)
{
    char *end;
    double value;

    value = strtod(input, &end);
    if (end == input || !(value >= X_MIN && value <= X_MAX))
    {
        return 0;
    }

    while (isspace((unsigned char)*end))
    {
        end++;
    }

    if (*end != '\0')
    {
        return 0;
    }

    *temperature = value;
    return 1;
}

double compute_q(double temperature)
{
    if (temperature < 25.0)
    {
        return 3.0 * (temperature - 25.0) + 10.0;
    }

    if (temperature <= 45.0)
    {
        return 2.0 * sqrt(temperature - 25.0) + 45.0;
    }

    return (temperature - 45.0) * (temperature - 45.0) / 4.0 + 55.0;
}

int check_control(double q_value)
{
    return q_value > UCL;
}

enum process_state get_state(int exceeded)
{
    return exceeded ? ALARM : NORMAL;
}
