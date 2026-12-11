#include "monitor.h"

#include <stdlib.h>
#include <string.h>

#define DEFAULT_FILENAME "measurements.txt"

/* Читает измерения до конца потока. Возвращает код завершения обработки. */
static int process_measurements(FILE *file, int stop_on_error);

int main(void)
{
    char path[INPUT_SIZE] = DEFAULT_FILENAME;
    char input[INPUT_SIZE];
    FILE *source;
    enum line_status status;
    int stop_on_error = 0;
    int result = EXIT_SUCCESS;

    puts("Мониторинг температуры сырья: расчёт Q и проверка верхней границы UCL.");
    for (;;)
    {
        printf("\nИсточник: %s. Ошибки: %s. UCL = %.2f\n",
               path, stop_on_error ? "остановка" : "пропуск", UCL);
        puts("1 — Обработать измерения    2 — Сменить источник");
        puts("3 — Сменить режим ошибок    0 — Выход");
        status = read_line(stdin, input, sizeof input);
        if (status == LINE_END || (status == LINE_OK && strcmp(input, "0") == 0))
            return result;
        if (status == LINE_IO_ERROR)
        {
            fputs("Ошибка чтения меню.\n", stderr);
            return EXIT_FAILURE;
        }
        if (status != LINE_OK)
        {
            fputs("Ошибка ввода команды.\n", stderr);
            continue;
        }
        if (strcmp(input, "2") == 0)
        {
            puts("Введите путь к файлу или - для чтения из stdin. Enter оставляет источник.");
            status = read_line(stdin, input, sizeof input);
            if (status == LINE_OK && input[0] != '\0')
                strcpy(path, input);
            else if (status != LINE_OK)
                fputs("Источник не изменён.\n", stderr);
        }
        else if (strcmp(input, "3") == 0)
            stop_on_error = !stop_on_error;
        else if (strcmp(input, "1") == 0)
        {
            source = strcmp(path, "-") == 0 ? stdin : fopen(path, "rb");
            if (source == NULL)
            {
                fprintf(stderr, "Не удалось открыть файл «%s».\n", path);
                result = EXIT_FAILURE;
                continue;
            }
            if (source == stdin)
                puts("Введите по одному измерению в строке. Для завершения передайте EOF.");
            result = process_measurements(source, stop_on_error);
            if (source == stdin)
                return result;
            if (fclose(source) != 0)
            {
                fputs("Ошибка закрытия файла.\n", stderr);
                result = EXIT_FAILURE;
            }
        }
        else
            fputs("Неизвестный пункт меню.\n", stderr);
    }
}

static int process_measurements(FILE *file, int stop_on_error)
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
