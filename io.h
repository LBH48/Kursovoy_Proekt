/* Любых Егор, бИЦТ-261. Вариант 25. */
#ifndef IO_H
#define IO_H

/* Ввод измерений и работа с файлами. */
#include "process.h"

#define DEFAULT_FILE "measurements.txt"
#define REPORT_FILE "results.txt"
#define LINE_SIZE 128

/* Дочитывает строку. Возвращает 1, если нет лишних символов, иначе 0. */
int line_is_clean(FILE *file);

/* Читает одну температуру. Результат равен 1, 0 при ошибке строки или EOF. */
int read_measurement(FILE *file, double low, double high, double *px);

/* Открывает файл или выбирает stdin для минуса. При ошибке возвращает NULL. */
FILE *open_source(const char *path);

/* Запускает обработку, закрывает файлы и возвращает код завершения. */
int run_source(const char *path, struct settings options);

#endif
