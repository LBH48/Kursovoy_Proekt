#if defined(__unix__) || defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#elif defined(_WIN32)
#include <io.h>
#endif

#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "io.h"

/** Выбирает диалог или однократную обработку потока.
 * @param argc Число аргументов с именем программы.
 * @param argv Имя программы и необязательный путь или ключ.
 * @return Ноль при успехе, ненулевой код при ошибке.
 */
int main(int argc, char *argv[])
{
    struct settings options = {"measurements.txt", DEFAULT_UCL, X_MIN, X_MAX, SKIP, SUMMARY};
    int interactive = 1;

    puts("Контроль температуры сырья: расчёт Q и проверка верхней границы.");
    if (argc > 2)
    {
        fputs("Укажите один файл или ключ --help.\n", stderr);
        return EXIT_FAILURE;
    }
    if (argc == 2)
    {
        if (strcmp(argv[1], "--help") == 0)
        {
            print_help();
            return EXIT_SUCCESS;
        }
        if (strcmp(argv[1], "--menu") != 0)
            return run_source(argv[1], &options);
    }
    else
    {
        /* В C99 нет стандартной проверки, подключён ли терминал. */
#if defined(_WIN32)
        interactive = _isatty(_fileno(stdin));
#elif defined(__unix__) || defined(__APPLE__)
        interactive = isatty(STDIN_FILENO);
#endif
    }

    if (!interactive)
        return run_source("-", &options);
    return run_menu(&options);
}
