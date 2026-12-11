#include "misc.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "stack.h"

static int id_dup_check(const bdb* head, const char* id)
{
    for (const bdb* temp = head; temp; temp = temp->next)
    {
        if (!my_strcasecmp(temp->id, id)) // same ID
            return 0;
    }
    return 1;
}

int book_id_ip_validation(const bdb* head, char* id)
{
    char tmp[64];
    while (1)
    {
        printf(COL_YELLOW "Enter Book ID:" COL_RESET "\033[s\t\t(eg:-B034)(-1 to exit)\033[u");
        if (!fgets(tmp, sizeof(tmp), stdin))
            return 0;
        if (tmp[0] == '-' && tmp[1] == '1' && tmp[2] == '\n') // user typed -1, so quit
            return 0;
        if (!strchr(tmp, '\n'))
            clear_input_buffer();
        else
            *strchr(tmp, '\n') = '\0';
        toupper_string(tmp); // change small letters to capitals for uniformity
        if (tmp[0] == 'B' && isdigit((unsigned char)tmp[1]) && isdigit((unsigned char)tmp[2]) && isdigit((unsigned char)tmp[3]) && tmp[4] == '\0')
        // must be B plus 3 digits, like B101
        {
            if (id_dup_check(head, tmp))
            {
                strcpy(id, tmp);
                return 1;
            }
            printf(COL_RED "Duplicate book ID found\n" COL_RESET);
            wait_for_enter();
            printf("\033[u\r\033[J");
        }
        else
        {
            printf(COL_RED "Invalid book ID\n" COL_RESET);
            wait_for_enter();
            printf("\033[u\r\033[J");
        }
    }
}

int student_id_ip_validation(char* id)
{
    char temp[64];
    while (1)
    {
        printf(COL_YELLOW "Enter Student ID:" COL_RESET "\033[s\t\t(-1 to exit)\033[u");
        if (!fgets(temp, sizeof(temp), stdin))
            return 0;
        if (temp[0] == '-' && temp[1] == '1' && temp[2] == '\n')
            return 0;
        if (strchr(temp, '\n'))
            *strchr(temp, '\n') = '\0';
        else
            clear_input_buffer();
        toupper_string(temp);
        if ((strlen(temp) < 11 && strlen(temp) > 7) && temp[0] == 'V' && isdigit((unsigned char)temp[1]) &&
            isdigit((unsigned char)temp[2]) && isalpha((unsigned char)temp[3]) && isalpha((unsigned char)temp[4]) &&
            isdigit((unsigned char)temp[5]))
        {
            if ((isdigit((unsigned char)temp[6]) && isalpha((unsigned char)temp[7]) && isdigit((unsigned char)temp[8])
                && (isdigit((unsigned char)temp[9]) || temp[9] == '\0')) || (isalpha((unsigned char)temp[6]) && ((
                isdigit((unsigned char)temp[7]) && temp[8] == '\0') || (isdigit((unsigned char)temp[8]) && temp[9] ==
                '\0'))))
            {
                strcpy(id, temp);
                return 1;
            }
        }
        printf(COL_RED "Invalid Student ID\n" COL_RESET);
        wait_for_enter();
        printf("\033[u\r\033[J");
    }
}

void save_result_slNO(int** list, int* listNo, const int slNO)
{
    int* temp = realloc(*list, (*listNo + 1) * sizeof(int));
    if (!temp)
    {
        perror("Failed to allocate memory for the list");
        save_file_before_exit();
        exit(EXIT_FAILURE);
    }
    *list = temp; // use the new list only after realloc passed
    (*list)[(*listNo)++] = slNO;
}

int check_result_slNO(int** list, const int listNo, const int slNO)
{
    for (int i = 0; i < listNo; i++)
    {
        if ((*list)[i] == slNO)
            return 1;
    }
    return 0;
}

void toupper_string(char* sample)
{
    const int size = (int)strlen(sample);
    for (int i = 0; i < size; i++)
        sample[i] = (char)toupper((unsigned char)sample[i]);
}

void logger(const int mode, char* id, const char* bookTitle)
{
    char buffer[200] = {0};
    const time_t t = time(NULL); // Returns current calendar time (typically seconds since Unix epoch, Jan 1, 1970)
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%F %I:%M:%S %p :", localtime(&t)); // turn the time into date and clock text
    const char* type =
        mode == ISSUE_LOG
            ? "BOOK ISSUE"
            : mode == RETURN_LOG
            ? "BOOK RETURN"
            : mode == ENQUEUE_LOG
            ? "ADDED TO QUEUE"
            : "ISSUED FROM QUEUE";
    snprintf(buffer, sizeof(buffer), "%s|%s|%s|%s|", time_str, id, type, bookTitle);
    // join time, student, event, and book into one line
    if (mode == DEQUEUE_LOG) // ID came from the queue, so free it here
    {
        free(id);
        //id=NULL;
    }
    pushLogger(buffer);
}

//following functions are designed for making program ISO C99/C11 compatible
char* my_strdup(const char* s)
{
    if (!s) // no string was given
        return NULL;
    size_t n = strlen(s) + 1; // length plus one
    char* p = malloc(strlen(s) + 1); // fresh memory for the copy
    if (p)
        memcpy(p, s, n); // copy the whole string
    return p;
}

int my_strcasecmp(const char* a, const char* b)
{
    for (; *a && *b; a++, b++)
    {
        int d = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        // compare one letter from each, capitals do not matter
        if (d)
            return d;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

char* my_strcasestr(const char* haystack, const char* needle)
{
    size_t n = strlen(needle); // how long is the word to find
    if (n == 0) // an empty word matches at the start
        return (char*)haystack;
    for (; *haystack; haystack++)
    {
        if (my_strncasecmp(haystack, needle, n) == 0)
            return (char*)haystack;
    }
    return NULL;
}

int my_strncasecmp(const char* a, const char* b, size_t n)
{
    for (; n--; a++, b++)
    {
        int d = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (d)
            return d;
        if (!*a)
            return 0;
    }
    return 0;
}

void wait_for_enter(void)
{
    printf("Press Enter to continue...");
    clear_input_buffer();
}

void clear_input_buffer(void)
{
    int c; // one letter read from the keyboard
    while ((c = getchar()) != '\n' && c != EOF); // read and throw away until Enter, or end of input
}
