#include <string.h>
#include "io.h"

/* Лишнее в строке пропускаем целиком, чтобы оно не стало следующим вводом. */
int finish_line(FILE *file) {
    char next;

    fscanf(file, "%*[ \t\r]");
    if (fscanf(file, "%c", &next) == EOF || next == '\n')
        return !ferror(file);

    fscanf(file, "%*[^\n]");
    fscanf(file, "%*1[\n]");
    return 0;
}

/* Стандартный ввод уже открыт. Для файла проверяем результат fopen. */
FILE *open_source(const char *path) {
    FILE *file;

    if (strcmp(path, "-") == 0)
        return stdin;

    file = fopen(path, "r");
    if (file == NULL)
        fprintf(stderr, "Не удалось открыть файл «%s».\n", path);

    return file;
}

/* После обработки закрываем только тот файл, который открыли сами. */
int run_source(const char *path, struct settings options) {
    FILE *file;
    int result;

    file = open_source(path);
    if (file == NULL)
        return 1;

    printf("Источник: %s   UCL = %.10g   X от %.10g до %.10g °C\n",
           file == stdin ? "stdin" : path, options.ucl, options.low, options.high);
    result = process_measurements(file, options);
    if (file == stdin)
        clearerr(stdin);
    else if (fclose(file) != 0) {
        fprintf(stderr, "Ошибка закрытия файла.\n");
        return 1;
    }

    return result;
}
