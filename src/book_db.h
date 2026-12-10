#ifndef BDB_H
#define BDB_H

#include "queue.h"
#include "file.h"

//db declaration
typedef struct dll
{
    char id[5]; // book ID, like B101
    char* title; // book name
    char* author; // writer name
    unsigned tQty; // total copies the library owns
    unsigned aQty; // copies free to issue right now
    bookQ* queue; // students waiting for this book
    struct dll* next; // next book in the list
    struct dll* prev; // previous book in the list
} bdb;

//prototypes
bdb* create_bdb(b_bdb* data);
void add_bdb(bdb* input);
void display_bdb(int mode, int sel_mode);
//modes for display_bdb
#define ALL_MODE       0 // show every book
#define SEARCH_MODE    1 // show only matching books
void select_bdb(int mode, int slNO);
//modes for select
#define UNKNOWN_MODE 0 // ask the user what to do
#define ISSUE_MODE	 1 // give a book out
#define RETURN_MODE	 2 // take a book back
#define DELETE_MODE  3 // remove a book
#define QTY_MODE     4 // change the quantity
void issue_book(bdb* book);
void return_book(bdb* book);
void delete_book(int slNO);
void change_book_qty(bdb* book);
unsigned fetch_book_qty(void);
bdb** fetch_bdb_head(void);

#endif
