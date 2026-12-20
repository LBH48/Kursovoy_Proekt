#include <float.h>
#include <string.h>
#include "menu.h"
#include "io.h"

/* Краткая справка доступна из меню и по ключу --help. */
void print_help(void) {
    puts("kp [файл | - | --menu | --help]");
    puts("Без параметров открывается меню. Для чтения из stdin укажите минус.");
    puts("Пишите по одному числу в строке. Дробную часть отделяйте точкой.");
    puts("Конец ввода: Ctrl+Z и Enter в Windows, Ctrl+D в Linux.");
    puts("Если Q > UCL, выводится ALARM, иначе NORMAL.");
    puts("При пропуске ошибки программа переходит к следующей строке.");
}

/* Перед выбором команды показываем, с какими параметрами пройдёт проверка. */
void print_menu(const char *path, struct settings options) {
    printf("\nИсточник: %s   UCL = %.10g   X от %.10g до %.10g °C\n",
           path, options.ucl, options.low, options.high);
    printf("Ошибки: %s. Режим: %s.\n",
           options.errors == SKIP ? "пропуск" : "остановка",
           options.mode == SUMMARY ? "контроль и статистика" : "контроль");
    puts("1  Обработать измерения      2  Сменить источник");
    puts("3  Сменить режим ошибок      4  Изменить UCL");
    puts("5  Задать диапазон X         6  Сменить режим контроля");
    puts("7  Справка                   0  Выход");
    printf("Выберите пункт: ");
}

/* Меняем обе границы сразу, только если они введены верно. */
struct settings change_range(struct settings options) {
    double low, high;
    int count;

    puts("Нижняя граница температуры:");
    count = scanf("%lf", &low);
    if (!finish_line(stdin) || count != 1) {
        fprintf(stderr, "Нужно число. Диапазон оставлен без изменений.\n");
        return options;
    }

    puts("Верхняя граница температуры:");
    count = scanf("%lf", &high);
    if (finish_line(stdin) && count == 1 && X_MIN <= low && low < high && high <= X_MAX) {
        options.low = low;
        options.high = high;
    } else {
        fprintf(stderr, "Нужно 10 <= min < max <= 70. Диапазон оставлен без изменений.\n");
    }
    return options;
}

/* Настройки сохраняются между обработками в пределах одного запуска. */
int run_menu(struct settings options) {
    char path[256] = DEFAULT_FILE;
    char choice;
    double ucl;
    int count, result = 0;

    while (1) {
        print_menu(path, options);
        if (scanf(" %c", &choice) != 1)
            return ferror(stdin) ? 1 : result;
        if (!finish_line(stdin)) {
            fprintf(stderr, "Введите один пункт меню.\n");
            continue;
        }

        switch (choice) {
        case '0':
            return result;
        case '1':
            if (strcmp(path, "-") == 0)
                puts("По одному числу в строке. Конец ввода: Ctrl+Z и Enter или Ctrl+D.");
            result = run_source(path, options);
            break;
        case '2':
            puts("Путь к файлу или минус для ввода с клавиатуры:");
            count = scanf("%255[^\n]", path);
            if (!finish_line(stdin) || count != 1) {
                strcpy(path, DEFAULT_FILE);
                fprintf(stderr, "Неверное имя. Выбран файл %s.\n", path);
            }
            break;
        case '3':
            options.errors = options.errors == SKIP ? STOP : SKIP;
            break;
        case '4':
            puts("Введите UCL:");
            count = scanf("%lf", &ucl);
            if (finish_line(stdin) && count == 1 && ucl >= -DBL_MAX && ucl <= DBL_MAX)
                options.ucl = ucl;
            else
                fprintf(stderr, "Нужно число. UCL оставлена без изменений.\n");
            break;
        case '5':
            options = change_range(options);
            break;
        case '6':
            options.mode = options.mode == SUMMARY ? CONTROL : SUMMARY;
            break;
        case '7':
            print_help();
            break;
        default:
            fprintf(stderr, "Неизвестный пункт меню.\n");
        }
    }
}
