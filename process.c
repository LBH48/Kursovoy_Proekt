/* Любых Егор, бИЦТ-261. Вариант 25. */
/* Расчёт Q, контроль границы и подведение итогов. */
#include <math.h>
#include "process.h"
#include "io.h"
#include "stats.h"

/* Итоги одной серии. Среднее и медиана нужны только для полной выборки. */
struct totals {
	int valid;         /* Принятые измерения */
	int invalid;       /* Пропущенные строки */
	int alarms;        /* Превышения UCL */
	double average;    /* Среднее Q */
	double middle;     /* Медиана Q */
};

static void print_summary(FILE *out, struct totals total, enum control_mode mode);

/* Возвращает Q по температуре x. Коэффициенты заданы формулой варианта 25. */
double compute_q(double x) {
	double d;

	if (x < NORMAL_LOW)
		return 3 * (x - NORMAL_LOW) + 10;

	if (x <= NORMAL_HIGH)
		return 2 * sqrt(x - NORMAL_LOW) + 45;

	d = x - NORMAL_HIGH;
	return d * d / 4 + 55;
}

/* Сравнивает q с ucl до округления. При равенстве возвращает NORMAL. */
enum process_state evaluate_state(double q, double ucl) {
	if (q > ucl)
		return ALARM;
	return NORMAL;
}

/* Проверяет измерения из file с настройками options и пишет результаты в report.
 * Возвращает 0 при успешной обработке, 1 при ошибке или отсутствии данных. */
int process_measurements(FILE *file, FILE *report, struct settings options) {
	struct totals total = {0};
	double sample[SAMPLE_SIZE];  /* Только первые значения Q */
	double x, q;
	int number = 0;              /* Номер входной строки */
	int status;
	enum process_state state;
	const char *label;

	while (total.valid < SERIES_SIZE) {
		status = read_measurement(file, options.low, options.high, &x);
		if (status == EOF)
			break;

		number++;
		if (status == 0) {
			fprintf(stderr, "Строка %d: нужно число от %.10g до %.10g °C.\n",
					number, options.low, options.high);
			if (options.errors == STOP)
				return 1;
			total.invalid++;
			continue;
		}

		q = compute_q(x);
		state = evaluate_state(q, options.ucl);
		label = state == ALARM ? "ALARM" : "NORMAL";
		printf("%3d | X = %8.3f °C | Q = %9.4f | %s\n", number, x, q, label);
		fprintf(report, "%3d | X = %8.3f °C | Q = %9.4f | %s\n", number, x, q, label);

		/* До увеличения счётчика valid равен индексу следующей ячейки. */
		if (options.mode == SUMMARY && total.valid < SAMPLE_SIZE)
			sample[total.valid] = q;

		total.valid++;
		if (state == ALARM)
			total.alarms++;
	}

	if (ferror(file)) {
		fprintf(stderr, "Ошибка чтения данных.\n");
		return 1;
	}
	if (total.valid == 0) {
		if (number == 0)
			fprintf(stderr, "Источник пуст.\n");
		else
			fprintf(stderr, "Нет корректных измерений.\n");
		return 1;
	}

	if (options.mode == SUMMARY && total.valid >= SAMPLE_SIZE) {
		total.average = mean(sample);
		total.middle = median(sample);
	}

	print_summary(stdout, total, options.mode);
	print_summary(report, total, options.mode);
	return 0;
}

/* Выводит итоги total в поток out. Состав отчёта определяется режимом mode. */
static void print_summary(FILE *out, struct totals total, enum control_mode mode) {
	fprintf(out, "Обработано: %d. Пропущено: %d.\n", total.valid, total.invalid);
	if (mode == CONTROL)
		return;

	fprintf(out, "NORMAL: %d. ALARM: %d. Доля превышений: %.2f %%.\n",
			total.valid - total.alarms, total.alarms, 100.0 * total.alarms / total.valid);

	if (total.valid < SAMPLE_SIZE) {
		fprintf(out, "Для среднего и медианы нужно %d значений Q, получено %d.\n",
				SAMPLE_SIZE, total.valid);
		return;
	}

	fprintf(out, "Первые %d значений Q:\n", SAMPLE_SIZE);
	fprintf(out, "Среднее арифметическое: %.4f\n", total.average);
	fprintf(out, "Медиана: %.4f\n", total.middle);
}
