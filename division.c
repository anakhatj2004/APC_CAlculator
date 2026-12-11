
#include "apc.h"

// Free a doubly linked list
static void free_div_list(Dlist *head)
{
    while (head != NULL)
    {
        Dlist *next = head->next;
        free(head);
        head = next;
    }
}

// Remove unnecessary leading zeros
static void trim_div_list(Dlist **head, Dlist **tail)
{
    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

// Check whether a number is zero
static int is_zero_div(Dlist *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

// Divide two positive magnitudes using long division
// Returns 1 on success, 0 on failure, -1 for division by zero
int division(Dlist *head1, Dlist *head2, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    if (is_zero_div(head2))
    {
        return -1;
    }

    Dlist *headRem = NULL;
    Dlist *tailRem = NULL;

    Dlist *temp1 = head1;

    // Process dividend digits from left to right
    while (temp1 != NULL)
    {
        // Bring down the next digit
        if (insert_last(&headRem, &tailRem,
                        temp1->data) == 0)
        {
            free_div_list(headRem);
            return 0;
        }

        trim_div_list(&headRem, &tailRem);

        int quotient_digit = 0;

        // Repeated subtraction, at most 9 times
        while (compare_lists(headRem, head2) >= 0)
        {
            Dlist *headDiff = NULL;
            Dlist *tailDiff = NULL;

            if (subtraction(tailRem, tail2, &headDiff, &tailDiff) == 0)
            {
                free_div_list(headRem);
                return 0;
            }

            free_div_list(headRem);

            headRem = headDiff;
            tailRem = tailDiff;

            trim_div_list(&headRem, &tailRem);

            quotient_digit++;
        }

        if (insert_last(headR, tailR,
                        quotient_digit) == 0)
        {
            free_div_list(headRem);
            return 0;
        }

        temp1 = temp1->next;
    }

    trim_div_list(headR, tailR);
    free_div_list(headRem);

    return 1;
}
