/* Любых Егор, бИЦТ-261. Вариант 25. */
/* Запуск контроля из меню или командной строки. */
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include "io.h"
#include "menu.h"

/* argc и argv задают способ запуска. Возвращает код завершения программы. */
int main(int argc, char *argv[]) {
	struct settings options = {
		.ucl = DEFAULT_UCL,
		.low = X_MIN,
		.high = X_MAX,
		.errors = SKIP,
		.mode = SUMMARY
	};

	setlocale(LC_CTYPE, "");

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
