/* Любых Егор, бИЦТ-261. Вариант 25. */
/* Чтение по одной строке и управление файлами серии. */
#include <string.h>
#include "io.h"

/* Проверяет остаток строки после scanf. Даже при ошибке доходит до конца строки. */
int line_is_clean(FILE *file) {
	int c;
	int clean = 1;

	while ((c = fgetc(file)) != EOF && c != '\n') {
		if (c != ' ' && c != '\t' && c != '\r')
			clean = 0;
	}

	return clean && !ferror(file);
}

/* Читает из file число в пределах [low, high] по адресу px.
 * Возвращает 1 при успехе, 0 для неверной строки, EOF в конце или при сбое. */
int read_measurement(FILE *file, double low, double high, double *px) {
	char line[LINE_SIZE];
	char extra;

	if (fgets(line, sizeof(line), file) == NULL)
		return EOF;

	/* Слишком длинная строка считается одной ошибкой. */
	if (strchr(line, '\n') == NULL && !feof(file)) {
		line_is_clean(file);
		return 0;
	}

	/* Если прочитан и extra, после числа остался лишний символ. */
	if (sscanf(line, "%lf %c", px, &extra) != 1)
		return 0;

	return *px >= low && *px <= high;
}

/* Для path, равного "-", возвращает stdin. При ошибке открытия возвращает NULL. */
FILE *open_source(const char *path) {
	FILE *file;

	if (strcmp(path, "-") == 0)
		return stdin;

	file = fopen(path, "r");
	if (file == NULL)
		fprintf(stderr, "Не удалось открыть файл «%s».\n", path);

	return file;
}

/* Печатает одинаковую строку настроек на экране и в отчёте. */
void print_header(FILE *out, const char *path, struct settings options) {
	fprintf(out, "Источник: %s   UCL = %.10g   X от %.10g до %.10g °C\n",
			path, options.ucl, options.low, options.high);
}

/* Проверяет запись и закрывает отчёт. Возвращает 1 при ошибке. */
int close_report(FILE *report) {
	int result = 0;

	if (fflush(report) != 0 || ferror(report)) {
		fprintf(stderr, "Ошибка записи в %s.\n", REPORT_FILE);
		result = 1;
	}
	if (fclose(report) != 0) {
		fprintf(stderr, "Ошибка закрытия %s.\n", REPORT_FILE);
		result = 1;
	}

	return result;
}

/* Обрабатывает источник path с настройками options и дописывает отчёт.
 * При ошибке закрытия входа сохраняет код обработки. Сбой записи даёт код 1. */
int run_source(const char *path, struct settings options) {
	FILE *file, *report;
	int result;

	if (strcmp(path, REPORT_FILE) == 0) {
		fprintf(stderr, "Для чтения выберите файл измерений, а не отчёт.\n");
		return 1;
	}

	file = open_source(path);
	if (file == NULL)
		return 1;

	report = fopen(REPORT_FILE, "a");
	if (report == NULL) {
		fprintf(stderr, "Не удалось открыть %s для записи.\n", REPORT_FILE);
		if (file != stdin)
			fclose(file);
		return 1;
	}

	if (file == stdin)
		path = "stdin";
	print_header(stdout, path, options);
	print_header(report, path, options);
	result = process_measurements(file, report, options);

	/* Сбрасываем признак конца ввода, чтобы снова читать команды меню. */
	if (file == stdin)
		clearerr(stdin);
	else if (fclose(file) != 0)
		fprintf(stderr, "Ошибка закрытия входного файла.\n");

	if (result != 0)
		fprintf(report, "Обработка не завершена.\n");

	if (close_report(report) != 0)
		return 1;
	return result;
}
