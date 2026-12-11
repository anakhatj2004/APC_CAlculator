#include "apc.h"

int addition(Dlist *tail1, Dlist *tail2,
             Dlist **headR, Dlist **tailR)
{
    int carry = 0;
    int sum, digit;

    while (tail1 != NULL || tail2 != NULL)
    {
        int num1 = 0;
        int num2 = 0;

        if (tail1 != NULL)
        {
            num1 = tail1->data;
            tail1 = tail1->prev;
        }

        if (tail2 != NULL)
        {
            num2 = tail2->data;
            tail2 = tail2->prev;
        }

        sum = num1 + num2 + carry;

        digit = sum % 10;
        carry = sum / 10;

        if (insert_first(headR, tailR, digit) == 0)
        {
            return 0;
        }
    }

    if (carry != 0)
    {
        if (insert_first(headR, tailR, carry) == 0)
        {
            return 0;
        }
    }

    return 1;
}