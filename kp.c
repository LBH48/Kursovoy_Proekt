#include <math.h>
#include <stdio.h>

#define UCL 64.32

enum process_state { NORMAL, ALARM };

/* На этапе 1–2 источник заменён контрольным измерением. */
double read_temperature(void);
/* Вычисляет Q для температуры от 10 до 70 °C. */
double compute_q(double x);
/* Проверяет превышение верхней границы без округления Q. */
int check_control(double q);
/* Переводит результат сравнения в состояние процесса. */
enum process_state get_state(int exceeded);

int main(void)
{
    double x;
    double q;
    enum process_state state;

    puts("Мониторинг температуры сырья. Контрольное измерение:");
    x = read_temperature();
    q = compute_q(x);
    state = get_state(check_control(q));
    printf("X = %.2f, Q = %.2f, UCL = %.2f\n", x, q, UCL);
    puts(state == ALARM ? "ALARM: превышение UCL" : "NORMAL: граница не превышена");
    return 0;
}

double read_temperature(void)
{
    return 43.0;
}

double compute_q(double x)
{
    if (x < 25.0)
        return 3.0 * (x - 25.0) + 10.0;
    if (x <= 45.0)
        return 2.0 * sqrt(x - 25.0) + 45.0;
    return (x - 45.0) * (x - 45.0) / 4.0 + 55.0;
}

int check_control(double q)
{
    return q > UCL;
}

enum process_state get_state(int exceeded)
{
    return exceeded ? ALARM : NORMAL;
}
