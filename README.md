# Library Manager

A command-line program in C to manage the books, users and loans of a library, built with linked lists and binary files.

## Features

- Add books (title, publisher, up to three authors, keywords, copies, edition, year) and users.
- Lend and return books, with control of the available copies.
- Remove copies from the collection.
- Search books by title, keyword or author, and users by name.
- Reports: collection, users, loans, overdue loans and books published in a range of years. Each report can be shown on the screen or saved to a text file.
- Data saved to binary files when the program closes and loaded when it opens.

## Build and run

```sh
gcc -Wall -Wextra -o library_manager library_manager.c
./library_manager
```

The program creates `books.bin`, `users.bin` and `loans.bin` in the current folder.

## How it works

| Structure | What it stores |
|---|---|
| Books | One node per title, with the number of copies and how many are on loan |
| Users | One node per person |
| Loans | Links a user to a book, with dates and an active or returned status |

The three linked lists are allocated dynamically and walked by the search, report and file functions.

## Known limits

- Phone numbers are stored as integers, so use at most 9 digits.
- The binary files depend on the compiler and the platform, so they are not portable between machines.

## About this version

This is the English version of the project. It also fixes bugs found along the way, such as returning the wrong book and searches that showed the wrong result. The first version, in Portuguese, is in the commit history.

## Author

Leticia Veran, Computer Engineering, UFSC Araranguá
