/**
 * @file    main.c
 * @brief   Entry point of the Arbitrary Precision Calculator.
 *
 * Usage:   ./apc <operand1> <operator> <operand2>
 * Example: ./apc 123456789123456789 + 987654321987654321
 *
 * @author  Shrinidhi Nelge
 */

#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;      /* Operand 1 */
    node *head2 = NULL, *tail2 = NULL;      /* Operand 2 */
    node *headR = NULL, *tailR = NULL;      /* Result    */

    /* Step 1: Validate command line arguments */
    if (cla_validation(argc, argv) == FAILURE)
    {
        printf("Usage: %s <operand1> <+|-|*|/> <operand2>\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* Step 2: Convert both operands into linked lists */
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);

    /* Step 3: Remove leading zeros (a zero operand is kept as a single 0) */
    remove_pre_zeros(&head1, &tail1);
    remove_pre_zeros(&head2, &tail2);
    if (head1 == NULL)
        insert_last(&head1, &tail1, 0);
    if (head2 == NULL)
        insert_last(&head2, &tail2, 0);

    /* Step 4: Perform the operation and work out the sign of the result */
    char oper  = argv[2][0];
    int  signR = sign(argv[1][0], argv[3][0], oper,
                      head1, tail1, head2, tail2, &headR, &tailR);

    /* Step 5: Clean up the result (e.g. 0 * 123 gives 000) */
    remove_pre_zeros(&headR, &tailR);
    if (headR == NULL)
    {
        insert_last(&headR, &tailR, 0);
        signR = 1;                          /* never print -0 */
    }

    /* Step 6: Print the result */
    if (signR == -1)
        printf("-");
    print_list(headR);

    /* Step 7: Free all allocated memory */
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return EXIT_SUCCESS;
}
