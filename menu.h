/* Любых Егор, бИЦТ-261. Вариант 25. */
#ifndef MENU_H
#define MENU_H

/* Настройка контроля через меню. */
#include "process.h"

#define PATH_SIZE 256

/* Показывает способы запуска и правила ввода измерений. */
void print_help(void);

/* Показывает пункты меню и действующие настройки для источника path. */
void print_menu(const char *path, struct settings options);

/* Читает новые границы и возвращает настройки с допустимым диапазоном.
   При неверном вводе возвращает прежние настройки. */
struct settings change_range(struct settings options);

/* Выполняет команды пользователя и возвращает код последнего запуска. */
int run_menu(struct settings options);

#endif
