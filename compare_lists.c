#include "apc.h"

int compare_lists(Dlist *head1, Dlist *head2)
{
    // Ignore leading zeros
    while (head1 != NULL && head1->data == 0 && head1->next != NULL)
    {
        head1 = head1->next;
    }

    while (head2 != NULL && head2->data == 0 && head2->next != NULL)
    {
        head2 = head2->next;
    }

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    int count1 = 0, count2 = 0;

    while (temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

    while (temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }

    if (count1 > count2)
        return 1;

    if (count1 < count2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}