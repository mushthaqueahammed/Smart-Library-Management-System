# Smart Library Management System

A menu-driven library management system written in C (strict C99/C11),
built as a project to demonstrate core data structures in a real
application.

Books are stored in a linked list, students waiting for an unavailable
book join a FIFO queue, and every issue and return is recorded in a
LIFO transaction history stack. When a book is returned, the next
student in its waiting queue is issued the copy automatically.
All data is saved to a file, so the library survives between runs.

## Features

- Add, display, search (by ID or title), and delete books
- Issue and return books, with quantity tracking
- Automatic waiting-list enrolment when a book is out of stock
- Automatic waitlist fulfilment on return
- Transaction history, most recent first
- Manual save (option 8) and automatic save on exit (option 9)
- A book may be added with quantity 0 as a catalogue entry while
  stock is pending; students can join its waitlist in the meantime
- Strict ISO C99/C11, no platform-specific code

## Data structures

| Data | Structure | Why |
| --- | --- | --- |
| Book database | Linked list | Books are added and deleted often; the list grows and shrinks with `malloc` / `free` |
| Waiting list | Queue (FIFO) | The student who waited longest gets the next returned copy |
| Transaction history | Stack (LIFO) | The most recent transaction is always on top |

## Menu

| Option | Action |
| --- | --- |
| 1 | Add New Book |
| 2 | Display Available Books |
| 3 | Search Book (ID or title) |
| 4 | Issue Book |
| 5 | Return Book |
| 6 | View recent Transactions |
| 7 | Delete Book |
| 8 | Save Now |
| 9 | Exit |

Book IDs look like `B101` (a letter `B` followed by 3 digits).
Student IDs look like `V25CS01A01`.

## Screenshots

### Main menu

![Main menu](docs/screenshots/01-main-menu.png)

### Display all books

![Display all books](docs/screenshots/02-display-books.png)

### Add a book

![Add a book](docs/screenshots/03-add-book.png)

### Search by title

![Search by title](docs/screenshots/04-search.png)

### Issue an unavailable book — join the waitlist

![Issue an unavailable book](docs/screenshots/05-issue-waitlist.png)

### Transaction history

![Transaction history](docs/screenshots/06-transactions.png)

### Manual save

![Manual save](docs/screenshots/07-save-now.png)

## Project structure

```
Smart-Library-Management-System/
├── Makefile
├── README.md
├── .gitignore
├── docs/
│   └── screenshots/        # screenshots used in this README
├── examples/
│   └── Library.savefile.sample   # 107 books, 200 logs — copy to
│                                 # Library.savefile to try it out
└── src/
    ├── main.c          # menu loop
    ├── book_db.c/.h    # book linked list: add, display, search, issue,
    │                   # return, delete
    ├── queue.c/.h      # waiting list (FIFO)
    ├── stack.c/.h      # transaction history (LIFO)
    ├── file.c/.h       # save / load (Library.savefile)
    └── misc.c/.h       # input validation, logging, strict-C11
                        # replacements: my_strdup, my_strcasecmp,
                        # my_strncasecmp, my_strcasestr, wait_for_enter,
                        # clear_input_buffer
```

## Build and run

Requires only `gcc` and `make`. No external libraries.

### Linux / macOS

```bash
make
./Smart_Library
```

Clean build files:

```bash
make clean
```

### Windows

Install MinGW via [MSYS2](https://www.msys2.org/)
(`mingw-w64-ucrt-x86_64-gcc` and `mingw-w64-ucrt-x86_64-make`),
then in PowerShell, from the repo folder:

```powershell
mingw32-make
.\Smart_Library.exe
```

Clean build files on Windows (the normal `clean` target uses
`rm`, which does not exist in cmd / PowerShell):

```powershell
mingw32-make clean-windows
```

Or use WSL with Ubuntu — the Linux commands above work unchanged.

Colours work in Linux terminals, Windows Terminal and PowerShell 7.
They do not work in the old `cmd.exe` window. On Windows, double-clicking
`Smart_Library.exe` opens a terminal automatically; on Linux, run it
from a terminal (or use a `.desktop` launcher with `Terminal=true`).

## Trying it with sample data

The repo ships with a ready-made library so you can try every feature
without adding books first:

```bash
cp examples/Library.savefile.sample Library.savefile
./Smart_Library
```

It contains 107 books, 200 transaction logs, 106 students waiting in
queues, 37 books with 0 copies free, and 11 books with 0 total copies
(catalogue entries with stock pending).

Good things to try with it:

- Search `prog` — matches C Programming, Java Programming and more
- Issue **Data Structures** (0 copies free) — you will be offered the waitlist
- Return a copy of a book that has a queue — the next student in line
  gets it automatically instead of it going back to general stock
- Press **8** (Save Now), then kill the program — reopen it and your
  data is still there, because a manual save publishes the save file
  immediately

## How saving works

- The program keeps its working copy in `.Library_temp.savefile`
  while it runs.
- Option **8 (Save Now)** writes the current books and logs to the
  temp file, then publishes it as `Library.savefile` and opens a
  fresh temp file, so you can keep working.
- Option **9 (Exit)** saves the same way, then frees all memory
  and quits. Saving also happens if the program ends at an
  end-of-input (Ctrl+D).

## Notes

- Compiled with `gcc -std=c11 -pedantic -Wall -Wextra` — zero
  errors and zero warnings, and the same under `-std=c99`.
- The code is also verified clean under AddressSanitizer and
  UndefinedBehaviorSanitizer.
