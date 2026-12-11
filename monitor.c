#include "monitor.h"

#include <ctype.h>
#include <math.h>
#include <stdlib.h>

enum line_status read_line(FILE *stream, char *line, size_t capacity)
{
    size_t length = 0;
    int character;
    int invalid = 0;

    while ((character = fgetc(stream)) != EOF && character != '\n')
    {
        if (character == '\0' || length == capacity - 1)
        {
            invalid = 1;
        }
        else
        {
            line[length++] = (char)character;
        }
    }

    if (ferror(stream))
    {
        return LINE_IO_ERROR;
    }
    if (character == EOF && length == 0 && !invalid)
    {
        return LINE_END;
    }
    if (length > 0 && line[length - 1] == '\r')
    {
        length--;
    }

    line[length] = '\0';
    return invalid ? LINE_INVALID : LINE_OK;
}

int read_temperature(const char *input, double *temperature)
{
    char *end;
    double value;

    value = strtod(input, &end);
    if (end == input || !(value >= X_MIN && value <= X_MAX))
    {
        return 0;
    }

    while (isspace((unsigned char)*end))
    {
        end++;
    }

    if (*end != '\0')
    {
        return 0;
    }

    *temperature = value;
    return 1;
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
