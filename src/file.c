#include "file.h"

#include <stdio.h>
#include <stdlib.h>

#include "book_db.h"
#include "stack.h"
#include "misc.h"

//doing file level encapsulation
static FILE *save_fptr = NULL, *temp_fptr = NULL; // save file and temp file

void load_file(void)
{
    int recovered = 0;
    b_bdb temp_b_bdb;
    save_fptr = fopen("Library.savefile", "r"); // open the old save file to read
    if (!save_fptr)
    {
        save_fptr = fopen(".Library_temp.savefile", "r"); // recovery
        if (save_fptr) // check the temp file is not empty
        {
            fseek(save_fptr, 0, SEEK_END);
            if (ftell(save_fptr) == 0) // empty temp file, so no data to recover
            {
                fclose(save_fptr);
                save_fptr = NULL;
            }
            else
            {
                rewind(save_fptr);
                recovered = 1;
            }
        }
    }
    createLogger(); // make the empty log stack first
    if (save_fptr) // a save file was found
    {
        unsigned bookNum;
        if (fscanf(save_fptr, "%u\n", &bookNum) != 1)
        {
            fprintf(stderr, "Save file corrupted\n");
            fclose(save_fptr);
            exit(EXIT_FAILURE);
        }
        for (unsigned i = 0; i < bookNum; i++)
        {
            if (fscanf(save_fptr, "%4[^\n]\n%99[^\n]\n%49[^\n]\n%u\n%u\n", temp_b_bdb.id, temp_b_bdb.title,
                       temp_b_bdb.author, &temp_b_bdb.tQty, &temp_b_bdb.aQty) != 5)
            {
                fprintf(stderr, "Save file corrupted\n");
                fclose(save_fptr);
                exit(EXIT_FAILURE);
            }
            bdb* temp_bdb = create_bdb(&temp_b_bdb); // make the book from the saved data
            unsigned qno;
            if (fscanf(save_fptr, "%u\n", &qno) != 1)
            {
                fprintf(stderr, "Save file corrupted\n");
                fclose(save_fptr);
                exit(EXIT_FAILURE);
            }
            for (unsigned j = 0; j < qno; j++)
            {
                char temp_qid[11];
                if (fscanf(save_fptr, "%10[^\n]\n", temp_qid) != 1)
                {
                    fprintf(stderr, "Save file corrupted\n");
                    fclose(save_fptr);
                    exit(EXIT_FAILURE);
                }
                enqueueBookQ(temp_bdb->queue, temp_qid);
            }
            add_bdb(temp_bdb); // insert the book in the list
        }
        unsigned stackNum;
        if (fscanf(save_fptr, "%u\n", &stackNum) != 1)
        {
            fprintf(stderr, "Save file corrupted\n");
            fclose(save_fptr);
            exit(EXIT_FAILURE);
        }
        for (unsigned i = 0; i < stackNum; i++)
        {
            char temp_stackLog[200];
            if (fscanf(save_fptr, "%199[^\n]\n", temp_stackLog) != 1)
            {
                fprintf(stderr, "Save file corrupted\n");
                fclose(save_fptr);
                exit(EXIT_FAILURE);
            }
            pushLogger(temp_stackLog);
        }
        rev_stack(); // logs were saved newest-first, so turn the stack around
        fclose(save_fptr);
        save_fptr = NULL;
        if (recovered && rename(".Library_temp.savefile", "Library.savefile") != 0)
        {
            perror("Recovery promotion failed");
            exit(EXIT_FAILURE); // leave temp intact
        }
    }
    temp_fptr = fopen(".Library_temp.savefile", "w"); // open the temp file now, and keep it open
    if (!temp_fptr) // no temp file, so nothing can be saved
    {
        perror("Save file creation failed");
        exit(EXIT_FAILURE);
    }
}

void save_file_before_exit(void)
{
    printf(COL_RESET); // reset the terminal colour, on every exit, even on crash
    if (!temp_fptr)
        return;
    rewind(temp_fptr); // go back to the start of the temp file
    const unsigned bookNum = fetch_book_qty();
    bdb** head_ptr = fetch_bdb_head();
    bdb *temp_bdb = *head_ptr, *temp_bdb_ahead = 0;
    if (temp_bdb)
        temp_bdb_ahead = temp_bdb->next;
    fprintf(temp_fptr, "%u\n", bookNum); // first line: how many books follow
    for (unsigned i = 0; i < bookNum && temp_bdb; i++)
    {
        fprintf(temp_fptr, "%s\n%s\n%s\n%u\n%u\n%u\n", temp_bdb->id, temp_bdb->title, temp_bdb->author, temp_bdb->tQty,
                temp_bdb->aQty, temp_bdb->queue->size);
        free(temp_bdb->title);
        free(temp_bdb->author);
        queue_node* temp_queue = temp_bdb->queue->front;
        for (unsigned j = 0, qn = temp_bdb->queue->size; j < qn; j++)
        {
            fprintf(temp_fptr, "%s\n", temp_queue->studID);
            if (temp_queue->behind)
                temp_queue = temp_queue->behind;
        }
        destroyBookQ(temp_bdb->queue); // free the waiting queue too
        free(temp_bdb);
        temp_bdb = temp_bdb_ahead;
        if (temp_bdb)
            temp_bdb_ahead = temp_bdb->next;
    }
    *head_ptr = NULL; // the list is empty now, the program is stopping, clearing dangling pointer
    const unsigned stackNum = fetch_stack_size();
    fprintf(temp_fptr, "%u\n", stackNum); // next line: how many logs follow
    for (unsigned i = 0; i < stackNum; i++)
    {
        char* temp_stackLog = popLogger(); // take the newest log off the stack
        fprintf(temp_fptr, "%s\n", temp_stackLog);
        free(temp_stackLog);
    }
    deleteLogger(); // free the log stack itself
    if (fflush(temp_fptr) != 0) // write fail check
    {
        perror("Save failed");
        fclose(temp_fptr);
        temp_fptr = NULL;
        return;
    }
    if (fclose(temp_fptr) != 0) // close fail check
    {
        perror("Save failed");
        temp_fptr = NULL;
        return;
    }
    temp_fptr = NULL; // temp file is closed now, so clearing dangling pointer
    if (rename(".Library_temp.savefile", "Library.savefile") != 0)
    {
        remove("Library.savefile"); // delete the old save file (needed on Windows)
        if (rename(".Library_temp.savefile", "Library.savefile") != 0) // rename still failed
            perror("Save failed");
    }
}

void save_file(void)
//similar to above func, used for manual save in between program running, but keeps the db and stack memory intact
{
    if (!temp_fptr)
        return;
    rewind(temp_fptr);
    const unsigned bookNum = fetch_book_qty();
    bdb** head = fetch_bdb_head();
    bdb *temp_bdb = *head, *temp_bdb_ahead = 0;
    if (temp_bdb)
        temp_bdb_ahead = temp_bdb->next;
    fprintf(temp_fptr, "%u\n", bookNum);
    for (unsigned i = 0; i < bookNum && temp_bdb; i++)
    {
        fprintf(temp_fptr, "%s\n%s\n%s\n%u\n%u\n%u\n", temp_bdb->id, temp_bdb->title, temp_bdb->author, temp_bdb->tQty,
                temp_bdb->aQty, temp_bdb->queue->size);
        queue_node* temp_queue = temp_bdb->queue->front;
        for (unsigned j = 0, qn = temp_bdb->queue->size; j < qn; j++)
        {
            char* temp_qid = temp_queue->studID;
            fprintf(temp_fptr, "%s\n", temp_qid);
            if (temp_queue->behind)
                temp_queue = temp_queue->behind;
        }
        temp_bdb = temp_bdb_ahead;
        if (temp_bdb)
            temp_bdb_ahead = temp_bdb->next;
    }
    const unsigned stackNum = fetch_stack_size();
    fprintf(temp_fptr, "%u\n", stackNum);
    const stack_node* temp_stack = fetch_top();
    for (unsigned i = 0; i < stackNum; i++)
    {
        fprintf(temp_fptr, "%s\n", temp_stack->log);
        if (temp_stack->below)
            temp_stack = temp_stack->below;
    }
    if (fflush(temp_fptr) != 0) // write failed, so do not save
    {
        perror("Manual save failed");
        return;
    }
    fclose(temp_fptr); // close the temp file, so it can be renamed
    temp_fptr = NULL; // temp file is closed now
    if (rename(".Library_temp.savefile", "Library.savefile") != 0)
    // can be fail if there is already a file with new name
    {
        remove("Library.savefile"); // delete the old save file
        if (rename(".Library_temp.savefile", "Library.savefile") != 0)
        {
            perror("Manual save failed");
            exit(EXIT_FAILURE);
        }
    }
    temp_fptr = fopen(".Library_temp.savefile", "w"); // open a fresh temp file, for the next save
    if (!temp_fptr) // no temp file, so nothing more can be saved
    {
        perror("Save file creation failed");
        exit(EXIT_FAILURE);
    }
    printf(COL_GREEN "Saved Successfully\n" COL_RESET);
}
