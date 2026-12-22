/* Любых Егор, бИЦТ-261. Вариант 25. */
/* Среднее арифметическое и медиана выборки варианта 25. */
#include "stats.h"

/* Возвращает сумму первых SAMPLE_SIZE значений Q, делённую на их число. */
double mean(const double values[]) {
	double sum = 0.0;
	int i;

	for (i = 0; i < SAMPLE_SIZE; i++)
		sum += values[i];

	return sum / SAMPLE_SIZE;
}

/* Сортирует values пузырьком. Для чётного размера берём два средних элемента. */
double median(double values[]) {
	int i, j;
	int middle = SAMPLE_SIZE / 2;
	double temp;

	for (i = 0; i < SAMPLE_SIZE - 1; i++) {
		for (j = 0; j < SAMPLE_SIZE - 1 - i; j++) {
			if (values[j] > values[j + 1]) {
				temp = values[j];
				values[j] = values[j + 1];
				values[j + 1] = temp;
			}
		}
	}

	return (values[middle - 1] + values[middle]) / 2.0;
}
