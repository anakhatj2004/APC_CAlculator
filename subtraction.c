#include "apc.h"

int subtraction(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    int borrow = 0;
    int num1, num2, diff;

    while (tail1 != NULL || tail2 != NULL)
    {
        num1 = 0;
        num2 = 0;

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

        diff = num1 - num2 - borrow;

        if (diff < 0)
        {
            diff = diff + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (insert_first(headR, tailR, diff) == 0)
        {
            return 0;
        }
    }

    return 1;
}