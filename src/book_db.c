#include "book_db.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file.h"
#include "misc.h"
#include "queue.h"

//doing file level encapsulation
static unsigned bookCnt = 0; // how many books are in the list
static bdb* head = NULL; // first book in the list, none yet

bdb* create_bdb(b_bdb* data)
{
    int step = 0; // which step we are on: 0 ID, 1 title, 2 author, 3 quantity, 4 queue
    char id_temp[5] = {0}; // holds the book ID while typing
    char title_temp[TITLE_MAX] = {0}; // holds the title while typing
    char author_temp[AUTHOR_MAX] = {0}; // holds the author while typing
    char temp_buffer[64] = {0};

    bdb* new_bdb = calloc(1, sizeof(bdb)); // make a new empty book, all zero
    if (!new_bdb) // calloc failed
    {
        if (!data)
        {
            perror("Creation Failed"); // tell the user why it failed
            save_file_before_exit(); // save what we have before stopping
        }
        else
            perror("Savefile Restoration Failed"); // a book from the save file could not be made
        exit(EXIT_FAILURE);
    }

    while (step < 5) // go through the 5 steps, one by one
    {
        switch (step)
        {
        case 0:
            if (!data)
            {
                if (!book_id_ip_validation(head, id_temp)) // Invalid ID, or the user typed -1 to quit
                {
                    free(new_bdb); // free the half-made book
                    return NULL;
                }
                strncpy(new_bdb->id, id_temp, sizeof(new_bdb->id) - 1); // copy the ID
                new_bdb->id[sizeof(new_bdb->id) - 1] = '\0'; // make sure the ID always ends cleanly
                step++;
            }
            else
            {
                strncpy(new_bdb->id, data->id, 5); // copy the ID from the save file
                step++;
            }
            break;

        case 1:
            if (!data)
            {
                printf(COL_YELLOW "Enter Book Title:\033[s" COL_RESET);
                if (!fgets(title_temp,TITLE_MAX,stdin)) // input ended(EOF)
                {
                    free(new_bdb);
                    return NULL;
                }
                if (strchr(title_temp, '\n'))
                    *strchr(title_temp, '\n') = '\0';
                else
                    clear_input_buffer();
                if (title_temp[0] == '\0') // empty title check
                {
                    printf(COL_RED "Title cannot be empty\n" COL_RESET);
                    wait_for_enter();
                    printf("\033[u\r\033[J");
                    continue; // stay
                }
                new_bdb->title = my_strdup(title_temp); // assign the title to db
            }
            else
                new_bdb->title = my_strdup(data->title);
            if (!new_bdb->title)
            {
                perror("Creation Failed");
                save_file_before_exit();
                exit(EXIT_FAILURE);
            }
            step++;
            break;

        case 2:
            if (!data)
            {
                printf(COL_YELLOW "Enter Book Author:\033[s" COL_RESET);
                if (!fgets(author_temp,AUTHOR_MAX,stdin)) // input ended(EOF), so stop making this db
                {
                    free(new_bdb->title);
                    free(new_bdb);
                    return NULL;
                }
                if (strchr(author_temp, '\n'))
                    *strchr(author_temp, '\n') = '\0';
                else
                    clear_input_buffer();
                if (author_temp[0] == '\0') // empty author check
                {
                    printf(COL_RED "Author cannot be empty\n" COL_RESET);
                    wait_for_enter();
                    printf("\033[u\r\033[J");
                    continue; // stay
                }
                new_bdb->author = my_strdup(author_temp); // assign the author to db
            }
            else
                new_bdb->author = my_strdup(data->author);
            if (!new_bdb->author)
            {
                free(new_bdb->title);
                free(new_bdb);
                perror("Creation Failed");
                save_file_before_exit();
                exit(EXIT_FAILURE);
            }
            step++;
            break;
        case 3:
            if (!data)
            {
                printf(COL_YELLOW "Enter the Inward Quantity:" COL_RESET "\033[s");
                if (!fgets(temp_buffer, 64, stdin))
                {
                    free(new_bdb->author);
                    free(new_bdb->title);
                    free(new_bdb);
                    return NULL;
                }
                if (!strchr(temp_buffer, '\n'))
                    clear_input_buffer();
                char* end = NULL;
                errno = 0;
                long val = strtol(temp_buffer, &end, 10); // read the number by string, so invalid input can be caught
                if (errno || end == temp_buffer || (*end != '\n' && *end != '\0') || val < 0 || val > INT_MAX)
                {
                    printf(COL_RED "Invalid Input!" COL_RESET);
                    wait_for_enter();
                    printf("\033[u\r\033[J");
                    continue;
                }
                new_bdb->tQty = val; // total copies
                new_bdb->aQty = new_bdb->tQty;
            }
            else
            {
                new_bdb->tQty = data->tQty;
                new_bdb->aQty = data->aQty;
            }
            step++;
            break;

        case 4:
            new_bdb->queue = createBookQ(); //create an empty queue for specific book
            step++;
            break;
        default:
            break;
        }
    }
    return new_bdb;
}

void add_bdb(bdb* input)
{
    bdb *temp_tail = NULL, *node; // temp_tail remembers the last book seen
    if (input)
        node = input;
    else
    {
        node = create_bdb(NULL);
        if (!node)
            return;
    }
    if (head == NULL) // the list is empty,this is the first book
    {
        head = node;
    }
    else
    {
        bdb* temp;
        for (temp = head; temp && my_strcasecmp(node->title, temp->title) > 0; temp_tail = temp, temp = temp->next)
        // insert by sorted title
        {
        }
        if (temp)
        {
            if (temp != head)
            {
                temp->prev->next = node;
                node->prev = temp->prev;
                node->next = temp;
                temp->prev = node;
            }
            else
            {
                temp->prev = node;
                node->next = temp;
                head = node;
            }
        }
        else //insert at end
        {
            temp_tail->next = node;
            node->prev = temp_tail;
        }
    }
    bookCnt++; // increase book count
    if (!input)
        printf(COL_GREEN "Book Added Successfully\n" COL_RESET);
}

void display_bdb(const int mode, const int sel_mode)
{
    int *results = NULL, resultNO = 0;
    char temp_str[51] = {0}, temp_buffer[64] = {0};
    if (mode == SEARCH_MODE)
    {
        printf(COL_YELLOW "Enter Book ID/TITLE:" COL_RESET);
        if (!fgets(temp_str, 51,stdin))
            return;
        if (strchr(temp_str, '\n'))
            *strchr(temp_str, '\n') = '\0';
        else
            clear_input_buffer();
    }
    putchar('+');
    for (int i = 0; i < 122; i++)
        putchar('-');
    putchar('+');
    putchar('\n');
    printf(COL_TITLE "|SL No|ID%2s|Title%45s|Author%14s|Total Qty|Avail Qty|Queue No|Next on Q |\n" COL_RESET, "", "",
           "");
    putchar('+');
    for (int i = 0; i < 122; i++)
        putchar('-');
    putchar('+');
    putchar('\n');
    if (head == NULL) // no books at all
    {
        printf("|(DB is Empty)%109s|\n", "");
        putchar('+');
        for (int i = 0; i < 122; i++) putchar('-');
        putchar('+');
        putchar('\n');
        return;
    }
    bdb* temp = head;
    for (int slNO = 1; temp; temp = temp->next, slNO++)
    {
        if (mode == ALL_MODE || (mode == SEARCH_MODE && (my_strcasestr(temp->id, temp_str) ||
            // show all, or only if ID or title matches in search mode
            my_strcasestr(temp->title, temp_str))))
        {
            save_result_slNO(&results, &resultNO, slNO); // only shown books can be selected
            printf("|%-5d|%-4.4s|%-50.50s|%-20.20s|%-9u|%-9u|%-8u|%-10.10s|\n", slNO, temp->id, temp->title,
                   temp->author, temp->tQty, temp->aQty, temp->queue->size,
                   temp->queue->size ? temp->queue->front->studID : "NA");
        }
    }
    putchar('+');
    for (int i = 0; i < 122; i++)
        putchar('-');
    putchar('+');
    putchar('\n');
    if (resultNO == 0)
    {
        printf("No books found\n");
        return;
    }
    int sel_flag = 1; // keep asking until valid slNo is selected
    while (sel_flag)
    {
        printf("Select the Sl NO %s:\033[s\t\t(-1 to exit)\033[u",
               sel_mode == ISSUE_MODE
                   ? "to issue"
                   : sel_mode == RETURN_MODE
                   ? "to return"
                   : sel_mode == DELETE_MODE
                   ? "to delete"
                   : "");
        if (!fgets(temp_buffer, 64, stdin)) // input ended, go back to the menu
        {
            free(results);
            return;
        }
        if (!strchr(temp_buffer, '\n'))
            clear_input_buffer();

        int option = atoi(temp_buffer);
        //if invalid input, returns 0, which is not a valid option and can be caught in check_result_slNO
        if (option == -1) // user wants to go back
            break;
        if (check_result_slNO(&results, resultNO, option)) // if valid slNO
        {
            select_bdb(sel_mode, option);
            sel_flag = 0;
        }
        else
        {
            printf(COL_RED "Invalid selection\n" COL_RESET);
            wait_for_enter();
            printf("\033[u\r\033[J");
        }
    }
    free(results); // free dynamic array of results
}

void select_bdb(int mode, const int slNO)
{
    char temp_buffer[64] = {0};
    bdb* temp = NULL;
    printf("\033[1F\033[J");
    if (!mode) // if action is not selected
    {
        while (1)
        {
            printf("1->Issue Book\n2->Return Book\n3->Delete Book\n4->Modify Quantity\n5->Exit\n");
            printf("Select Option:\033[s");
            if (!fgets(temp_buffer, 64, stdin))
                return;
            if (!strchr(temp_buffer, '\n'))
                clear_input_buffer();
            mode = atoi(temp_buffer);
            //if invalid input, returns 0, which is not a valid option and can be caught in next if
            if (mode < 1 || mode > 5) // not a menu number from 1 to 5
            {
                printf(COL_RED "Invalid selection!\n" COL_RESET);
                wait_for_enter();
                printf("\033[u\r\033[J");
            }
            else
                break;
        }
    }
    if (mode != DELETE_MODE && mode != 5) // delete and exit need no book ptr, the rest do
    {
        int count;
        for (count = 1, temp = head; temp && count != slNO; count++, temp = temp->next)
        {
        }
        if (!temp) // no book found
        {
            printf(COL_RED "Invalid selection" COL_RESET);
            return;
        }
    }

    switch (mode)
    {
    case ISSUE_MODE:
        issue_book(temp);
        break;

    case RETURN_MODE:
        return_book(temp);
        break;

    case DELETE_MODE:
        delete_book(slNO);
        break;

    case QTY_MODE:
        change_book_qty(temp);
        break;

    default:
        break;
    }
}

void issue_book(bdb* book)
{
    if (!book) // no book was given
        return;
    char temp_buffer[64] = {0};
    char str_temp[11];
    int option = 0;
    if (!book->aQty) // no copy is free right now
    {
        printf(COL_YELLOW "Book is currently unavailable. Add to waitlist queue?\n" COL_RESET);
        while (1)
        {
            printf("1->Yes\n2->No\nEnter the Option:");
            if (!fgets(temp_buffer, 64, stdin))
                return;
            if (!strchr(temp_buffer, '\n'))
                clear_input_buffer();
            option = atoi(temp_buffer);
            //if invalid input, returns 0, which is not a valid option and can be caught in next if
            if (option != 1 && option != 2)
            {
                printf(COL_RED "Invalid selection\n" COL_RESET);
                wait_for_enter();
                printf("\033[3F\033[J");
            }
            else
                break;
        }
        if (option == 2) // user said no to the waiting queue
            return;
    }

    if (!student_id_ip_validation(str_temp)) // invalid student ID, or the user typed -1
        return;
    if (option) // student chose the waiting queue
    {
        enqueueBookQ(book->queue, str_temp); // join the back of the queue
        logger(ENQUEUE_LOG, str_temp, book->title);
        printf(COL_YELLOW "Added to queue Successfully\n" COL_RESET);
    }
    else
    {
        book->aQty--; // one less copy free now
        logger(ISSUE_LOG, str_temp, book->title);
        printf(COL_GREEN "Issued Book Successfully\n" COL_RESET);
    }
}

void return_book(bdb* book)
{
    if (!book)
        return;
    if (book->aQty >= book->tQty) // every copy is already in the library
    {
        printf(COL_RED "All copies are already in the library\n" COL_RESET);
        return;
    }
    char str_temp[11];
    if (!student_id_ip_validation(str_temp))
        return;

    if (book->queue->size) // if someone on queue for this book
    {
        logger(RETURN_LOG, str_temp, book->title);
        logger(DEQUEUE_LOG, dequeueBookQ(book->queue), book->title);
        // give the copy to the first on queue, and log it
        printf(COL_YELLOW "Returned and Issued to next on queue successfully\n" COL_RESET);
    }
    else
    {
        book->aQty++; // one more copy free now
        logger(RETURN_LOG, str_temp, book->title);
        printf(COL_GREEN "Returned Book Successfully\n" COL_RESET);
    }
}

void delete_book(const int slNO)
{
    if (!head) // the list is already empty
    {
        printf("DB is empty\n");
        return;
    }
    bdb* temp;
    if (slNO == 1) // the first book is being deleted
    {
        temp = head;
        if (head->next)
        {
            head = head->next;
            head->prev = NULL;
        }
        else
            head = NULL;
    }
    else
    {
        int count;
        for (count = 1, temp = head; temp && count != slNO; count++, temp = temp->next)
        {
        }
        if (!temp)
        {
            printf(COL_RED "Invalid Sl No\n" COL_RESET);//even though it catches on select, adding a safeguard here
            return;
        }
        temp->prev->next = temp->next;
        if (temp->next)
            temp->next->prev = temp->prev;
    }
    free(temp->title); // free the title memory
    free(temp->author); // free the author memory
    destroyBookQ(temp->queue); // free the waiting queue
    free(temp);
    //temp = NULL;
    bookCnt--; //decrease the book count
    printf(COL_GREEN "Book Deleted Successfully\n" COL_RESET);
}

void change_book_qty(bdb* book)
{
    int temp;
    printf("Book Title:%s\nCurrent Book Total Qty:%u\nCurrent Book Available Qty:%u\n", book->title, book->tQty,
           book->aQty);
    int issued = (int)(book->tQty - book->aQty); // copies out with students right now
    char buf[64];
    while (1)
    {
        printf(COL_YELLOW "Enter the new Quantity:" COL_RESET "\033[s\t\t(-1 to exit)\033[u");
        if (!fgets(buf, sizeof(buf), stdin))
            return;
        if (!strchr(buf, '\n'))
            clear_input_buffer();
        char* end = NULL;
        errno = 0;
        long val = strtol(buf, &end, 10);
        if (errno || end == buf || (*end != '\n' && *end != '\0') || val < -1 || val > INT_MAX)
        {
            printf(COL_RED "Invalid input\n" COL_RESET);
            wait_for_enter();
            printf("\033[u\r\033[J");
            continue;
        }
        temp = (int)val;
        if (temp == -1) // user wants to cancel
            return;
        if (temp >= issued) // new total must cover the copies already out
            break;
        printf(COL_RED "Invalid quantity\n" COL_RESET);
        wait_for_enter();
        printf("\033[u\r\033[J");
    }

    int difference = temp - (int)book->tQty; // how many copies were added or removed
    book->tQty = (unsigned)temp;
    book->aQty = (unsigned)((int)book->aQty + difference);
    while (book->aQty && book->queue->size) // new copies available, and students are in the queue
    {
        logger(DEQUEUE_LOG, dequeueBookQ(book->queue), book->title);
        book->aQty--;
    }
    printf(COL_GREEN "Changed Book Quantity Successfully\n" COL_RESET);
    printf("New Total Quantity:%u\nNew Available Quantity:%u\n", book->tQty, book->aQty);
}

unsigned fetch_book_qty(void)
{
    return bookCnt; // how many books are in the list
}

bdb** fetch_bdb_head(void)
{
    return &head; // address of the first book, so saving can walk the list
}
