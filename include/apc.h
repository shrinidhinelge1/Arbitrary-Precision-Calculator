/**
 * @file    apc.h
 * @brief   Arbitrary Precision Calculator (APC) - common declarations.
 *
 * Each operand is stored as a doubly linked list, with one decimal digit
 * per node (most significant digit at the head, least significant at
 * the tail). This lets the calculator work on integers of any length,
 * far beyond the range of built-in C types.
 *
 * @author  Shrinidhi Nelge
 */

#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Return status */
#define SUCCESS     1
#define FAILURE     0

/* Result of compare_list() */
#define SAME        0
#define OPERAND1    1
#define OPERAND2    2

/* One decimal digit of a number */
typedef struct node
{
    struct node *prev;
    int          data;
    struct node *next;
} node;

/* ---------- Arithmetic operations ---------- */
void addition(node *tail1, node *tail2, node **headR, node **tailR);
void subtraction(node *tail1, node *tail2, node **headR, node **tailR);
void multiplication(node *tail1, node *tail2, node **headR, node **tailR);
void division(node *head1, node *head2, node **headR, node **tailR);

/* ---------- Input handling ---------- */
int  cla_validation(int argc, char *argv[]);
void create_list(char *opr, node **head, node **tail);

/* ---------- Linked list utilities ---------- */
int  insert_first(node **head, node **tail, int data);
int  insert_last(node **head, node **tail, int data);
int  delete_list(node **head, node **tail);
void print_list(node *head);

/* ---------- Helpers ---------- */
int  compare_list(node *head1, node *head2);
int  list_len(node *head);
void remove_pre_zeros(node **head, node **tail);

/* ---------- Sign handling / dispatcher ---------- */
int  sign(char op1, char op2, char oper,
          node *head1, node *tail1,
          node *head2, node *tail2,
          node **headR, node **tailR);

#endif /* APC_H */
