#ifndef QUEUE_H
#define QUEUE_H

//queue node declaration
typedef struct queue_node
{
    char studID[11]; // student ID, like V25CS12A34
    struct queue_node* behind; // next student in the line
} queue_node;

//queue controller declaration
typedef struct queue
{
    unsigned size; // how many students are waiting
    queue_node* front; // first student in the queue
    queue_node* rear; // last student in the queue
} bookQ;

//prototypes
bookQ* createBookQ(void);
void enqueueBookQ(bookQ* queue, const char* studID);
char* dequeueBookQ(bookQ* queue); //remember to free the returning pointer
const char* peekBookQ(const bookQ* queue);
void printBookQ(const bookQ* queue);
void destroyBookQ(bookQ* queue);

#endif
