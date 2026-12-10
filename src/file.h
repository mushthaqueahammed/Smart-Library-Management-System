#ifndef FILE_H
#define FILE_H

#define TITLE_MAX 100
#define AUTHOR_MAX 50

// bridge structure, used in between file loading
typedef struct
{
    char id[5]; // book ID, like B101
    char title[TITLE_MAX];
    char author[AUTHOR_MAX];
    unsigned tQty; // total copies owned
    unsigned aQty; // copies free right now
} b_bdb;

//prototypes
void load_file(void);
void save_file_before_exit(void);
void save_file(void);

#endif
