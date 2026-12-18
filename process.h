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

/* По температуре x в градусах Цельсия вычисляет показатель Q. */
double compute_q(double x);

/* Возвращает ALARM, если q больше границы ucl, иначе NORMAL. */
enum process_state evaluate_state(double q, double ucl);

/* Читает температуры из file с настройками options.
   Возвращает 0 при успешной обработке, при сбое или отсутствии данных — код ошибки. */
int process_measurements(FILE *file, const struct settings *options);

#endif
