#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "book_db.h"
#include "file.h"
#include "misc.h"
#include "stack.h"

int main(void)
{
    char temp_buffer[64] = {0}; // holds one line typed by the user
    load_file(); // read the saved books and logs first
    while (1) // show the menu again and again
    {
        printf("\033[H\033[2J\033[3J"); // clear the screen
        for (int i = 0; i < 124; i++)
            putchar('*');
        printf("\n*" COL_TITLE "%48sLIBRARY MANAGEMENT SYSTEM%49s" COL_RESET "*\n", "", "");
        for (int i = 0; i < 124; i++)
            putchar('*');
        putchar('\n');
        printf("Latest Transaction:%s\n\n", fetch_stack_size() ? peekLogger() : "NA");
        // show the newest log, or NA if there is none
        printf(
            "1->Add New Book\n2->Display Available Books\n3->Search Book(ID or title)\n4->Issue Book\n5->Return Book\n6->View recent Transactions\n7->Delete Book\n8->Save Now\n9->Exit\n\nEnter Option:");
        if (!fgets(temp_buffer, 64, stdin)) // input ended (Ctrl+D)(EOF), so save and quit
        {
            save_file_before_exit();
            exit(EXIT_SUCCESS);
        }
        if (!strchr(temp_buffer, '\n'))
            clear_input_buffer();
        int option = atoi(temp_buffer); //invalid input, returns 0, can be caught with default
        printf("\033[13F\033[J");
        switch (option)
        {
        case 1: add_bdb(NULL); // add a new book
            break;
        case 2: display_bdb(ALL_MODE,UNKNOWN_MODE); // show all books
            break;
        case 3: display_bdb(SEARCH_MODE,UNKNOWN_MODE); // search by ID or title
            break;
        case 4: display_bdb(ALL_MODE,ISSUE_MODE); // issue a book
            break;
        case 5: display_bdb(ALL_MODE,RETURN_MODE); // return a book
            break;
        case 6: displayLogger(); // show the transaction history
            break;
        case 7: display_bdb(ALL_MODE,DELETE_MODE); // delete a book
            break;
        case 8: save_file(); // manual save in between program running
            break;
        case 9: save_file_before_exit();
            exit(EXIT_SUCCESS); // save everything, then quit
        default: printf(COL_RED "Invalid Input!" COL_RESET);
            break;
        }
        wait_for_enter(); // pause, so the user can read the result of selected option first
    }
}
