/* Любых Егор, бИЦТ-261. Вариант 25. */
#ifndef STATS_H
#define STATS_H

/* Статистика по первым двадцати рассчитанным значениям Q. */
#define SAMPLE_SIZE 20

/* Возвращает среднее арифметическое элементов выборки. */
double mean(const double values[]);

/* Сортирует выборку по возрастанию и возвращает её медиану. */
double median(double values[]);

#endif
