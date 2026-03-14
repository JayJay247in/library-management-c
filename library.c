/*
 * ============================================================
 *  LIBRARY MANAGEMENT SYSTEM IN C
 *  C Projects Series — Project #6 (Intermediate-Advanced)
 *
 *  Concepts: multiple structs with relationships, time.h date
 *            handling, fine calculation, qsort with multiple
 *            comparators, search by multiple fields, overdue
 *            report, member borrow history, binary file I/O
 *            for two separate data files
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ──────────────────────────────────────────
   CONSTANTS
────────────────────────────────────────── */
#define MAX_BOOKS       500
#define MAX_MEMBERS     200
#define LOAN_DAYS       14        /* allowed borrowing period   */
#define FINE_RATE       50.0f     /* NGN per overdue day        */
#define BOOKS_FILE      "books.bin"
#define MEMBERS_FILE    "members.bin"

#define LINE   "------------------------------------------------------------\n"
#define SLINE  "--------------------------------------------\n"

/* ──────────────────────────────────────────
   STRUCT — Book record
────────────────────────────────────────── */
typedef struct {
    int    id;
    char   title[100];
    char   author[60];
    char   genre[30];
    int    year;
    int    is_issued;     /* 0 = available, 1 = issued   */
    int    issued_to;     /* member ID, or -1 if free    */
    time_t issue_date;    /* timestamp when issued        */
    int    times_borrowed;/* total borrow count (stat)   */
} Book;

/* ──────────────────────────────────────────
   STRUCT — Member record
────────────────────────────────────────── */
typedef struct {
    int   id;
    char  name[50];
    char  email[60];
    char  phone[15];
    int   books_borrowed; /* lifetime count               */
    float total_fines;    /* cumulative fines paid        */
} Member;

/* ──────────────────────────────────────────
   GLOBALS
────────────────────────────────────────── */
Book   books[MAX_BOOKS];
Member members[MAX_MEMBERS];
int    book_count   = 0;
int    member_count = 0;

/* ──────────────────────────────────────────
   UTILITY — clear screen
────────────────────────────────────────── */
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* ──────────────────────────────────────────
   UTILITY — flush input buffer
────────────────────────────────────────── */
void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ──────────────────────────────────────────
   UTILITY — section header
────────────────────────────────────────── */
void print_header(const char *title) {
    printf("\n");
    printf(LINE);
    printf("  %s\n", title);
    printf(LINE);
}

/* ──────────────────────────────────────────
   UTILITY — format time_t as readable date
────────────────────────────────────────── */
void format_date(time_t t, char *buf, int size) {
    struct tm *tm_info = localtime(&t);
    strftime(buf, size, "%Y-%m-%d", tm_info);
}

/* ──────────────────────────────────────────
   UTILITY — days between two timestamps
────────────────────────────────────────── */
int days_between(time_t from, time_t to) {
    double diff = difftime(to, from);
    return (int)(diff / 86400.0);
}

/* ──────────────────────────────────────────
   VALIDATION — duplicate book ID check
────────────────────────────────────────── */
int book_id_exists(int id) {
    for (int i = 0; i < book_count; i++)
        if (books[i].id == id) return 1;
    return 0;
}

int member_id_exists(int id) {
    for (int i = 0; i < member_count; i++)
        if (members[i].id == id) return 1;
    return 0;
}

/* ──────────────────────────────────────────
   SEARCH — by ID, returns index or -1
────────────────────────────────────────── */
int find_book(int id) {
    for (int i = 0; i < book_count; i++)
        if (books[i].id == id) return i;
    return -1;
}

int find_member(int id) {
    for (int i = 0; i < member_count; i++)
        if (members[i].id == id) return i;
    return -1;
}

/* ──────────────────────────────────────────
   SEARCH — book by title (partial match)
   Returns first match index or -1
────────────────────────────────────────── */
int find_book_by_title(const char *query) {
    for (int i = 0; i < book_count; i++) {
        if (strstr(books[i].title, query) != NULL)
            return i;
    }
    return -1;
}

int find_book_by_author(const char *query) {
    for (int i = 0; i < book_count; i++) {
        if (strstr(books[i].author, query) != NULL)
            return i;
    }
    return -1;
}

/* ──────────────────────────────────────────
   FILE I/O — SAVE / LOAD books
────────────────────────────────────────── */
void save_books() {
    FILE *fp = fopen(BOOKS_FILE, "wb");
    if (!fp) { printf("  [!] Could not save books.\n"); return; }
    fwrite(books, sizeof(Book), book_count, fp);
    fclose(fp);
}

void load_books() {
    FILE *fp = fopen(BOOKS_FILE, "rb");
    if (!fp) return;
    book_count = (int)fread(books, sizeof(Book), MAX_BOOKS, fp);
    fclose(fp);
}

/* ──────────────────────────────────────────
   FILE I/O — SAVE / LOAD members
────────────────────────────────────────── */
void save_members() {
    FILE *fp = fopen(MEMBERS_FILE, "wb");
    if (!fp) { printf("  [!] Could not save members.\n"); return; }
    fwrite(members, sizeof(Member), member_count, fp);
    fclose(fp);
}

void load_members() {
    FILE *fp = fopen(MEMBERS_FILE, "rb");
    if (!fp) return;
    member_count = (int)fread(members, sizeof(Member), MAX_MEMBERS, fp);
    fclose(fp);
}

/* ──────────────────────────────────────────
   SORT COMPARATORS — for qsort
────────────────────────────────────────── */
int cmp_book_title(const void *a, const void *b) {
    return strcmp(((Book *)a)->title, ((Book *)b)->title);
}

int cmp_book_author(const void *a, const void *b) {
    return strcmp(((Book *)a)->author, ((Book *)b)->author);
}

int cmp_book_id(const void *a, const void *b) {
    return ((Book *)a)->id - ((Book *)b)->id;
}

int cmp_book_popular(const void *a, const void *b) {
    /* most borrowed first */
    return ((Book *)b)->times_borrowed - ((Book *)a)->times_borrowed;
}

int cmp_member_name(const void *a, const void *b) {
    return strcmp(((Member *)a)->name, ((Member *)b)->name);
}

/* ──────────────────────────────────────────
   DISPLAY — one book row (table format)
────────────────────────────────────────── */
void print_book_row(int i) {
    printf("  %-5d  %-32s  %-20s  %-12s  %s\n",
           books[i].id,
           books[i].title,
           books[i].author,
           books[i].genre,
           books[i].is_issued ? "Issued" : "Available");
}

/* ──────────────────────────────────────────
   DISPLAY — full book detail card
────────────────────────────────────────── */
void print_book_card(int i) {
    printf("\n  Book ID       : %d\n",   books[i].id);
    printf("  Title         : %s\n",    books[i].title);
    printf("  Author        : %s\n",    books[i].author);
    printf("  Genre         : %s\n",    books[i].genre);
    printf("  Year          : %d\n",    books[i].year);
    printf("  Times Borrowed: %d\n",    books[i].times_borrowed);

    if (books[i].is_issued) {
        char date_buf[20];
        format_date(books[i].issue_date, date_buf, sizeof(date_buf));
        int mi = find_member(books[i].issued_to);
        printf("  Status        : Issued\n");
        printf("  Issued To     : %s (ID: %d)\n",
               mi >= 0 ? members[mi].name : "Unknown",
               books[i].issued_to);
        printf("  Issue Date    : %s\n", date_buf);

        int days_out = days_between(books[i].issue_date, time(NULL));
        printf("  Days Out      : %d / %d allowed\n", days_out, LOAN_DAYS);

        if (days_out > LOAN_DAYS) {
            float fine = (days_out - LOAN_DAYS) * FINE_RATE;
            printf("  ** OVERDUE ** Fine so far: NGN %.2f\n", fine);
        }
    } else {
        printf("  Status        : Available\n");
    }
}

/* ──────────────────────────────────────────
   CRUD — ADD BOOK
────────────────────────────────────────── */
void add_book() {
    print_header("ADD BOOK");

    if (book_count >= MAX_BOOKS) {
        printf("  [!] Book catalogue full.\n");
        return;
    }

    Book b;
    b.is_issued      = 0;
    b.issued_to      = -1;
    b.issue_date     = 0;
    b.times_borrowed = 0;

    /* ID */
    do {
        printf("  Book ID    : ");
        if (scanf("%d", &b.id) != 1) { flush_input(); b.id = -1; continue; }
        flush_input();
        if (book_id_exists(b.id))
            printf("  [!] ID %d already exists.\n", b.id);
    } while (b.id <= 0 || book_id_exists(b.id));

    printf("  Title      : "); scanf(" %99[^\n]", b.title);
    printf("  Author     : "); scanf(" %59[^\n]", b.author);
    printf("  Genre      : "); scanf(" %29[^\n]", b.genre);

    do {
        printf("  Year       : ");
        if (scanf("%d", &b.year) != 1) { flush_input(); b.year = 0; }
    } while (b.year < 1000 || b.year > 2100);
    flush_input();

    books[book_count++] = b;
    save_books();

    printf("\n  [OK] Book \"%s\" added (ID: %d).\n", b.title, b.id);
}

/* ──────────────────────────────────────────
   CRUD — ADD MEMBER
────────────────────────────────────────── */
void add_member() {
    print_header("ADD MEMBER");

    if (member_count >= MAX_MEMBERS) {
        printf("  [!] Member list full.\n");
        return;
    }

    Member m;
    m.books_borrowed = 0;
    m.total_fines    = 0.0f;

    do {
        printf("  Member ID  : ");
        if (scanf("%d", &m.id) != 1) { flush_input(); m.id = -1; continue; }
        flush_input();
        if (member_id_exists(m.id))
            printf("  [!] ID %d already exists.\n", m.id);
    } while (m.id <= 0 || member_id_exists(m.id));

    printf("  Full name  : "); scanf(" %49[^\n]", m.name);
    printf("  Email      : "); scanf(" %59[^\n]", m.email);
    printf("  Phone      : "); scanf(" %14[^\n]", m.phone);
    flush_input();

    members[member_count++] = m;
    save_members();

    printf("\n  [OK] Member \"%s\" registered (ID: %d).\n", m.name, m.id);
}

/* ──────────────────────────────────────────
   TRANSACTION — ISSUE BOOK
────────────────────────────────────────── */
void issue_book() {
    print_header("ISSUE BOOK");

    int book_id, member_id;

    printf("  Book ID   : ");
    if (scanf("%d", &book_id) != 1) { flush_input(); return; }
    flush_input();

    int bi = find_book(book_id);
    if (bi == -1) { printf("  [!] Book not found.\n"); return; }
    if (books[bi].is_issued) {
        int mi = find_member(books[bi].issued_to);
        printf("  [!] Book already issued to: %s (ID: %d).\n",
               mi >= 0 ? members[mi].name : "Unknown",
               books[bi].issued_to);
        return;
    }

    printf("  Member ID : ");
    if (scanf("%d", &member_id) != 1) { flush_input(); return; }
    flush_input();

    int mi = find_member(member_id);
    if (mi == -1) { printf("  [!] Member not found.\n"); return; }

    /* Apply the issue */
    books[bi].is_issued  = 1;
    books[bi].issued_to  = member_id;
    books[bi].issue_date = time(NULL);
    books[bi].times_borrowed++;

    members[mi].books_borrowed++;

    save_books();
    save_members();

    char date_buf[20];
    format_date(books[bi].issue_date, date_buf, sizeof(date_buf));

    printf("\n  [OK] \"%s\" issued to %s.\n", books[bi].title, members[mi].name);
    printf("  Issue date : %s\n", date_buf);
    printf("  Due date   : %d days from today.\n", LOAN_DAYS);
}

/* ──────────────────────────────────────────
   TRANSACTION — RETURN BOOK + FINE CALC
────────────────────────────────────────── */
void return_book() {
    print_header("RETURN BOOK");

    int book_id;
    printf("  Book ID : ");
    if (scanf("%d", &book_id) != 1) { flush_input(); return; }
    flush_input();

    int bi = find_book(book_id);
    if (bi == -1) { printf("  [!] Book not found.\n"); return; }
    if (!books[bi].is_issued) {
        printf("  [!] This book was not issued.\n");
        return;
    }

    int mi = find_member(books[bi].issued_to);

    /* Calculate overdue */
    time_t now      = time(NULL);
    int    days_out = days_between(books[bi].issue_date, now);
    int    overdue  = days_out - LOAN_DAYS;
    float  fine     = 0.0f;

    char issue_buf[20], return_buf[20];
    format_date(books[bi].issue_date, issue_buf, sizeof(issue_buf));
    format_date(now, return_buf, sizeof(return_buf));

    printf("\n  Book      : %s\n", books[bi].title);
    printf("  Issued to : %s\n", mi >= 0 ? members[mi].name : "Unknown");
    printf("  Issue date: %s\n", issue_buf);
    printf("  Return    : %s\n", return_buf);
    printf("  Days out  : %d  (allowed: %d)\n", days_out, LOAN_DAYS);

    if (overdue > 0) {
        fine = overdue * FINE_RATE;
        printf("\n  ** OVERDUE by %d day(s) **\n", overdue);
        printf("  Fine      : NGN %.2f  (%d days x NGN %.0f/day)\n",
               fine, overdue, FINE_RATE);

        if (mi >= 0) {
            members[mi].total_fines += fine;
            printf("  Total fines for %s: NGN %.2f\n",
                   members[mi].name, members[mi].total_fines);
        }
    } else {
        printf("  Returned on time. No fine.\n");
    }

    /* Clear issue fields */
    books[bi].is_issued  = 0;
    books[bi].issued_to  = -1;
    books[bi].issue_date = 0;

    save_books();
    if (mi >= 0) save_members();

    printf("\n  [OK] Book returned successfully.\n");
}

/* ──────────────────────────────────────────
   DISPLAY — all books (table)
────────────────────────────────────────── */
void display_books() {
    print_header("ALL BOOKS");

    if (book_count == 0) {
        printf("  No books in catalogue.\n");
        return;
    }

    int available = 0;
    for (int i = 0; i < book_count; i++)
        if (!books[i].is_issued) available++;

    printf("  Total: %d  |  Available: %d  |  Issued: %d\n\n",
           book_count, available, book_count - available);

    printf("  %-5s  %-32s  %-20s  %-12s  %s\n",
           "ID", "Title", "Author", "Genre", "Status");
    printf(LINE);

    for (int i = 0; i < book_count; i++)
        print_book_row(i);

    printf(LINE);
}

/* ──────────────────────────────────────────
   DISPLAY — all members
────────────────────────────────────────── */
void display_members() {
    print_header("ALL MEMBERS");

    if (member_count == 0) {
        printf("  No members registered.\n");
        return;
    }

    printf("  Total: %d member(s)\n\n", member_count);
    printf("  %-6s  %-22s  %-25s  %-10s  %s\n",
           "ID", "Name", "Email", "Borrowed", "Fines (NGN)");
    printf(LINE);

    for (int i = 0; i < member_count; i++) {
        printf("  %-6d  %-22s  %-25s  %-10d  %.2f\n",
               members[i].id,
               members[i].name,
               members[i].email,
               members[i].books_borrowed,
               members[i].total_fines);
    }
    printf(LINE);
}

/* ──────────────────────────────────────────
   SEARCH — multi-field book search
────────────────────────────────────────── */
void search_book() {
    print_header("SEARCH BOOK");

    printf("  Search by:\n");
    printf("  [1] Book ID\n");
    printf("  [2] Title (partial)\n");
    printf("  [3] Author (partial)\n");
    printf("  Choice: ");

    int choice;
    if (scanf("%d", &choice) != 1) { flush_input(); return; }
    flush_input();

    int idx = -1;

    if (choice == 1) {
        int id;
        printf("  Enter book ID: ");
        scanf("%d", &id); flush_input();
        idx = find_book(id);
    } else if (choice == 2) {
        char query[100];
        printf("  Enter title keyword: ");
        scanf(" %99[^\n]", query);
        idx = find_book_by_title(query);
    } else if (choice == 3) {
        char query[60];
        printf("  Enter author keyword: ");
        scanf(" %59[^\n]", query);
        idx = find_book_by_author(query);
    } else {
        printf("  [!] Invalid choice.\n");
        return;
    }

    if (idx == -1) {
        printf("  [!] No book found.\n");
        return;
    }

    printf("  [OK] Book found:");
    print_book_card(idx);
}

/* ──────────────────────────────────────────
   SEARCH — member lookup
────────────────────────────────────────── */
void search_member() {
    print_header("SEARCH MEMBER");

    int id;
    printf("  Enter member ID: ");
    if (scanf("%d", &id) != 1) { flush_input(); return; }
    flush_input();

    int mi = find_member(id);
    if (mi == -1) { printf("  [!] Member not found.\n"); return; }

    printf("\n  Member ID     : %d\n",   members[mi].id);
    printf("  Name          : %s\n",    members[mi].name);
    printf("  Email         : %s\n",    members[mi].email);
    printf("  Phone         : %s\n",    members[mi].phone);
    printf("  Total borrowed: %d\n",    members[mi].books_borrowed);
    printf("  Total fines   : NGN %.2f\n", members[mi].total_fines);

    /* Show currently borrowed books */
    printf("\n  Currently Borrowed Books:\n");
    int found = 0;
    for (int i = 0; i < book_count; i++) {
        if (books[i].is_issued && books[i].issued_to == id) {
            char date_buf[20];
            format_date(books[i].issue_date, date_buf, sizeof(date_buf));
            int days_out = days_between(books[i].issue_date, time(NULL));
            printf("    - [%d] \"%s\"  (issued: %s, %d days ago)\n",
                   books[i].id, books[i].title, date_buf, days_out);
            found = 1;
        }
    }
    if (!found) printf("    None currently borrowed.\n");
}

/* ──────────────────────────────────────────
   REPORT — overdue books list
────────────────────────────────────────── */
void overdue_report() {
    print_header("OVERDUE BOOKS REPORT");

    time_t now    = time(NULL);
    int    found  = 0;
    float  total_fines = 0;

    printf("  %-5s  %-28s  %-18s  %-10s  %-10s  %s\n",
           "ID", "Title", "Borrower", "Issue Date", "Days Out", "Fine (NGN)");
    printf(LINE);

    for (int i = 0; i < book_count; i++) {
        if (!books[i].is_issued) continue;

        int days_out = days_between(books[i].issue_date, now);
        if (days_out <= LOAN_DAYS) continue;

        int   overdue = days_out - LOAN_DAYS;
        float fine    = overdue * FINE_RATE;
        total_fines  += fine;

        int mi = find_member(books[i].issued_to);
        char date_buf[20];
        format_date(books[i].issue_date, date_buf, sizeof(date_buf));

        printf("  %-5d  %-28s  %-18s  %-10s  %-10d  %.2f\n",
               books[i].id,
               books[i].title,
               mi >= 0 ? members[mi].name : "Unknown",
               date_buf,
               days_out,
               fine);
        found++;
    }

    if (!found) {
        printf("  No overdue books. All returns are on time.\n");
    } else {
        printf(LINE);
        printf("  Overdue books  : %d\n", found);
        printf("  Total fines due: NGN %.2f\n", total_fines);
    }
}

/* ──────────────────────────────────────────
   REPORT — most popular books
────────────────────────────────────────── */
void popular_books() {
    print_header("MOST POPULAR BOOKS");

    if (book_count == 0) {
        printf("  No books yet.\n");
        return;
    }

    /* Sort a local copy so original order is preserved */
    Book temp[MAX_BOOKS];
    memcpy(temp, books, book_count * sizeof(Book));
    qsort(temp, book_count, sizeof(Book), cmp_book_popular);

    int show = book_count < 10 ? book_count : 10;

    printf("  Top %d Most Borrowed Books:\n\n", show);
    printf("  %-4s  %-32s  %-20s  %s\n", "Rank", "Title", "Author", "Times Borrowed");
    printf(LINE);

    for (int i = 0; i < show; i++) {
        printf("  #%-3d  %-32s  %-20s  %d\n",
               i + 1, temp[i].title, temp[i].author, temp[i].times_borrowed);
    }
    printf(LINE);
}

/* ──────────────────────────────────────────
   SORT MENU
────────────────────────────────────────── */
void sort_books_menu() {
    print_header("SORT BOOKS");

    printf("  Sort by:\n");
    printf("  [1] Title (A-Z)\n");
    printf("  [2] Author (A-Z)\n");
    printf("  [3] Book ID\n");
    printf("  [4] Most Popular\n");
    printf("  Choice: ");

    int choice;
    if (scanf("%d", &choice) != 1) { flush_input(); return; }
    flush_input();

    switch (choice) {
        case 1:
            qsort(books, book_count, sizeof(Book), cmp_book_title);
            printf("  [OK] Sorted by title A-Z.\n");
            break;
        case 2:
            qsort(books, book_count, sizeof(Book), cmp_book_author);
            printf("  [OK] Sorted by author A-Z.\n");
            break;
        case 3:
            qsort(books, book_count, sizeof(Book), cmp_book_id);
            printf("  [OK] Sorted by book ID.\n");
            break;
        case 4:
            qsort(books, book_count, sizeof(Book), cmp_book_popular);
            printf("  [OK] Sorted by most popular.\n");
            break;
        default:
            printf("  [!] Invalid choice.\n");
            return;
    }

    save_books();
}

/* ──────────────────────────────────────────
   DELETE BOOK (only if not issued)
────────────────────────────────────────── */
void delete_book() {
    print_header("DELETE BOOK");

    int id;
    printf("  Enter book ID to delete: ");
    if (scanf("%d", &id) != 1) { flush_input(); return; }
    flush_input();

    int bi = find_book(id);
    if (bi == -1) { printf("  [!] Book not found.\n"); return; }
    if (books[bi].is_issued) {
        printf("  [!] Cannot delete — book is currently issued.\n");
        return;
    }

    printf("  Delete \"%s\"? (y/n): ", books[bi].title);
    char c; scanf(" %c", &c); flush_input();
    if (c != 'y' && c != 'Y') { printf("  Cancelled.\n"); return; }

    for (int j = bi; j < book_count - 1; j++)
        books[j] = books[j + 1];
    book_count--;
    save_books();

    printf("  [OK] Book deleted.\n");
}

/* ──────────────────────────────────────────
   LIBRARY STATISTICS SUMMARY
────────────────────────────────────────── */
void library_stats() {
    print_header("LIBRARY STATISTICS");

    int available = 0, issued = 0, overdue = 0;
    float total_fines = 0;
    time_t now = time(NULL);

    for (int i = 0; i < book_count; i++) {
        if (books[i].is_issued) {
            issued++;
            int days_out = days_between(books[i].issue_date, now);
            if (days_out > LOAN_DAYS) {
                overdue++;
                total_fines += (days_out - LOAN_DAYS) * FINE_RATE;
            }
        } else {
            available++;
        }
    }

    printf("  -- CATALOGUE --\n");
    printf("  Total books        : %d / %d\n", book_count,   MAX_BOOKS);
    printf("  Total members      : %d / %d\n", member_count, MAX_MEMBERS);
    printf("\n  -- CIRCULATION --\n");
    printf("  Available books    : %d\n", available);
    printf("  Currently issued   : %d\n", issued);
    printf("  Overdue books      : %d\n", overdue);
    printf("  Fines outstanding  : NGN %.2f\n", total_fines);
    printf("\n  -- POLICY --\n");
    printf("  Loan period        : %d days\n", LOAN_DAYS);
    printf("  Fine rate          : NGN %.0f / overdue day\n", FINE_RATE);
}

/* ──────────────────────────────────────────
   MAIN MENU
────────────────────────────────────────── */
void print_main_menu() {
    printf("\n");
    printf(LINE);
    printf("   LIBRARY MANAGEMENT SYSTEM  (C Project #6)\n");
    printf(LINE);
    printf("  Books: %d / %d    Members: %d / %d\n\n",
           book_count, MAX_BOOKS, member_count, MAX_MEMBERS);

    printf("  -- BOOKS --\n");
    printf("  [1]  Add book\n");
    printf("  [2]  Display all books\n");
    printf("  [3]  Search book\n");
    printf("  [4]  Sort books\n");
    printf("  [5]  Delete book\n");

    printf("\n  -- MEMBERS --\n");
    printf("  [6]  Add member\n");
    printf("  [7]  Display all members\n");
    printf("  [8]  Search member\n");

    printf("\n  -- TRANSACTIONS --\n");
    printf("  [9]  Issue book\n");
    printf("  [10] Return book\n");

    printf("\n  -- REPORTS --\n");
    printf("  [11] Overdue books report\n");
    printf("  [12] Most popular books\n");
    printf("  [13] Library statistics\n");

    printf("\n  [0]  Exit\n");
    printf("\n  Choice: ");
}

/* ──────────────────────────────────────────
   MAIN
────────────────────────────────────────── */
int main() {
    clear_screen();

    load_books();
    load_members();

    if (book_count > 0 || member_count > 0) {
        printf("  [OK] Loaded %d book(s) and %d member(s).\n",
               book_count, member_count);
    }

    int choice;

    do {
        print_main_menu();

        if (scanf("%d", &choice) != 1) {
            flush_input();
            printf("  [!] Enter a number from the menu.\n");
            choice = -1;
            continue;
        }
        flush_input();

        switch (choice) {
            case  1: add_book();          break;
            case  2: display_books();     break;
            case  3: search_book();       break;
            case  4: sort_books_menu();   break;
            case  5: delete_book();       break;
            case  6: add_member();        break;
            case  7: display_members();   break;
            case  8: search_member();     break;
            case  9: issue_book();        break;
            case 10: return_book();       break;
            case 11: overdue_report();    break;
            case 12: popular_books();     break;
            case 13: library_stats();     break;
            case  0:
                printf("\n  All data saved. Goodbye!\n\n");
                break;
            default:
                printf("  [!] Enter 0-13.\n");
        }

    } while (choice != 0);

    return 0;
}