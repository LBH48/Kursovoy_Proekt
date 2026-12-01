#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MEASUREMENT_COUNT 50
#define X_MIN 10.0
#define X_MAX 70.0
#define UCL 64.32
#define INPUT_SIZE 128

/* Читает температуру из строки. Возвращает 1 при успехе и 0 при ошибке. */
int read_temperature(const char *input, double *temperature);

/* Вычисляет Q для температуры из допустимого диапазона [X_MIN, X_MAX]. */
double compute_q(double temperature);

/* Возвращает 1 при превышении UCL и 0 в остальных случаях. */
int check_control(double q_value);

int main(void)
{
    char input[INPUT_SIZE];
    double temperature;
    double q_value;
    int measurement;
    int extra_char;
    int state;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    puts("Программа мониторинга температуры сырья.");
    printf("Вычисляет Q(X) и сравнивает его с верхней границей UCL = %.2f.\n", UCL);
    printf("Введите %d измерений. Для дробной части используйте точку.\n\n",
           MEASUREMENT_COUNT);

    for (measurement = 1; measurement <= MEASUREMENT_COUNT;)
    {
        printf("Измерение %d из %d. Введите температуру от %.0f до %.0f °C: ",
               measurement, MEASUREMENT_COUNT, X_MIN, X_MAX);
        fflush(stdout);

        if (fgets(input, sizeof input, stdin) == NULL)
        {
            fputs("\nВвод прерван до завершения всех измерений.\n", stderr);
            return EXIT_FAILURE;
        }

        if (strchr(input, '\n') == NULL && !feof(stdin))
        {
            do
            {
                extra_char = getchar();
            } while (extra_char != '\n' && extra_char != EOF);

            puts("Слишком длинная строка. Повторите ввод.");
            continue;
        }

        if (!read_temperature(input, &temperature))
        {
            puts("Ошибка ввода. Введите одно число из указанного диапазона.");
            continue;
        }

        q_value = compute_q(temperature);
        state = check_control(q_value);

        printf("Q = %.2f. %s\n", q_value,
               state ? "Превышение UCL" : "Верхняя граница не превышена");
        measurement++;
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
