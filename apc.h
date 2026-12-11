#ifndef APC_H
#define APC_H
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
}Dlist;

int validate_operand(char *str);
int validate_operator(char *op);
int insert_first(Dlist **head, Dlist **tail, int data);
int insert_last(Dlist **head, Dlist **tail, int data);
int create_list(char *str, Dlist **head, Dlist **tail);
void print_list(Dlist *head);
int addition(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int compare_lists(Dlist *head1, Dlist *head2);
int subtraction(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int multiplication(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int division(Dlist *head1, Dlist *head2, Dlist *tail2, Dlist **headR, Dlist **tailR);
void delete_list(Dlist **head, Dlist **tail);
#endif