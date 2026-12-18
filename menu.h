#ifndef MENU_H
#define MENU_H

#include "process.h"

/** Показывает способы запуска, формат данных и правило контроля.
 */
void print_help(void);

/** Повторяет меню до выбора выхода или завершения ввода.
 * @param options Текущие параметры, которые можно менять между запусками.
 * @return Код последней обработки или EXIT_FAILURE при ошибке чтения меню.
 */
int run_menu(struct settings *options);

/** Применяет настройки только после проверки всех новых чисел.
 * @param options Настройки для обновления.
 * @param change_ucl Ненулевое значение выбирает UCL, ноль выбирает диапазон X.
 */
void change_limits(struct settings *options, int change_ucl);

#endif
