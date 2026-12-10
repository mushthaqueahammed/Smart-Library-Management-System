#ifndef STACK_H
#define STACK_H

//stack node declaration
typedef struct stack_node
{
    char* log; // one log line
    struct stack_node* below; // the older log under this one
} stack_node;

//stack controller declaration
typedef struct stack
{
    unsigned size; // how many logs are in the stack
    stack_node* top; // newest log, on top
} logs;

//prototypes
void createLogger(void);
void pushLogger(const char* log);
char* popLogger(void); //remember to free returning char*
char* peekLogger(void);
void displayLogger(void);
unsigned fetch_stack_size(void);
void rev_stack(void);
void deleteLogger(void);
stack_node* fetch_top(void);

#endif
