#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

#define X_MIN 10.0
#define X_MAX 70.0
#define DEFAULT_UCL 64.32
#define INPUT_SIZE 1024
#define NORMAL_LOW 25.0
#define NORMAL_HIGH 45.0

enum process_state { NORMAL, ALARM };
enum error_mode { SKIP, STOP };
enum control_mode { CONTROL, SUMMARY };

struct settings
{
    char path[INPUT_SIZE];
    double ucl, low, high;
    enum error_mode errors;
    enum control_mode mode;
};

/** Вычисляет показатель по одному из трёх участков формулы.
 * @param temperature Проверенная температура сырья в градусах Цельсия.
 * @return Значение Q без округления.
 */
double compute_q(double temperature);

/** Сравнивает показатель с верхней контрольной границей.
 * @param q_value Текущее значение Q.
 * @param ucl Граница, заданная в меню.
 * @return ALARM при превышении, иначе NORMAL.
 */
enum process_state evaluate_state(double q_value, double ucl);

/** Читает и проверяет измерения по одному до конца потока или ошибки.
 * @param file Открытый поток измерений.
 * @param options Диапазон, UCL и режимы текущего запуска.
 * @return EXIT_SUCCESS при наличии обработанных данных, EXIT_FAILURE при сбое.
 */
int process_measurements(FILE *file, const struct settings *options);

#endif
