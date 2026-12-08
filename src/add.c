/**
 * @file    add.c
 * @brief   Addition of two arbitrary precision numbers.
 *
 * @author  Shrinidhi Nelge
 */

#include "apc.h"

/**
 * @brief  Adds two numbers digit by digit, starting from the least
 *         significant digit (tail) and moving towards the head,
 *         carrying over when a digit sum exceeds 9.
 *
 * @param  tail1  Tail (last digit) of operand 1
 * @param  tail2  Tail (last digit) of operand 2
 * @param  headR  Head of the result list (output)
 * @param  tailR  Tail of the result list (output)
 */
void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int sum, carry = 0;

    /* Add digits while both numbers have digits left */
    while (tail1 != NULL && tail2 != NULL)
    {
        sum   = tail1->data + tail2->data + carry;
        carry = sum / 10;
        insert_first(headR, tailR, sum % 10);

        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    /* Remaining digits of operand 1 (if it is longer) */
    while (tail1 != NULL)
    {
        sum   = tail1->data + carry;
        carry = sum / 10;
        insert_first(headR, tailR, sum % 10);

        tail1 = tail1->prev;
    }

    /* Remaining digits of operand 2 (if it is longer) */
    while (tail2 != NULL)
    {
        sum   = tail2->data + carry;
        carry = sum / 10;
        insert_first(headR, tailR, sum % 10);

        tail2 = tail2->prev;
    }

    /* Final carry, e.g. 999 + 1 = 1000 */
    if (carry)
        insert_first(headR, tailR, carry);
}
