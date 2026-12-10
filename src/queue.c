#include "queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file.h"
#include "misc.h"

bookQ* createBookQ(void)
{
    bookQ* newBookQ = calloc(1, sizeof(bookQ)); // make a new empty queue, all zero
    if (!newBookQ)
    {
        save_file_before_exit();
        perror("BookQ creation failed");
        exit(EXIT_FAILURE);
    }
    return newBookQ;
}

void enqueueBookQ(bookQ* queue, const char* studID)
{
    queue_node* newNode = calloc(1, sizeof(queue_node));
    if (!newNode)
    {
        save_file_before_exit();
        perror("BookQ enqueue failed");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->studID, studID, sizeof(newNode->studID) - 1); // copy the student ID
    newNode->studID[sizeof(newNode->studID) - 1] = '\0';
    if (!queue->rear)
        queue->rear = queue->front = newNode; // first and last are the same
    else
    {
        queue->rear->behind = newNode; // join the new student behind the last one
        queue->rear = newNode; // the new student is last now
    }
    queue->size++;
}

char* dequeueBookQ(bookQ* queue)
{
    if (!queue->size) // the queue is empty
        return NULL;
    char* tempStudID = my_strdup(queue->front->studID); // keep a copy of the first student ID
    if (!tempStudID)
    {
        save_file_before_exit();
        perror("BookQ dequeue failed");
        exit(EXIT_FAILURE);
    }
    queue_node* temp = queue->front; // remember the first node, so it can be freed
    if (queue->size == 1) // only one student was waiting
        queue->front = queue->rear = NULL;
    else
        queue->front = queue->front->behind; // the next student is first now
    free(temp);
    queue->size--;
    return tempStudID;
}

const char* peekBookQ(const bookQ* queue)
{
    if (!queue->size)
        return NULL;
    return queue->front->studID;
}

void printBookQ(const bookQ* queue)
{
    if (!queue->size)
        printf("BookQ is empty!");
    else
    {
        putchar('+');
        for (int i = 0; i < 20; i++)
            putchar('_');
        putchar('+');
        putchar('\n');
        printf("|Queue No.|Student ID|\n");
        putchar('+');
        for (int i = 0; i < 20; i++)
            putchar('_');
        putchar('+');
        putchar('\n');
        queue_node* temp = queue->front;
        for (int i = 1; temp; i++, temp = temp->behind)
            printf("|%-9d|%-10.10s|\n", i, temp->studID);
        putchar('+');
        for (int i = 0; i < 20; i++)
            putchar('_');
        putchar('+');
        putchar('\n');
    }
}

void destroyBookQ(bookQ* queue)
{
    if (queue->size)
    {
        queue_node* temp_outer = queue->front;
        queue_node* temp_inner = queue->front->behind;
        while (temp_outer)
        {
            free(temp_outer);
            temp_outer = temp_inner;
            if (temp_inner)
                temp_inner = temp_inner->behind;
        }
        //temp_outer=temp_inner=NULL;
    }
    free(queue);
    //queue = NULL;
}
