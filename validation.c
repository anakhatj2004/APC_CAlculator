#include "apc.h"

int validate_operand(char *str)
{
    int i = 0;

    if (str[0] == '+' || str[0] == '-')
    {
        i = 1;
    }

    if (str[i] == '\0')
    {
        return 0;
    }

    while (str[i] != '\0')
    {
        if (!isdigit((unsigned char)str[i]))
        {
            return 0;
        }
        

        i++;
    }

    return 1;
}

int validate_operator(char *op)
{
    if (op[1] != '\0')
    {
        return 0;
    }

    if (op[0] == '+' || op[0] == '-' ||
        op[0] == 'x' || op[0] == '/')
    {
        return 1;
    }

    return 0;
}