#include "apc.h"

int create_list(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;

    // Skip the sign if present
    if (str[0] == '+' || str[0] == '-')
    {
        i = 1;
    }

    // Traverse each digit of the operand
    while (str[i] != '\0')
    {
        // Convert character to integer
        int digit = str[i] - '0';

        // Insert digit at the end of DLL
        if (insert_last(head, tail, digit) == 0)
        {
            return 0;
        }

        i++;
    }

    return 1;
}