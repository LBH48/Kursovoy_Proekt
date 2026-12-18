#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "process.h"
#include "io.h"

double compute_q(double temperature)
{
    if (temperature < NORMAL_LOW)
    {
        return 3.0 * (temperature - NORMAL_LOW) + 10.0;
    }

    if (temperature <= NORMAL_HIGH)
    {
        return 2.0 * sqrt(temperature - NORMAL_LOW) + 45.0;
    }

    return (temperature - NORMAL_HIGH) * (temperature - NORMAL_HIGH) / 4.0 + 55.0;
}

enum process_state evaluate_state(double q_value, double ucl)
{
    return q_value > ucl ? ALARM : NORMAL;
}

int process_measurements(FILE *file, const struct settings *options)
{
    char line[INPUT_SIZE];
    const char *record;
    enum line_status status;
    size_t number = 0, valid = 0, invalid = 0, alarms = 0;
    double x, q;
    enum process_state state;

    while ((status = read_line(file, line, sizeof line)) != LINE_END)
    {
        if (status == LINE_IO_ERROR)
        {
            fputs("Ошибка чтения данных.\n", stderr);
            return EXIT_FAILURE;
        }
        record = line;
        if (number == 0 && strncmp(line, "\xEF\xBB\xBF", 3) == 0)
            record += 3;
        number++;
        if (status == LINE_INVALID || !parse_number(record, &x) ||
            x < options->low || x > options->high)
        {
            fprintf(stderr, "Строка %zu: нужно число от %.10g до %.10g °C.\n",
                    number, options->low, options->high);
            if (options->errors == STOP)
                return EXIT_FAILURE;
            invalid++;
            continue;
        }
        q = compute_q(x);
        state = evaluate_state(q, options->ucl);
        printf("%3zu | X = %8.3f °C | Q = %9.4f | %s\n",
               number, x, q, state == ALARM ? "ALARM" : "NORMAL");
        valid++;
        if (state == ALARM)
            alarms++;
    }
    if (valid == 0)
    {
        fputs(number == 0 ? "Источник пуст.\n" : "Нет корректных измерений.\n", stderr);
        return EXIT_FAILURE;
    }
    printf("Обработано: %zu. Пропущено: %zu.\n", valid, invalid);
    if (options->mode == SUMMARY)
        printf("NORMAL: %zu. ALARM: %zu. Доля превышений: %.2f %%.\n",
               valid - alarms, alarms, 100.0 * alarms / valid);
    return EXIT_SUCCESS;
}
