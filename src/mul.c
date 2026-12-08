/**
 * @file    mul.c
 * @brief   Multiplication of two arbitrary precision numbers.
 *
 * @author  Shrinidhi Nelge
 */

#include "apc.h"

/**
 * @brief  Multiplies two numbers using the long multiplication method.
 *
 *         For every digit of operand 1 (from the right), operand 2 is
 *         multiplied by that digit to form a partial product, shifted left
 *         by appending zeros, and added to the running total.
 *
 * @param  tail1  Tail of operand 1
 * @param  tail2  Tail of operand 2
 * @param  headR  Head of the result list (output)
 * @param  tailR  Tail of the result list (output)
 */
void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *part_head  = NULL, *part_tail  = NULL;   /* current partial product */
    node *prev_head  = NULL, *prev_tail  = NULL;   /* running total (copy)    */
    node *total_head = NULL, *total_tail = NULL;   /* new running total       */

    node *digit1 = tail1;
    node *digit2, *temp;
    int   prod, carry, shift = 0;

    while (digit1 != NULL)
    {
        /* 1. Partial product = operand 2 x current digit of operand 1 */
        digit2 = tail2;
        carry  = 0;
        while (digit2 != NULL)
        {
            prod  = digit1->data * digit2->data + carry;
            carry = prod / 10;
            insert_first(&part_head, &part_tail, prod % 10);
            digit2 = digit2->prev;
        }
        if (carry > 0)
            insert_first(&part_head, &part_tail, carry);

        /* 2. Shift left according to the digit's position */
        for (int i = 0; i < shift; i++)
            insert_last(&part_head, &part_tail, 0);

        /* 3. total = partial product + previous total */
        delete_list(&total_head, &total_tail);
        addition(part_tail, prev_tail, &total_head, &total_tail);

        /* 4. Keep a copy of the total for the next round */
        delete_list(&prev_head, &prev_tail);
        for (temp = total_head; temp != NULL; temp = temp->next)
            insert_last(&prev_head, &prev_tail, temp->data);

        delete_list(&part_head, &part_tail);
        digit1 = digit1->prev;
        shift++;
    }

    *headR = total_head;
    *tailR = total_tail;

    delete_list(&prev_head, &prev_tail);
}
