
#include <stdio.h>
#include <string.h>

struct Date
{
    int day;
    int month;
    int year;
};

struct Book
{
    int id;
    char title[30];
    char member[30];
    struct Date issue_date;
};

void print_book(struct Book b)
{
    printf("%d\t%s\t", b.id, b.title);

    if (strlen(b.member) == 0)
    {
        printf("Available\n");
    }
    else
    {
        printf("%s\t%d/%d/%d\n",
               b.member,
               b.issue_date.day,
               b.issue_date.month,
               b.issue_date.year);
    }
}

int main()
{
    // Task 1: One complete book
    struct Book book = {
        101,
        "Ocean_Notes",
        "Rahul",
        {12, 10, 2026}};

    printf("BOOK DETAILS\n");

    printf("Book ID: %d\n", book.id);
    printf("Title: %s\n", book.title);
    printf("Member: %s\n", book.member);

    printf("Issued: %d/%d/%d\n",
           book.issue_date.day,
           book.issue_date.month,
           book.issue_date.year);

    // Task 2: Array of 8 books
    struct Book books[8] = {
        {101, "Ocean_Notes", "", {0, 0, 0}},
        {102, "C_Programming", "", {0, 0, 0}},
        {103, "Java_Basics", "", {0, 0, 0}},
        {104, "Python_Guide", "", {0, 0, 0}},
        {105, "Web_Development", "", {0, 0, 0}},
        {106, "Data_Structures", "", {0, 0, 0}},
        {107, "Database_System", "", {0, 0, 0}},
        {108, "Computer_Network", "", {0, 0, 0}}};

    int i, id, found;
    char name[30];

    printf("\nINITIAL BOOK REGISTER\n");

    printf("ID\tTitle\t\t\tStatus\n");

    for (i = 0; i < 8; i++)
    {
        printf("%d\t%s\t\t", books[i].id, books[i].title);

        if (strlen(books[i].member) == 0)
        {
            printf("Available\n");
        }
        else
        {
            printf("Issued\n");
        }
    }

    // Task 3: Issue first book
    printf("\nEnter book ID to issue: ");
    scanf("%d", &id);

    printf("Enter member name: ");
    scanf("%29s", name);

    found = 0;

    for (i = 0; i < 8; i++)
    {
        if (books[i].id == id)
        {
            strcpy(books[i].member, name);

            printf("Enter issue date (dd mm yyyy): ");
            scanf("%d %d %d",
                  &books[i].issue_date.day,
                  &books[i].issue_date.month,
                  &books[i].issue_date.year);

            printf("Issued: %d, %s, %02d/%02d/%04d\n",
                   books[i].id,
                   books[i].member,
                   books[i].issue_date.day,
                   books[i].issue_date.month,
                   books[i].issue_date.year);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("No such book\n");
    }

    // Task 4: Print whole register
    printf("\nCOMPLETE BOOK REGISTER\n");

    for (i = 0; i < 8; i++)
    {
        print_book(books[i]);
    }

    // Issue second book
    printf("\nEnter second book ID: ");
    scanf("%d", &id);

    printf("Enter member name: ");
    scanf("%29s", name);

    found = 0;

    for (i = 0; i < 8; i++)
    {
        if (books[i].id == id)
        {
            strcpy(books[i].member, name);

            printf("Enter issue date (dd mm yyyy): ");
            scanf("%d %d %d",
                  &books[i].issue_date.day,
                  &books[i].issue_date.month,
                  &books[i].issue_date.year);

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("No such book\n");
    }

    // Return first issued book
    printf("\nEnter book ID to return: ");
    scanf("%d", &id);

    found = 0;

    for (i = 0; i < 8; i++)
    {
        if (books[i].id == id)
        {
            strcpy(books[i].member, "");

            books[i].issue_date.day = 0;
            books[i].issue_date.month = 0;
            books[i].issue_date.year = 0;

            printf("Book returned successfully!\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("No such book\n");
    }

    // Print final register
    printf("\nFINAL BOOK REGISTER\n");

    printf("ID\tTitle\t\t\tMember / Status\tDate\n");

    for (i = 0; i < 8; i++)
    {
        print_book(books[i]);
    }

    return 0;
}
