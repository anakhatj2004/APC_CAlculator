
#include "apc.h"

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    if (argc != 4)
    {
        printf("ERROR: Invalid number of arguments\n");
        return 1;
    }

    if (!validate_operand(argv[1]) ||
        !validate_operand(argv[3]))
    {
        printf("ERROR: Invalid operand\n");
        return 1;
    }

    if (!validate_operator(argv[2]))
    {
        printf("ERROR: Invalid operator\n");
        return 1;
    }

    printf("CLA validation successful\n");

    int sign1 = 1;
    int sign2 = 1;

    if (argv[1][0] == '-')
        sign1 = -1;

    if (argv[3][0] == '-')
        sign2 = -1;

    if (create_list(argv[1], &head1, &tail1) == 0)
    {
        printf("ERROR: Failed to create first list\n");
        return 1;
    }

    if (create_list(argv[3], &head2, &tail2) == 0)
    {
        printf("ERROR: Failed to create second list\n");
        return 1;
    }

    printf("Both operand lists created successfully\n");

    printf("First operand: ");
    print_list(head1);

    printf("Second operand: ");
    print_list(head2);

    char operator = argv[2][0];
    int result_sign = 1;
    int status = 1;

    if (operator == '+' || operator == '-')
    {
        if (operator == '-')
            sign2 = -sign2;

        int cmp = compare_lists(head1, head2);

        if (sign1 == sign2)
        {
            status = addition(tail1, tail2, &headR, &tailR);

            result_sign = sign1;
        }
        else
        {
            if (cmp >= 0)
            {
                status = subtraction(tail1, tail2, &headR, &tailR);

                result_sign = sign1;
            }
            else
            {
                status = subtraction(tail2, tail1, &headR, &tailR);

                result_sign = sign2;
            }
        }
    }
    else if (operator == 'x')
    {
        status = multiplication(tail1, tail2, &headR, &tailR);

        if (sign1 != sign2)
            result_sign = -1;
    }
    else if (operator == '/')
    {
        status = division(head1, head2, tail2, &headR, &tailR);

        if (status == -1)
        {
            printf("ERROR: Division by zero\n");

            // Free the first operand DLL
            delete_list(&head1, &tail1);

            // Free the second operand DLL
            delete_list(&head2, &tail2);

            // Free result DLL, if any
            delete_list(&headR, &tailR);

    return 1;
        }

        if (sign1 != sign2)
            result_sign = -1;
    }

    if (status == 0)
    {
        printf("ERROR: Arithmetic operation failed\n");
        return 1;
    }

    // Skip leading zeros
    Dlist *temp = headR;

    while (temp != NULL && temp->data == 0 && temp->next != NULL)
    {
        temp = temp->next;
    }

    printf("Result: ");

    // Avoid printing negative zero
    if (result_sign == -1 &&
        temp != NULL &&
        !(temp->data == 0 && temp->next == NULL))
    {
        printf("-");
    }

    print_list(temp);
    // Free all three doubly linked lists
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return 0;
}
