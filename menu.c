#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "io.h"

void print_help(void)
{
    puts("kp [файл | - | --menu | --help]");
    puts("Без параметров откроется меню. При перенаправлении читаются измерения.");
    puts("Вместо пути можно указать минус для ввода с клавиатуры.");
    puts("Вводите по одному числу в строке, дробную часть отделяйте точкой.");
    puts("Конец ввода: Ctrl+Z и Enter в Windows, Ctrl+D в Linux.");
    puts("При Q > UCL выводится ALARM, при Q <= UCL выводится NORMAL.");
    puts("Пропуск позволяет продолжить чтение после ошибки в строке.");
}

void change_limits(struct settings *options, int change_ucl)
{
    char input[INPUT_SIZE];
    double low, high;

    puts(change_ucl ? "Новая граница UCL:" : "Нижняя граница температуры:");
    if (read_line(stdin, input, sizeof input) == LINE_OK && parse_number(input, &low))
    {
        if (change_ucl)
        {
            options->ucl = low;
            return;
        }
        puts("Верхняя граница температуры:");
        if (read_line(stdin, input, sizeof input) == LINE_OK &&
            parse_number(input, &high) && X_MIN <= low && low < high && high <= X_MAX)
        {
            options->low = low;
            options->high = high;
            return;
        }
    }
    fputs("Настройки оставлены без изменений. Нужны числа, для X: 10 <= min < max <= 70.\n",
          stderr);
}

int run_menu(struct settings *options)
{
    char input[INPUT_SIZE];
    enum line_status status;
    int result = EXIT_SUCCESS;

    for (;;)
    {
        printf("\nИсточник: %s   UCL = %.10g   X от %.10g до %.10g °C\n",
               options->path, options->ucl, options->low, options->high);
        printf("Ошибки: %s. Режим: %s.\n",
               options->errors == SKIP ? "пропуск" : "остановка",
               options->mode == SUMMARY ? "контроль и статистика" : "контроль");
        puts("1  Обработать измерения      2  Сменить источник");
        puts("3  Сменить режим ошибок      4  Изменить UCL");
        puts("5  Задать диапазон X         6  Сменить режим контроля");
        puts("7  Справка                   0  Выход");
        status = read_line(stdin, input, sizeof input);
        if (status == LINE_END)
            return result;
        if (status == LINE_IO_ERROR)
        {
            fputs("Ошибка чтения меню.\n", stderr);
            return EXIT_FAILURE;
        }
        if (status != LINE_OK || strlen(input) != 1)
        {
            fputs("Введите номер пункта меню.\n", stderr);
            continue;
        }
        switch (input[0])
        {
        case '0':
            return result;
        case '1':
            if (strcmp(options->path, "-") == 0)
                puts("По одному числу в строке. Конец ввода: Ctrl+Z и Enter или Ctrl+D.");
            result = run_source(options->path, options);
            break;
        case '2':
            puts("Путь к файлу или минус для ввода с клавиатуры:");
            status = read_line(stdin, input, sizeof input);
            if (status == LINE_OK && input[0] != '\0')
                strcpy(options->path, input);
            else
                fputs("Источник не изменён.\n", stderr);
            break;
        case '3':
            options->errors = options->errors == SKIP ? STOP : SKIP;
            break;
        case '4':
        case '5':
            change_limits(options, input[0] == '4');
            break;
        case '6':
            options->mode = options->mode == SUMMARY ? CONTROL : SUMMARY;
            break;
        case '7':
            print_help();
            break;
        default:
            fputs("Неизвестный пункт меню.\n", stderr);
        }
    }
}
