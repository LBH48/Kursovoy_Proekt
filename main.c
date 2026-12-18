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

/* В argv[1] можно передать имя файла или ключ запуска.
   Возвращает 0 при успешной работе, при ошибке — ненулевой код. */
int main(int argc, char *argv[])
{
    struct settings options = {"measurements.txt", DEFAULT_UCL, X_MIN, X_MAX, SKIP, SUMMARY};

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
        if (strcmp(argv[1], "--menu") == 0)
            return run_menu(&options);

        return run_source(argv[1], &options);
    }

    /* При запуске с перенаправлением вместо команд поступают температуры. */
#if defined(_WIN32)
    if (!_isatty(_fileno(stdin)))
        return run_source("-", &options);
#elif defined(__unix__) || defined(__APPLE__)
    if (!isatty(STDIN_FILENO))
        return run_source("-", &options);
#endif
    return run_menu(&options);
}
