/**
 * @file    div.c
 * @brief   Integer division of two arbitrary precision numbers.
 *
 * @author  Shrinidhi Nelge
 */

#include "apc.h"

/**
 * @brief  Divides operand 1 by operand 2 using long division.
 *         The result is the integer quotient (remainder is discarded).
 *
 *         Digits of the dividend are brought down one at a time into a
 *         working number. The divisor is subtracted from it repeatedly;
 *         the number of successful subtractions is the next quotient digit.
 *
 * @param  head1  Head of the dividend
 * @param  head2  Head of the divisor (non-zero, checked in validation)
 * @param  headR  Head of the quotient list (output)
 * @param  tailR  Tail of the quotient list (output)
 */
void division(node *head1, node *head2, node **headR, node **tailR)
{
    node *work_head = NULL, *work_tail = NULL;     /* current working number */
    node *res_head  = NULL, *res_tail  = NULL;     /* subtraction result     */
    int   count;

    /* Find the tail of the divisor */
    node *tail2 = head2;
    while (tail2->next != NULL)
        tail2 = tail2->next;

    while (head1 != NULL)
    {
        /* Bring down the next digit */
        insert_last(&work_head, &work_tail, head1->data);
        head1 = head1->next;

        /* Subtract the divisor while working number >= divisor */
        count = 0;
        while (work_head != NULL && compare_list(work_head, head2) != OPERAND2)
        {
            subtraction(work_tail, tail2, &res_head, &res_tail);
            delete_list(&work_head, &work_tail);

            work_head = res_head;
            work_tail = res_tail;
            res_head  = NULL;
            res_tail  = NULL;
            count++;
        }

        insert_last(headR, tailR, count);
    }

    /* Remove leading zeros of the quotient but keep at least one digit */
    while (*headR != NULL && (*headR)->data == 0 && (*headR)->next != NULL)
    {
        node *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }

    delete_list(&work_head, &work_tail);
}
