#include "io.h"

#include <ctype.h>
#include <math.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

enum line_status read_line(FILE *stream, char *line, size_t capacity)
{
    size_t length = 0;
    int character;
    int invalid = 0;

    /* Даже длинную строку дочитываем до конца, чтобы не сбить нумерацию. */
    while ((character = fgetc(stream)) != EOF && character != '\n')
    {
        if (character == '\0' || length == capacity - 1)
            invalid = 1;
        else
            line[length++] = (char)character;
    }

    if (ferror(stream))
        return LINE_IO_ERROR;
    if (character == EOF && length == 0 && !invalid)
        return LINE_END;

    if (length > 0 && line[length - 1] == '\r')
        length--;
    line[length] = '\0';

    if (invalid)
        return LINE_INVALID;
    return LINE_OK;
}

int parse_number(const char *input, double *value)
{
    char *end;
    double number;

    /* strtod принимает и шестнадцатеричные числа, например 0x10. */
    if (strpbrk(input, "xX") != NULL)
        return 0;
    errno = 0;
    number = strtod(input, &end);
    if (end == input || errno == ERANGE || !isfinite(number))
        return 0;

    while (isspace((unsigned char)*end))
        end++;
    if (*end != '\0')
        return 0;

    *value = number;
    return 1;
}

int run_source(const char *path, const struct settings *options)
{
    FILE *source;
    int result;

    if (strcmp(path, "-") == 0)
        source = stdin;
    else
        source = fopen(path, "rb");

    if (source == NULL)
    {
        fprintf(stderr, "Не удалось открыть файл «%s».\n", path);
        return EXIT_FAILURE;
    }

    printf("Источник: %s   UCL = %.10g   X от %.10g до %.10g °C\n",
           source == stdin ? "stdin" : path, options->ucl, options->low, options->high);
    result = process_measurements(source, options);

    if (source == stdin)
        clearerr(stdin);
    else if (fclose(source) != 0)
    {
        fputs("Ошибка закрытия файла.\n", stderr);
        return EXIT_FAILURE;
    }
    return result;
}
