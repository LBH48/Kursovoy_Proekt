#ifndef MENU_H
#define MENU_H

#include "process.h"

/* Выводит справку по запуску и вводу температуры. */
void print_help(void);

/* Выводит подсказку prompt и читает число. При ошибке возвращает 0
   и оставляет прежнее значение по адресу value. При успехе возвращает 1. */
int read_setting(const char *prompt, double *value);

/* Позволяет менять настройки options между запусками.
   Возвращает код последней обработки или ошибку чтения меню. */
int run_menu(struct settings *options);

#endif
