/**
 * @file    apc.c
 * @brief   Input validation, linked list utilities and sign handling.
 *
 * @author  Shrinidhi Nelge
 */

#include <ctype.h>
#include "apc.h"

/* ------------------------------------------------------------------ */
/*                         Input validation                           */
/* ------------------------------------------------------------------ */

/**
 * @brief  Checks that the operand string is an optional sign
 *         followed by one or more digits.
 * @return SUCCESS if valid, FAILURE otherwise.
 */
static int validate_operand(const char *opr)
{
    int i = 0;

    if (opr[i] == '+' || opr[i] == '-')
        i++;

    if (opr[i] == '\0')                     /* sign with no digits */
        return FAILURE;

    while (opr[i] != '\0')
    {
        if (!isdigit((unsigned char)opr[i]))
            return FAILURE;
        i++;
    }
    return SUCCESS;
}

/**
 * @brief  Validates the command line arguments.
 *         Expected: <operand1> <operator> <operand2>
 * @return SUCCESS if all arguments are valid, FAILURE otherwise.
 */
int cla_validation(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Invalid number of arguments\n");
        return FAILURE;
    }

    /* Validate operand 1 */
    if (validate_operand(argv[1]) == FAILURE)
    {
        printf("Invalid operand1\n");
        return FAILURE;
    }

    /* Validate operator: must be exactly one of + - * / */
    if (strchr("+-*/", argv[2][0]) == NULL || argv[2][0] == '\0' ||
        argv[2][1] != '\0')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    /* Validate operand 2 */
    if (validate_operand(argv[3]) == FAILURE)
    {
        printf("Invalid operand2\n");
        return FAILURE;
    }

    /* Check division by zero (e.g. "0", "-000") */
    if (argv[2][0] == '/')
    {
        int i = 0;

        if (argv[3][i] == '+' || argv[3][i] == '-')
            i++;

        while (argv[3][i] == '0')
            i++;

        if (argv[3][i] == '\0')
        {
            printf("Division by zero is not possible\n");
            return FAILURE;
        }
    }

    return SUCCESS;
}

/* ------------------------------------------------------------------ */
/*                       Linked list utilities                        */
/* ------------------------------------------------------------------ */

/**
 * @brief  Converts an operand string into a linked list of digits.
 *         The sign character (if any) is skipped.
 */
void create_list(char *opr, node **head, node **tail)
{
    int i = 0;

    if (opr[i] == '+' || opr[i] == '-')
        i++;

    while (opr[i] != '\0')
    {
        if (insert_last(head, tail, opr[i] - '0') == FAILURE)
        {
            delete_list(head, tail);
            return;
        }
        i++;
    }
}

/**
 * @brief  Inserts a digit at the end of the list.
 * @return SUCCESS, or FAILURE if memory allocation fails.
 */
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    new->prev     = *tail;
    (*tail)->next = new;
    *tail         = new;
    return SUCCESS;
}

/**
 * @brief  Inserts a digit at the beginning of the list.
 * @return SUCCESS, or FAILURE if memory allocation fails.
 */
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head         = new;
    }
    return SUCCESS;
}

/**
 * @brief  Frees every node of the list and resets head and tail.
 * @return SUCCESS, or FAILURE if the list is already empty.
 */
int delete_list(node **head, node **tail)
{
    if (*head == NULL)
        return FAILURE;

    node *temp = *head;
    while (temp != NULL)
    {
        *head = temp->next;
        free(temp);
        temp = *head;
    }
    *tail = NULL;
    return SUCCESS;
}

/**
 * @brief  Prints all digits of the list followed by a newline.
 */
void print_list(node *head)
{
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/*                              Helpers                               */
/* ------------------------------------------------------------------ */

/**
 * @brief  Removes leading zeros from the list.
 *         If every digit was zero, the list becomes empty and the
 *         tail is reset to NULL as well.
 */
void remove_pre_zeros(node **head, node **tail)
{
    node *temp;

    while (*head != NULL && (*head)->data == 0)
    {
        temp  = *head;
        *head = (*head)->next;
        if (*head != NULL)
            (*head)->prev = NULL;
        free(temp);
    }

    if (*head == NULL)
        *tail = NULL;
}

/**
 * @brief  Returns the number of digits in the list.
 */
int list_len(node *head)
{
    int count = 0;

    while (head != NULL)
    {
        count++;
        head = head->next;
    }
    return count;
}

/**
 * @brief  Compares the magnitudes of two numbers.
 * @return OPERAND1 if the first is larger, OPERAND2 if the second is
 *         larger, SAME if both are equal.
 */
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if (len1 > len2)
        return OPERAND1;
    if (len1 < len2)
        return OPERAND2;

    /* Same length: compare digit by digit from the most significant */
    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return OPERAND1;
        if (head1->data < head2->data)
            return OPERAND2;

        head1 = head1->next;
        head2 = head2->next;
    }
    return SAME;
}

/* ------------------------------------------------------------------ */
/*                      Sign handling / dispatcher                    */
/* ------------------------------------------------------------------ */

/**
 * @brief  Decides which operation to perform based on the operator and
 *         the signs of both operands, calls it, and returns the sign of
 *         the result.
 *
 *         For + and -, the subtraction "a - b" is treated as "a + (-b)":
 *           - same signs      -> add magnitudes, keep the sign
 *           - different signs -> subtract smaller magnitude from larger,
 *                                take the sign of the larger
 *         For * and /, the result sign is sign1 * sign2.
 *
 * @return  1 for a positive result, -1 for a negative result.
 */
int sign(char op1, char op2, char oper,
         node *head1, node *tail1,
         node *head2, node *tail2,
         node **headR, node **tailR)
{
    int sign1 = (op1 == '-') ? -1 : 1;
    int sign2 = (op2 == '-') ? -1 : 1;
    int signR = 1;

    if (oper == '-')
        sign2 = -sign2;                     /* a - b  ==  a + (-b) */

    if (oper == '+' || oper == '-')
    {
        if (sign1 == sign2)
        {
            addition(tail1, tail2, headR, tailR);
            signR = sign1;
        }
        else
        {
            int ret = compare_list(head1, head2);

            if (ret == SAME)
            {
                insert_first(headR, tailR, 0);
                signR = 1;
            }
            else if (ret == OPERAND1)
            {
                subtraction(tail1, tail2, headR, tailR);
                signR = sign1;
            }
            else
            {
                subtraction(tail2, tail1, headR, tailR);
                signR = sign2;
            }
        }
    }
    else if (oper == '*')
    {
        multiplication(tail1, tail2, headR, tailR);
        signR = sign1 * sign2;
    }
    else if (oper == '/')
    {
        division(head1, head2, headR, tailR);
        signR = sign1 * sign2;
    }

    return signR;
}
