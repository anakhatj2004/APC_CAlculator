
#include "apc.h"

int multiplication(Dlist *tail1, Dlist *tail2,
                   Dlist **headR, Dlist **tailR)
{
    int shift = 0;

    Dlist *temp2 = tail2;

    while (temp2 != NULL)
    {
        Dlist *headP = NULL;
        Dlist *tailP = NULL;

        int carry = 0;

        // Add zeros for place value
        for (int i = 0; i < shift; i++)
        {
            if (insert_first(&headP, &tailP, 0) == 0)
                return 0;
        }

        Dlist *temp1 = tail1;

        while (temp1 != NULL)
        {
            int product = temp1->data * temp2->data + carry;

            int digit = product % 10;
            carry = product / 10;

            if (insert_first(&headP, &tailP, digit) == 0)
                return 0;

            temp1 = temp1->prev;
        }

        if (carry != 0)
        {
            if (insert_first(&headP, &tailP, carry) == 0)
                return 0;
        }

        // Add partial result to final result
        if (*headR == NULL)
        {
            *headR = headP;
            *tailR = tailP;
        }
        else
        {
            Dlist *headSum = NULL;
            Dlist *tailSum = NULL;

            if (addition(*tailR, tailP,
                         &headSum, &tailSum) == 0)
                return 0;

            // Free old result list
            Dlist *temp = *headR;

            while (temp != NULL)
            {
                Dlist *next = temp->next;
                free(temp);
                temp = next;
            }

            // Free partial result list
            temp = headP;

            while (temp != NULL)
            {
                Dlist *next = temp->next;
                free(temp);
                temp = next;
            }

            *headR = headSum;
            *tailR = tailSum;
        }

        shift++;
        temp2 = temp2->prev;
    }

    return 1;
}
