#ifndef IO_H
#define IO_H

#include "process.h"

enum line_status { LINE_OK, LINE_INVALID, LINE_END, LINE_IO_ERROR };

/* Читает из stream строку в буфер line размером capacity байт.
   По результату отличаем готовую строку от конца файла и ошибки. */
enum line_status read_line(FILE *stream, char *line, size_t capacity);

/* Если в строке input одно число, записывает его по адресу value
   и возвращает 1. При ошибке возвращает 0. */
int parse_number(const char *input, double *value);

/* Обрабатывает файл path или стандартный ввод при path = "-".
   Использует настройки options и возвращает код завершения обработки. */
int run_source(const char *path, const struct settings *options);

#endif
