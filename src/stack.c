#include "stack.h"

#include <stdio.h>
#include <stdlib.h>

#include "file.h"
#include "misc.h"

static logs* log_stack = NULL; // the log stack, with file level encapsulation

void createLogger(void)
{
    log_stack = calloc(1, sizeof(logs)); // make the empty log stack
    if (!log_stack)
    {
        perror("Log stack creation failed");
        save_file_before_exit();
        exit(EXIT_FAILURE);
    }
}

void pushLogger(const char* log)
{
    stack_node* new_node = calloc(1, sizeof(stack_node)); // make a new place on the stack
    if (!new_node)
    {
        perror("Stack node creation failed");
        save_file_before_exit();
        exit(EXIT_FAILURE);
    }
    new_node->log = my_strdup(log);
    if (!new_node->log)
    {
        free(new_node);
        perror("Stack node creation failed");
        save_file_before_exit();
        exit(EXIT_FAILURE);
    }
    if (!log_stack->size) // the stack is empty, so this is the first log
        log_stack->top = new_node; // the new log is on top
    else
    {
        new_node->below = log_stack->top; // the old top goes under the new one
        log_stack->top = new_node;
    }
    log_stack->size++;
}

char* popLogger(void)
{
    if (!log_stack->size)
        return NULL;
    char* temp_log = log_stack->top->log; // store the top log line
    stack_node* temp_node = log_stack->top->below; // store the log under it
    free(log_stack->top);
    log_stack->top = temp_node; // the log under it is on top now
    log_stack->size--;
    return temp_log;
}

char* peekLogger(void)
{
    if (!log_stack->size) // the stack is empty
        return NULL;
    return log_stack->top->log;
}

void displayLogger(void)
{
    for (const stack_node* temp = log_stack->top; temp; temp = temp->below) // traverse down the stack, newest first
        printf("%s\n", temp->log);
}

unsigned fetch_stack_size(void)
{
    return log_stack->size;
}

void rev_stack(void)
{
    if (!log_stack->size || log_stack->size == 1) // empty, or only one log
        return;
    stack_node *prev, *cur, *next;
    for (prev = NULL, cur = log_stack->top, next = NULL; cur;)
    {
        next = cur->below;
        cur->below = prev;
        prev = cur;
        cur = next;
    }
    log_stack->top = prev; // the last log seen is the new top
}

void deleteLogger(void)
{
    free(log_stack);
}

stack_node* fetch_top(void)
{
    return log_stack->top;
}
