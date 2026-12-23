/* Любых Егор, бИЦТ-261. Вариант 25. */
#ifndef PROCESS_H
#define PROCESS_H

/* Модель реактора, параметры контроля и обработка серии. */
#include <stdio.h>

#define SERIES_SIZE 50
#define X_MIN 10.0
#define X_MAX 70.0
#define NORMAL_LOW 25.0
#define NORMAL_HIGH 45.0
#define DEFAULT_UCL 64.32

enum process_state { NORMAL, ALARM };
enum error_mode { SKIP, STOP };
enum control_mode { CONTROL, SUMMARY };

struct settings {
	double ucl;                /* Верхняя контрольная граница Q */
	double low;                /* Минимальная температура */
	double high;               /* Максимальная температура */
	enum error_mode errors;    /* Пропуск строки или остановка */
	enum control_mode mode;    /* Вывод с итогами или без них */
};

/* Итоги одной серии. Среднее и медиана нужны только для полной выборки. */
struct totals {
	int valid;         /* Принятые измерения */
	int invalid;       /* Пропущенные строки */
	int alarms;        /* Превышения UCL */
	double average;    /* Среднее Q */
	double middle;     /* Медиана Q */
};

/* Выводит итоги серии в выбранный поток с учётом режима. */
void print_summary(FILE *out, struct totals total, enum control_mode mode);

/* Вычисляет Q для температуры x в градусах Цельсия. */
double compute_q(double x);

/* Возвращает ALARM, если q превышает ucl, иначе NORMAL. */
enum process_state evaluate_state(double q, double ucl);

/* Проверяет данные из file с настройками options. Пишет на экран и в report.
   Возвращает 0 при успехе и 1 при ошибке или отсутствии данных. */
int process_measurements(FILE *file, FILE *report, struct settings options);

#endif
