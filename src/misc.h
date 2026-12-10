#ifndef MISC_H
#define MISC_H
#include "book_db.h"

//prototypes
int book_id_ip_validation(const bdb* head, char* id); //0:return 1:keep id5
int student_id_ip_validation(char* id); //0:return 1:keep studid11
void save_result_slNO(int** list, int* listNo, int slNO);
int check_result_slNO(int** list, int listNo, int slNO);
void toupper_string(char* sample);
void logger(int mode, char* id, const char* bookTitle);
//logger modes
#define ISSUE_LOG 0 // a book was given out
#define RETURN_LOG 1 // a book was taken back
#define ENQUEUE_LOG 2 // a student joined the queue
#define DEQUEUE_LOG 3//remember to free dequeue student id
//following functions are designed for making program ISO C99/C11 compatible
#include <stddef.h>
char* my_strdup(const char* s);
int my_strcasecmp(const char* a, const char* b);
char* my_strcasestr(const char* haystack, const char* needle);
int my_strncasecmp(const char* a, const char* b, size_t n); //included for using as a helper for my_strcasestr too
void wait_for_enter(void);
void clear_input_buffer(void);
//terminal colours
#define COL_RESET  "\033[0m"
#define COL_GREEN  "\033[32m"
#define COL_RED    "\033[31m"
#define COL_YELLOW "\033[33m"
#define COL_TITLE  "\033[1;36m"

#endif
