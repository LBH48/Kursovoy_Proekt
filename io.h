#ifndef IO_H
#define IO_H

#include "process.h"

enum line_status { LINE_OK, LINE_INVALID, LINE_END, LINE_IO_ERROR };

/** Читает строку целиком и убирает символы перевода строки.
 * @param stream Входной поток.
 * @param line Буфер для строки.
 * @param capacity Размер буфера в байтах, включая завершающий ноль.
 * @return LINE_OK, LINE_END, LINE_INVALID или LINE_IO_ERROR.
 */
enum line_status read_line(FILE *stream, char *line, size_t capacity);

/** Проверяет, что строка содержит ровно одно конечное число.
 * @param input Строка с возможными пробелами по краям.
 * @param value Адрес для записи результата при успешном чтении.
 * @return 1 при успехе, 0 при ошибке формата или переполнении.
 */
int parse_number(const char *input, double *value);

/** Открывает источник, запускает контроль и закрывает обычный файл.
 * @param path Путь к файлу или знак минуса для стандартного ввода.
 * @param options Параметры обработки.
 * @return Код завершения обработки или EXIT_FAILURE при ошибке файла.
 */
int run_source(const char *path, const struct settings *options);

#endif
