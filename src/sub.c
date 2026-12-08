/**
 * @file    sub.c
 * @brief   Subtraction of two arbitrary precision numbers.
 *
 * @author  Shrinidhi Nelge
 */

#include "apc.h"

/**
 * @brief  Subtracts operand 2 from operand 1 (|operand1| >= |operand2|).
 *
 *         Works from the least significant digit. When a digit result is
 *         negative, 1 is borrowed from the next non-zero digit on the left
 *         (any zeros passed on the way become 9).
 *
 * @note   The borrow is applied directly to operand 1's list, so the
 *         digits of operand 1 are modified by this function.
 *
 * @param  tail1  Tail of the larger operand
 * @param  tail2  Tail of the smaller operand
 * @param  headR  Head of the result list (output)
 * @param  tailR  Tail of the result list (output)
 */
void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int diff;

    while (tail1 != NULL)
    {
        diff = tail1->data;
        if (tail2 != NULL)
            diff -= tail2->data;

        if (diff < 0)
        {
            /* Borrow from the next non-zero digit on the left */
            node *temp = tail1->prev;
            while (temp != NULL && temp->data == 0)
            {
                temp->data = 9;
                temp = temp->prev;
            }
            if (temp != NULL)
                temp->data -= 1;

            diff += 10;
        }

        insert_first(headR, tailR, diff);

        tail1 = tail1->prev;
        if (tail2 != NULL)
            tail2 = tail2->prev;
    }

    /* e.g. 100 - 99 gives 001 -> 1 */
    remove_pre_zeros(headR, tailR);
}
