#ifndef MONITOR_H
#define MONITOR_H

#include <stdio.h>

#define X_MIN 10.0
#define X_MAX 70.0
#define UCL 64.32
#define INPUT_SIZE 1024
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
/* Определяет состояние по результату сравнения с UCL. */
enum process_state get_state(int exceeded);

#endif
