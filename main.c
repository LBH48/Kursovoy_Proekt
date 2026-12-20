#include <stdio.h>
#include <string.h>
#include "io.h"
#include "menu.h"

int main(int argc, char *argv[]) {
    struct settings options = {DEFAULT_UCL, X_MIN, X_MAX, SKIP, SUMMARY};

    puts("Контроль температуры сырья: расчёт Q и проверка верхней границы.");

    if (argc > 2) {
        fprintf(stderr, "Укажите один файл или ключ --help.\n");
        return 1;
    }

    if (argc == 1 || strcmp(argv[1], "--menu") == 0)
        return run_menu(options);

    if (strcmp(argv[1], "--help") == 0) {
        print_help();
        return 0;
    }

    return run_source(argv[1], options);
}
