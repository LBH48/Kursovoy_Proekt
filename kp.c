#include <math.h>
#include <stdio.h>

#define UCL 64.32

enum process_state { NORMAL, ALARM };

double read_temperature(void);
double compute_q(double temperature);
int check_control(double q_value);
enum process_state get_state(int exceeded);
int process_measurements(void);

int main(void)
{
    double temperature = read_temperature();
    double q_value = compute_q(temperature);
    enum process_state state = get_state(check_control(q_value));

    puts("Мониторинг температуры сырья. Контрольный пример КТ1.");
    printf("X = %.2f °C, Q = %.2f, UCL = %.2f\n", temperature, q_value, UCL);
    puts(state == ALARM ? "ALARM: превышение UCL" : "NORMAL: граница не превышена");
    if (!process_measurements())
    {
        puts("Обработка серии измерений пока не реализована.");
    }
    return 0;
}

double read_temperature(void)
{
    /* Контрольное значение варианта 25 до реализации ввода. */
    return 43.0;
}

double compute_q(double temperature)
{
    if (temperature < 25.0)
    {
        return 3.0 * (temperature - 25.0) + 10.0;
    }

    if (temperature <= 45.0)
    {
        return 2.0 * sqrt(temperature - 25.0) + 45.0;
    }

    return (temperature - 45.0) * (temperature - 45.0) / 4.0 + 55.0;
}

int check_control(double q_value)
{
    return q_value > UCL;
}

enum process_state get_state(int exceeded)
{
    return exceeded ? ALARM : NORMAL;
}

int process_measurements(void)
{
    /* В КТ1 серия измерений ещё не обрабатывается. */
    return 0;
}
