# Library Management System in C

> **C Projects Series — Project #6 (Intermediate-Advanced)**  
> A fully functional console-based library system built in C, covering two related structs, issue/return logic, fine calculation with time.h, partial-match search, four sort options, overdue reports, popularity tracking, and two separate persistent binary databases.

---

## What This Project Covers

| Concept | Where It's Used |
|---|---|
| Multiple related structs | `Book` and `Member` linked via `issued_to` field |
| `time.h` date handling | `time()`, `difftime()`, `localtime()`, `strftime()` |
| Fine calculation | `difftime()` converts seconds to days, multiplied by `FINE_RATE` |
| Partial string search | `strstr()` for title and author keyword matching |
| 4 sort comparators | `qsort()` by title, author, ID, and popularity |
| Two binary data files | `books.bin` and `members.bin` separate persistence |
| Cross-record relationships | `books[i].issued_to` references `members[j].id` |
| Statistics tracking | `times_borrowed`, `books_borrowed`, `total_fines` accumulate |
| Overdue report | Loops all issued books, calculates days out, totals fines |
| Popular books report | `memcpy` temp copy + `qsort` so original order is preserved |
| Member borrow history | Shows all books currently held by a specific member |
| CRUD for two entities | Add, display, search, delete for both Books and Members |

---

## Features

### Book Management
- Add book — ID, title, author, genre, year with duplicate ID block
- Display all — table with available/issued status and live counts
- Search — by book ID, partial title match, or partial author match
- Sort — by title A-Z, author A-Z, book ID, or most popular (borrow count)
- Delete — only allowed if book is not currently issued

### Member Management
- Register member — ID, name, email, phone
- Display all — table with lifetime borrow count and cumulative fines
- Search — by member ID; shows profile and all books currently borrowed

### Transactions
- Issue book — validates book exists and is available; records `time_t` timestamp
- Return book — calculates days out, computes fine if overdue, updates member totals

### Reports
- Overdue report — all issued books past due date with fine per book and total outstanding
- Most popular — top 10 books ranked by `times_borrowed`
- Library statistics — book/member counts, circulation summary, fine totals, policy

---

## Project Structure

```
library-management-c/
├── library.c         # Full source code (single file)
├── books.bin         # Auto-generated book database (binary)
├── members.bin       # Auto-generated member database (binary)
└── README.md         # This file
```

> Add both .bin files to .gitignore — they are runtime data, not source code.

---

## How to Compile and Run

### Linux / macOS
```bash
gcc library.c -o library -Wall
./library
```

### Windows (MinGW)
```bash
gcc library.c -o library.exe -Wall
library.exe
```

---

## Example Output

### Book Table
```
  Total: 3  |  Available: 2  |  Issued: 1

  ID     Title                             Author               Status
------------------------------------------------------------
  101    The C Programming Language        Brian Kernighan      Available
  102    Clean Code                        Robert C. Martin     Issued
  103    Data Structures in C              Aaron Tenenbaum      Available
```

### Overdue Report
```
  ID     Title         Borrower       Issue Date  Days Out  Fine (NGN)
------------------------------------------------------------
  102    Clean Code    Bob Williams   2026-02-14  28        700.00
------------------------------------------------------------
  Overdue books  : 1
  Total fines due: NGN 700.00
```

---

## Key Concepts Explained

### Two Related Structs — Manual Foreign Key
```c
// books[i].issued_to stores the Member ID
books[bi].issued_to = member_id;

// To resolve: look up the member by that ID
int mi = find_member(books[bi].issued_to);
printf("Borrowed by: %s\n", members[mi].name);
```
This is exactly how relational databases link rows across tables — Book has a foreign key into Member.

### Fine Calculation with time.h
```c
time_t now      = time(NULL);
int    days_out = (int)(difftime(now, books[bi].issue_date) / 86400.0);
int    overdue  = days_out - LOAN_DAYS;
float  fine     = overdue * FINE_RATE;   // NGN 50 per overdue day
```
`difftime` returns seconds. Dividing by 86400 (seconds per day) gives days elapsed.

### Partial Search with strstr()
```c
if (strstr(books[i].title, query) != NULL)
    return i;   // "Clean" matches "Clean Code"
```
`strstr(haystack, needle)` returns a pointer to the first match, or NULL — equivalent to SQL's LIKE '%query%'.

### Safe Sort with memcpy Temp Copy
```c
Book temp[MAX_BOOKS];
memcpy(temp, books, book_count * sizeof(Book));
qsort(temp, book_count, sizeof(Book), cmp_book_popular);
```
The popularity report sorts a local copy so the live books[] array is never rearranged. The ranked display is temporary.

---

## Concepts Practiced (Roadmap Reference)

1. ✅ Two related structs — Book and Member linked by ID
2. ✅ time.h — time(), difftime(), localtime(), strftime()
3. ✅ Fine calculation — overdue days x rate, accumulated per member
4. ✅ strstr() partial match — keyword search by title and author
5. ✅ Four qsort comparators — title, author, ID, popularity
6. ✅ memcpy safe copy — sort for reports without disturbing live data
7. ✅ Two binary data files — books and members persisted separately
8. ✅ Cross-record relationship resolution — issued_to to member lookup
9. ✅ Overdue report — scan, calculate, aggregate in one loop
10. ✅ Popularity tracking — times_borrowed increments on every issue
11. ✅ Member borrow history — active loans per member on demand
12. ✅ Statistics engine — available, issued, overdue, fines in one pass

---

## Configurable Constants

```c
#define MAX_BOOKS    500    // maximum books in catalogue
#define MAX_MEMBERS  200    // maximum registered members
#define LOAN_DAYS     14    // allowed borrowing period (days)
#define FINE_RATE     50.0f // fine per overdue day (NGN)
```

---

## What's New Compared to Project #5

| Feature | Project #5 (Converter) | Project #6 (Library) |
|---|---|---|
| Data structures | Single conversion table | Two related structs |
| Persistence | None (in-memory only) | Two separate binary files |
| Date and time | Not used | time.h timestamps, formatting, duration |
| Record relationships | None | issued_to links books to members |
| Reporting | Conversion history | Overdue report, popularity, stats |
| Search | Exact match | Partial match with strstr() |
| Sort options | One type | Four separate comparators |

---

## Next Project in the Series

**Project #7 — Tic-Tac-Toe / Snake Game (Console)**  
Introduces: 2D arrays as game boards, real-time keyboard input (termios / kbhit), game loops with frame rate control, collision detection, and minimax AI for unbeatable Tic-Tac-Toe.

---

## Author

Built as part of a hands-on C programming learning series.  
Focus: system-level thinking, memory awareness, and real-world problem solving.