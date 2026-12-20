#ifndef IO_H
#define IO_H

#include "process.h"

#define DEFAULT_FILE "measurements.txt"

/* Дочитывает строку из file. Возвращает 1, если за значением
   остались только пробелы или табуляция, иначе 0. */
int finish_line(FILE *file);

/* Открывает файл path или выбирает stdin для знака минуса.
   При ошибке открытия возвращает NULL. */
FILE *open_source(const char *path);

/* Запускает обработку источника path с настройками options.
   Возвращает результат обработки или 1 при ошибке файла. */
int run_source(const char *path, struct settings options);

#endif
