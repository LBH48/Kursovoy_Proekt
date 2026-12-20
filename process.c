#include <math.h>
#include "process.h"
#include "io.h"

/* Границы участков формулы не меняются при настройке диапазона ввода. */
double compute_q(double x) {
    double d;

    if (x < NORMAL_LOW)
        return 3 * (x - NORMAL_LOW) + 10;

    if (x <= NORMAL_HIGH)
        return 2 * sqrt(x - NORMAL_LOW) + 45;

    d = x - NORMAL_HIGH;
    return d * d / 4 + 55;
}

/* При равенстве с верхней границей превышения нет. */
enum process_state evaluate_state(double q, double ucl) {
    if (q > ucl)
        return ALARM;
    return NORMAL;
}

/* Каждую строку проверяем и выводим результат до чтения следующей. */
int process_measurements(FILE *file, struct settings options) {
    int number = 0, valid = 0, invalid = 0, alarms = 0;
    int correct;
    char newline[2];
    double x, q;
    enum process_state state;

    while (1) {
        /* Иначе %lf пропустит пустую строку и собьёт нумерацию. */
        if (fscanf(file, "%*[ \t\r]") == EOF)
            break;

        number++;
        if (fscanf(file, "%1[\n]", newline) == 1)
            correct = 0;
        else {
            correct = fscanf(file, "%lf", &x) == 1;
            if (!finish_line(file))
                correct = 0;
        }

        if (ferror(file))
            break;

        if (!correct || !(x >= options.low && x <= options.high)) {
            fprintf(stderr, "Строка %d: нужно число от %.10g до %.10g °C.\n",
                    number, options.low, options.high);
            if (options.errors == STOP)
                return 1;
            invalid++;
            continue;
        }

        q = compute_q(x);
        state = evaluate_state(q, options.ucl);
        printf("%3d | X = %8.3f °C | Q = %9.4f | %s\n",
               number, x, q, state == ALARM ? "ALARM" : "NORMAL");

        valid++;
        if (state == ALARM)
            alarms++;
    }

    if (ferror(file)) {
        fprintf(stderr, "Ошибка чтения данных.\n");
        return 1;
    }
    if (valid == 0) {
        if (number == 0)
            fprintf(stderr, "Источник пуст.\n");
        else
            fprintf(stderr, "Нет корректных измерений.\n");
        return 1;
    }

    printf("Обработано: %d. Пропущено: %d.\n", valid, invalid);
    if (options.mode == SUMMARY)
        printf("NORMAL: %d. ALARM: %d. Доля превышений: %.2f %%.\n",
               valid - alarms, alarms, 100.0 * alarms / valid);
    return 0;
}
