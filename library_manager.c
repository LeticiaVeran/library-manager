#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEXT_SIZE 30

typedef char string[TEXT_SIZE];

struct book {
    string title;
    string publisher;
    string author;
    string author2;
    string author3;
    string place;
    string keyword;
    int copies;
    int pages;
    int edition;
    int year;
    int status;  // copies on loan
    int removed; // 1 when the last copy was removed
    struct book *next;
};

struct user {
    string name;
    string address;
    string email;
    string status;
    int phone;
    int badge;
    int id;
    struct user *next;
};

struct loan {
    int user_badge;
    string book_title;
    int loan_day;
    int returned; // 0 = open loan, 1 = returned
    struct loan *next;
};

// Function prototypes

int report_menu(void);

struct book *create_book(void);
void insert_book(struct book **books, struct book *new_item);

struct user *create_user(void);
void insert_user(struct user **users, struct user *new_item);

struct loan *create_loan(struct user *user, struct book *book, int day);
void insert_loan(struct loan **loans, struct loan *new_item);

void show_books(struct book *list);
void show_users(struct user *list);
void show_loans(struct loan *list);
void show_overdue_loans(struct loan *list);

struct book *find_book_by_title(string text, struct book *list);
struct book *find_book_by_keyword(string text, struct book *list);
struct book *find_book_by_author(string text, struct book *list);
struct user *find_user_by_name(string text, struct user *list);
struct loan *find_open_loan(string title, int badge, struct loan *list);

void show_books_in_range(int first_year, int last_year, struct book *list);

void show_user(struct user *list);
void show_book(struct book *list);
void remove_copy(struct book *list);

void strip_newline(string str);
void to_uppercase(string str);

// Text reports and binary files
void export_users_text(const char *file_name, struct user *list);
void export_books_text(const char *file_name, struct book *list);
void export_loans_text(const char *file_name, struct loan *list);

void save_books(const char *name, struct book *list);
void save_users(const char *name, struct user *list);
void save_loans(const char *name, struct loan *list);
void export_overdue_text(const char *file_name, struct loan *list);
void export_range_text(const char *file_name, struct book *list, int first_year, int last_year);

// Loading data
void import_users_text(const char *file_name, struct user **list);

void load_users(const char *name, struct user **list);
void load_books(const char *name, struct book **list);
void load_loans(const char *name, struct loan **list);

int main(void) {
    int option, option2, first_year, last_year, loan_day;
    string text, name;
    struct book *books = NULL, *found_book = NULL, *book = NULL;
    struct loan *loans = NULL, *loan = NULL;
    struct user *users = NULL, *found_user = NULL, *user = NULL;

    printf("Loading data...\n");

    load_loans("loans.bin", &loans);
    load_books("books.bin", &books);
    load_users("users.bin", &users);

    do {
        printf("\n1. Register a book\n");

        printf("2. Register a user\n");

        printf("3. Lend a book\n");

        printf("4. Return a book\n");

        printf("5. Remove a copy\n");

        printf("6. Find a book by title, keyword or author\n");

        printf("7. Find a user by name\n");

        printf("8. Reports\n");

        printf("0. Quit\n");

        printf("\nYour option: ");

        scanf("%i", &option);
        getchar();

        switch (option) {
        case 1:
            insert_book(&books, create_book());

            break;

        case 2:
            insert_user(&users, create_user());

            break;

        case 3:
            printf("\nTitle of the book to lend:\n");
            fgets(text, TEXT_SIZE, stdin);
            strip_newline(text);
            to_uppercase(text);

            found_book = find_book_by_title(text, books);

            if (found_book == NULL || found_book->removed == 1) {
                printf("\nBook not found!\n");
            } else {
                if (found_book->status == found_book->copies) {
                    printf("\nAll copies are on loan!\n");
                } else {
                    printf("\nUser name:\n");
                    fgets(name, TEXT_SIZE, stdin);
                    strip_newline(name);
                    to_uppercase(name);

                    found_user = find_user_by_name(name, users);

                    if (found_user == NULL) {
                        printf("\nUser not found!\n");
                    } else {
                        printf("\nDay number of the loan:\n");
                        scanf("%i", &loan_day);

                        insert_loan(&loans, create_loan(found_user, found_book, loan_day));

                        printf("Book lent!");
                    }
                }
            }

            break;

        case 4:
            printf("\nTitle of the book to return:\n");
            fgets(text, TEXT_SIZE, stdin);
            strip_newline(text);
            to_uppercase(text);

            found_book = find_book_by_title(text, books);

            if (found_book == NULL) {
                printf("\nBook not found!\n");
            }

            else {
                printf("\nUser name:\n");
                fgets(name, TEXT_SIZE, stdin);
                strip_newline(name);
                to_uppercase(name);

                found_user = find_user_by_name(name, users);

                if (found_user == NULL) {
                    printf("\nUser not found!\n");
                }

                else {
                    loan = find_open_loan(text, found_user->badge, loans);

                    if (loan == NULL) {
                        printf("\nThis user does not have this book!\n");
                    } else {
                        loan->returned = 1;
                        found_book->status -= 1; // one more copy available
                        printf("\nBook returned!");
                    }
                }
            }

            break;

        case 5:
            printf("\nRemove a copy:\n");

            printf("Which book do you want to remove a copy of?\n");
            fgets(text, TEXT_SIZE, stdin);
            strip_newline(text);
            to_uppercase(text);

            book = find_book_by_title(text, books);
            if (book == NULL) {
                printf("\nBook not found!");
            } else {
                remove_copy(book);
                printf("\nCopy removed!\n");
            }

            break;

        case 6:
            do {
                printf("\n1. Find by title\n");

                printf("2. Find by keyword\n");

                printf("3. Find by author\n");

                printf("0. Back\n");

                scanf("%i", &option2);

                switch (option2) {

                case 1:
                    getchar();
                    printf("\nTitle:\n");
                    fgets(text, TEXT_SIZE, stdin);
                    strip_newline(text);
                    to_uppercase(text);

                    book = find_book_by_title(text, books);
                    if (book == NULL) {
                        printf("\nBook not found!");
                    } else {
                        show_book(book);
                    }

                    break;

                case 2:
                    getchar();
                    printf("\nKeyword:\n");
                    fgets(text, TEXT_SIZE, stdin);
                    strip_newline(text);
                    to_uppercase(text);

                    book = find_book_by_keyword(text, books);
                    if (book != NULL) {
                        show_book(book);
                    } else {
                        printf("\nBook not found!");
                    }

                    break;

                case 3:
                    getchar();
                    printf("\nAuthor:\n");
                    fgets(text, TEXT_SIZE, stdin);
                    strip_newline(text);
                    to_uppercase(text);

                    book = find_book_by_author(text, books);
                    if (book != NULL) {
                        show_book(book);
                    } else {
                        printf("\nBook not found!");
                    }

                    break;
                }
            } while (option2 != 0);

            break;

        case 7:
            printf("\nName:\n");
            fgets(text, TEXT_SIZE, stdin);
            strip_newline(text);
            to_uppercase(text);

            user = find_user_by_name(text, users);

            if (user == NULL) {
                printf("Not found!");
            } else {
                show_user(user);
            }

            break;

        case 8:
            do {
                printf("\n1. Collection report\n");

                printf("2. Users report\n");

                printf("3. Loans report\n");

                printf("4. Overdue loans report\n");

                printf("5. Books published in a range of years\n");

                printf("0. Back\n");

                scanf("%i", &option2);

                switch (option2) {
                case 1:
                    getchar();
                    if (report_menu() == 2) {
                        printf("File name:\n");
                        fgets(text, TEXT_SIZE, stdin);
                        strip_newline(text);
                        export_books_text(text, books);
                        printf("File created!");

                    } else {
                        printf("\nCollection:\n");
                        show_books(books);
                    }

                    break;

                case 2:
                    getchar();
                    if (report_menu() == 2) {
                        printf("File name:\n");
                        fgets(text, TEXT_SIZE, stdin);
                        strip_newline(text);
                        export_users_text(text, users);
                        printf("File created!");

                    } else {
                        printf("\nUsers:\n");
                        show_users(users);
                    }
                    break;

                case 3:
                    getchar();
                    if (report_menu() == 2) {
                        printf("File name:\n");
                        fgets(text, TEXT_SIZE, stdin);
                        strip_newline(text);
                        export_loans_text(text, loans);
                        printf("File created!");

                    } else {
                        printf("\nLoans:\n");
                        show_loans(loans);
                    }

                    break;

                case 4:
                    getchar();
                    if (report_menu() == 2) {
                        printf("File name:\n");
                        fgets(text, TEXT_SIZE, stdin);
                        strip_newline(text);
                        export_overdue_text(text, loans);
                        printf("File created!");

                    } else {
                        printf("\nOverdue loans:\n");
                        show_overdue_loans(loans);
                    }

                    break;

                case 5:
                    getchar();
                    printf("\nFirst and last year (e.g. 2020 ENTER 2024):\n");
                    scanf("%i", &first_year);
                    scanf("%i", &last_year);

                    if (report_menu() == 2) {
                        printf("File name:\n");
                        fgets(text, TEXT_SIZE, stdin);
                        strip_newline(text);
                        export_range_text(text, books, first_year, last_year);
                        printf("File created!");

                    } else {
                        show_books_in_range(first_year, last_year, books);
                    }

                    break;
                }

            } while (option2 != 0);

            break;

        case 0:

            printf("Saving data...\n");

            save_loans("loans.bin", loans);
            save_books("books.bin", books);
            save_users("users.bin", users);

            printf("Data saved. Goodbye!\n");
        }

    } while (option != 0);

    return 0;
}

int report_menu(void) {
    int option;

    printf("1. Show on screen\n");
    printf("2. Save to a text file\n");

    scanf("%i", &option);
    getchar();

    return option;
}

void show_user(struct user *list) {

    printf("\nName....: %s", list->name);

    printf("\nEmail...: %s", list->email);

    printf("\nAddress.: %s", list->address);

    printf("\nStatus..: %s", list->status);

    printf("\nPhone...: %i", list->phone);

    printf("\nBadge...: %i\n", list->badge);
}

struct user *find_user_by_name(string text, struct user *list) {

    while (list) {
        if (strcmp(text, list->name) == 0) {
            return list;
        }
        list = list->next;
    }
    return NULL;
}

struct book *find_book_by_author(string text, struct book *list) {

    while (list) {
        if (strcmp(text, list->author) == 0 || strcmp(text, list->author2) == 0 ||
            strcmp(text, list->author3) == 0) {
            return list;
        }
        list = list->next;
    }

    return NULL;
}

struct book *find_book_by_keyword(string text, struct book *list) {

    while (list) {
        if (strcmp(text, list->keyword) == 0) {
            return list;
        }
        list = list->next;
    }

    return NULL;
}

void show_book(struct book *list) {

    if (list->removed == 0) {

        printf("\nTitle...............: %s", list->title);

        printf("\nPublisher...........: %s", list->publisher);

        printf("\nAuthor 1............: %s", list->author);

        printf("\nAuthor 2............: %s", list->author2);

        printf("\nAuthor 3............: %s", list->author3);

        printf("\nPlace of publication: %s", list->place);

        printf("\nKeyword.............: %s", list->keyword);

        printf("\nCopies..............: %i", list->copies);

        printf("\nPages...............: %i", list->pages);

        printf("\nEdition.............: %i", list->edition);

        printf("\nPublication year....: %i", list->year);

        printf("\nCopies on loan......: %i", list->status);
    }
}

struct book *find_book_by_title(string text, struct book *list) {

    while (list) {
        if (strcmp(text, list->title) == 0) {
            return list;
        }
        list = list->next;
    }

    return NULL;
}

void show_books(struct book *list) {
    while (list) {
        if (list->status != 5 && list->removed == 0) {

            printf("\nTitle......................: %s\n", list->title);

            printf("Publisher..................: %s\n", list->publisher);

            printf("Author.....................: %s\n", list->author);

            printf("Author 2...................: %s\n", list->author2);

            printf("Author 3...................: %s\n", list->author3);

            printf("Place of publication.......: %s\n", list->place);

            printf("Keyword....................: %s\n", list->keyword);

            printf("Copies.....................: %i\n", list->copies);

            printf("Pages......................: %i\n", list->pages);

            printf("Edition....................: %i\n", list->edition);

            printf("Publication year...........: %i\n", list->year);

            printf("Copies on loan.............: %i\n", list->status);
        }
        list = list->next;
    }
}

void show_users(struct user *list) {

    while (list) {

        printf("\nName....: %s", list->name);

        printf("\nEmail...: %s", list->email);

        printf("\nAddress.: %s", list->address);

        printf("\nStatus..: %s", list->status);

        printf("\nPhone...: %i", list->phone);

        printf("\nBadge...: %i\n", list->badge);

        list = list->next;
    }
}

void show_loans(struct loan *list) {

    while (list) {
        if (list->returned == 0) {
            printf("\n\nUser badge................: %i", list->user_badge);

            printf("\nBook title................: %s", list->book_title);

            printf("\nDay of the loan...........: %i", list->loan_day);

            printf("\nReturned (1 = yes, 0 = no): %i", list->returned);
        }
        list = list->next;
    }
}

struct book *create_book(void) {
    struct book *new_item = NULL;

    new_item = (struct book *)malloc(sizeof(struct book));

    printf("Title.........................................: ");
    fgets(new_item->title, TEXT_SIZE, stdin);
    strip_newline(new_item->title);
    to_uppercase(new_item->title);

    printf("Publisher.....................................: ");
    fgets(new_item->publisher, TEXT_SIZE, stdin);
    strip_newline(new_item->publisher);
    to_uppercase(new_item->publisher);

    printf("Author 1......................................: ");
    fgets(new_item->author, TEXT_SIZE, stdin);
    strip_newline(new_item->author);
    to_uppercase(new_item->author);

    printf("Author 2 (press ENTER if there is none).......: ");
    fgets(new_item->author2, TEXT_SIZE, stdin);
    strip_newline(new_item->author2);
    to_uppercase(new_item->author2);

    printf("Author 3 (press ENTER if there is none).......: ");
    fgets(new_item->author3, TEXT_SIZE, stdin);
    strip_newline(new_item->author3);
    to_uppercase(new_item->author3);

    printf("Place of publication..........................: ");
    fgets(new_item->place, TEXT_SIZE, stdin);
    strip_newline(new_item->place);
    to_uppercase(new_item->place);

    printf("Keyword.......................................: ");
    fgets(new_item->keyword, TEXT_SIZE, stdin);
    strip_newline(new_item->keyword);
    to_uppercase(new_item->keyword);

    printf("Number of copies..............................: ");
    scanf("%i", &new_item->copies);

    printf("Number of pages...............................: ");
    scanf("%i", &new_item->pages);

    printf("Edition.......................................: ");
    scanf("%i", &new_item->edition);

    printf("Publication year..............................: ");
    scanf("%i", &new_item->year);

    new_item->status = 0;
    new_item->removed = 0;
    new_item->next = NULL;

    return new_item;
}

struct user *create_user(void) {
    struct user *new_item = NULL;

    new_item = (struct user *)malloc(sizeof(struct user));

    printf("Name........................: ");
    fgets(new_item->name, TEXT_SIZE, stdin);
    strip_newline(new_item->name);
    to_uppercase(new_item->name);

    printf("Address.....................: ");
    fgets(new_item->address, TEXT_SIZE, stdin);
    strip_newline(new_item->address);
    to_uppercase(new_item->address);

    printf("Email.......................: ");
    fgets(new_item->email, TEXT_SIZE, stdin);
    strip_newline(new_item->email);
    to_uppercase(new_item->email);

    printf("Status (active or inactive).: ");
    fgets(new_item->status, TEXT_SIZE, stdin);
    strip_newline(new_item->status);
    to_uppercase(new_item->status);

    printf("Phone.......................: ");
    scanf("%i", &new_item->phone);

    printf("Badge number................: ");
    scanf("%i", &new_item->badge);

    new_item->id = new_item->badge;

    new_item->next = NULL;

    return new_item;
}

struct loan *create_loan(struct user *user, struct book *book, int day) {
    struct loan *new_item = NULL;

    new_item = (struct loan *)malloc(sizeof(struct loan));

    strcpy(new_item->book_title, book->title);

    new_item->user_badge = user->badge;

    new_item->loan_day = day; // day of the loan

    new_item->returned = 0; // open

    new_item->next = NULL;

    book->status += 1; // one more copy on loan

    return new_item;
}

void strip_newline(string str) { str[strcspn(str, "\n")] = '\0'; }

void to_uppercase(string str) {
    for (size_t i = 0; str[i] != '\0'; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

// The open loan of this book for this user, or NULL
struct loan *find_open_loan(string title, int badge, struct loan *list) {

    while (list) {
        if (list->returned == 0 && list->user_badge == badge &&
            strcmp(title, list->book_title) == 0) {
            return list;
        }
        list = list->next;
    }

    return NULL;
}

void show_overdue_loans(struct loan *list) {
    int today;

    printf("What is today's day number? ");
    scanf("%i", &today);

    while (list) {
        if (today - list->loan_day > 5 && list->returned == 0) { // a loan lasts at most 5 days

            printf("\n\nUser badge................: %i", list->user_badge);

            printf("\nBook title................: %s", list->book_title);

            printf("\nDay of the loan...........: %i", list->loan_day);

            printf("\nReturned (1 = yes, 0 = no): %i", list->returned);
        }
        list = list->next;
    }
}
void export_overdue_text(const char *file_name, struct loan *list) {
    FILE *fp = fopen(file_name, "w");

    if (fp == NULL) {
        printf("Could not open the file %s\n", file_name);
        return;
    }

    int today;

    printf("What is today's day number? ");
    scanf("%i", &today);

    while (list) {
        if (today - list->loan_day > 5 && list->returned == 0) { // a loan lasts at most 5 days

            fprintf(fp, "\n%i", list->user_badge);

            fprintf(fp, "\n%s", list->book_title);

            fprintf(fp, "\n%i", list->loan_day);

            fprintf(fp, "\n%i", list->returned);
        }
        list = list->next;
    }

    fclose(fp);
}

void remove_copy(struct book *list) {
    if (list->copies > 1) {
        list->copies = list->copies - 1;
    } else {

        list->copies = 0;

        list->pages = 0;

        list->edition = 0;

        list->year = 0;

        list->status = 5;

        list->removed = 1;
    }
}

void show_books_in_range(int first_year, int last_year, struct book *list) {

    while (list) {
        if (list->year >= first_year && list->year <= last_year) {
            printf("\nTitle......................: %s\n", list->title);

            printf("Publisher..................: %s\n", list->publisher);

            printf("Author.....................: %s\n", list->author);

            printf("Author 2...................: %s\n", list->author2);

            printf("Author 3...................: %s\n", list->author3);

            printf("Place of publication.......: %s\n", list->place);

            printf("Keyword....................: %s\n", list->keyword);

            printf("Copies.....................: %i\n", list->copies);

            printf("Pages......................: %i\n", list->pages);

            printf("Edition....................: %i\n", list->edition);

            printf("Publication year...........: %i\n", list->year);

            printf("Copies on loan.............: %i\n", list->status);
        }

        list = list->next;
    }
}

void export_range_text(const char *file_name, struct book *list, int first_year, int last_year) {

    FILE *fp = NULL;

    fp = fopen(file_name, "w");

    if (fp == NULL) {
        printf("Could not open the file %s\n", file_name);
        return;
    }

    while (list) {
        if (list->year >= first_year && list->year <= last_year) {
            fprintf(fp, "%s\n", list->title);
            fprintf(fp, "%s\n", list->publisher);
            fprintf(fp, "%s\n", list->author);
            fprintf(fp, "%s\n", list->author2);
            fprintf(fp, "%s\n", list->author3);
            fprintf(fp, "%s\n", list->place);
            fprintf(fp, "%s\n", list->keyword);
            fprintf(fp, "%i\n", list->copies);
            fprintf(fp, "%i\n", list->pages);
            fprintf(fp, "%i\n", list->edition);
            fprintf(fp, "%i\n", list->year);
            fprintf(fp, "%i\n", list->status);
            fprintf(fp, "%i\n", list->removed);
        }

        list = list->next;
    }

    fclose(fp);
}

void insert_book(struct book **books, struct book *new_item) {
    if (*books != NULL) {
        new_item->next = *books;
    }
    *books = new_item;
}

void insert_user(struct user **users, struct user *new_item) {
    if (*users != NULL) {
        new_item->next = *users;
    }
    *users = new_item;
}

void insert_loan(struct loan **loans, struct loan *new_item) {
    if (*loans != NULL) {
        new_item->next = *loans;
    }
    *loans = new_item;
}

void export_users_text(const char *file_name, struct user *list) {
    FILE *fp = fopen(file_name, "w");

    if (fp == NULL) {
        printf("Could not open the file %s\n", file_name);
        return;
    }

    while (list) {
        fprintf(fp, "%s\n", list->name);
        fprintf(fp, "%s\n", list->address);
        fprintf(fp, "%s\n", list->email);
        fprintf(fp, "%s\n", list->status);
        fprintf(fp, "%i\n", list->phone);
        fprintf(fp, "%i\n", list->badge);
        fprintf(fp, "%i\n", list->id);

        list = list->next;
    }

    fclose(fp);
}

void export_books_text(const char *file_name, struct book *list) {

    FILE *fp = NULL;

    fp = fopen(file_name, "w");

    if (fp == NULL) {
        printf("Could not open the file %s\n", file_name);
        return;
    }

    while (list) {
        fprintf(fp, "%s\n", list->title);
        fprintf(fp, "%s\n", list->publisher);
        fprintf(fp, "%s\n", list->author);
        fprintf(fp, "%s\n", list->author2);
        fprintf(fp, "%s\n", list->author3);
        fprintf(fp, "%s\n", list->place);
        fprintf(fp, "%s\n", list->keyword);
        fprintf(fp, "%i\n", list->copies);
        fprintf(fp, "%i\n", list->pages);
        fprintf(fp, "%i\n", list->edition);
        fprintf(fp, "%i\n", list->year);
        fprintf(fp, "%i\n", list->status);
        fprintf(fp, "%i\n", list->removed);

        list = list->next;
    }

    fclose(fp);
}

void export_loans_text(const char *file_name, struct loan *list) {
    FILE *fp = fopen(file_name, "w");

    if (fp == NULL) {
        printf("Could not open the file %s\n", file_name);
        return;
    }

    while (list) {
        fprintf(fp, "%i\n", list->user_badge);
        fprintf(fp, "%s\n", list->book_title);
        fprintf(fp, "%i\n", list->loan_day);
        fprintf(fp, "%i\n", list->returned);

        list = list->next;
    }

    fclose(fp);
}

// Importing data
void import_users_text(const char *file_name, struct user **list) {
    FILE *fp = fopen(file_name, "r");

    if (fp == NULL) {
        printf("Could not open the file %s\n", file_name);
        return;
    }
    struct user *new_item = NULL;

    while (!feof(fp)) {

        new_item = (struct user *)malloc(sizeof(struct user));

        fgets(new_item->name, TEXT_SIZE, fp);
        strip_newline(new_item->name);
        to_uppercase(new_item->name);

        fgets(new_item->address, TEXT_SIZE, fp);
        strip_newline(new_item->address);
        to_uppercase(new_item->address);

        fgets(new_item->email, TEXT_SIZE, fp);
        strip_newline(new_item->email);
        to_uppercase(new_item->email);

        fgets(new_item->status, TEXT_SIZE, fp);
        strip_newline(new_item->status);
        to_uppercase(new_item->status);

        fscanf(fp, "%i\n", &new_item->phone);

        fscanf(fp, "%i\n", &new_item->badge);

        new_item->next = NULL;

        insert_user(list, new_item);
    }

    fclose(fp);
}
void save_users(const char *name, struct user *list) {
    FILE *fp = fopen(name, "wb");

    if (fp == NULL) {
        printf("Could not open the file %s\n", name);
        return;
    }

    while (list) {
        fwrite(list, sizeof(struct user), 1, fp);
        list = list->next;
    }

    fclose(fp);
}

void load_users(const char *name, struct user **list) {
    FILE *fp = fopen(name, "rb");
    struct user *item = NULL;

    if (fp == NULL) {
        printf("Could not open the file %s\n", name);
        return;
    }

    while (!feof(fp)) {
        item = (struct user *)malloc(sizeof(struct user));
        fread(item, sizeof(struct user), 1, fp);
        item->next = NULL;
        if (!feof(fp)) {
            insert_user(list, item);
        } else {
            free(item);
        }
    }

    fclose(fp);
}

void save_books(const char *name, struct book *list) {
    FILE *fp = fopen(name, "wb");

    if (fp == NULL) {
        printf("Could not open the file %s\n", name);
        return;
    }

    while (list) {
        fwrite(list, sizeof(struct book), 1, fp);
        list = list->next;
    }

    fclose(fp);
}

void load_books(const char *name, struct book **list) {
    FILE *fp = fopen(name, "rb");
    struct book *item = NULL;

    if (fp == NULL) {
        printf("Could not open the file %s\n", name);
        return;
    }

    while (!feof(fp)) {
        item = (struct book *)malloc(sizeof(struct book));
        fread(item, sizeof(struct book), 1, fp);
        item->next = NULL;
        if (!feof(fp)) {
            insert_book(list, item);
        } else {
            free(item);
        }
    }

    fclose(fp);
}

void save_loans(const char *name, struct loan *list) {
    FILE *fp = fopen(name, "wb");

    if (fp == NULL) {
        printf("Could not open the file %s\n", name);
        return;
    }

    while (list) {
        fwrite(list, sizeof(struct loan), 1, fp);
        list = list->next;
    }

    fclose(fp);
}

void load_loans(const char *name, struct loan **list) {
    FILE *fp = fopen(name, "rb");
    struct loan *item = NULL;

    if (fp == NULL) {
        printf("Could not open the file %s\n", name);
        return;
    }

    while (!feof(fp)) {
        item = (struct loan *)malloc(sizeof(struct loan));
        fread(item, sizeof(struct loan), 1, fp);
        item->next = NULL;
        if (!feof(fp)) {
            insert_loan(list, item);
        } else {
            free(item);
        }
    }

    fclose(fp);
}
