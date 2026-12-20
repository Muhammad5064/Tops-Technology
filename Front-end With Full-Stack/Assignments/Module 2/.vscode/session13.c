#include <stdio.h>
#include <string.h>

// Date structure
struct Date
{
    int day;
    int month;
    int year;
};

// Book structure
struct Book
{
    int id;
    char title[30];
    char member[30];
    struct Date issue_date;
};

// Eight default books
struct Book books[8] = {
    {101, "Ocean_Notes", "", {0, 0, 0}},
    {102, "C_Programming", "", {0, 0, 0}},
    {103, "Java_Basics", "", {0, 0, 0}},
    {104, "Python_Guide", "", {0, 0, 0}},
    {105, "Web_Development", "", {0, 0, 0}},
    {106, "Data_Structures", "", {0, 0, 0}},
    {107, "Database_System", "", {0, 0, 0}},
    {108, "Computer_Network", "", {0, 0, 0}}};

// Task 1: Save register
void save_register()
{
    FILE *fp;
    int i;

    fp = fopen("library.txt", "w");

    if (fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    for (i = 0; i < 8; i++)
    {
        if (strlen(books[i].member) == 0)
        {
            strcpy(books[i].member, "-");
        }

        fprintf(fp, "%d %s %s %d %d %d\n",
                books[i].id,
                books[i].title,
                books[i].member,
                books[i].issue_date.day,
                books[i].issue_date.month,
                books[i].issue_date.year);

        if (strcmp(books[i].member, "-") == 0)
        {
            strcpy(books[i].member, "");
        }
    }

    fclose(fp);

    printf("Register saved successfully!\n");
}

// Task 2: Load register
void load_register()
{
    FILE *fp;
    int i = 0;

    fp = fopen("library.txt", "r");

    if (fp == NULL)
    {
        printf("No previous record found. Using default books.\n");
        return;
    }

    while (i < 8 &&
           fscanf(fp, "%d %29s %29s %d %d %d",
                  &books[i].id,
                  books[i].title,
                  books[i].member,
                  &books[i].issue_date.day,
                  &books[i].issue_date.month,
                  &books[i].issue_date.year) == 6)
    {
        if (strcmp(books[i].member, "-") == 0)
        {
            strcpy(books[i].member, "");
        }

        i++;
    }

    fclose(fp);

    printf("Register loaded successfully!\n");
}

// Task 3: Add activity to log
void add_log(char action[], int id, int day, int month, int year)
{
    FILE *fp;

    fp = fopen("library_log.txt", "a");

    if (fp == NULL)
    {
        printf("Log file cannot be opened!\n");
        return;
    }

    fprintf(fp, "%s %d %02d/%02d/%04d\n",
            action, id, day, month, year);

    fclose(fp);
}

// Show register
void show_register()
{
    int i;

    printf("\nLIBRARY REGISTER\n");
    printf("ID\tTitle\t\t\tMember\t\tDate\n");

    for (i = 0; i < 8; i++)
    {
        printf("%d\t%s\t\t", books[i].id, books[i].title);

        if (strlen(books[i].member) == 0)
        {
            printf("Available\n");
        }
        else
        {
            printf("%s\t\t%02d/%02d/%04d\n",
                   books[i].member,
                   books[i].issue_date.day,
                   books[i].issue_date.month,
                   books[i].issue_date.year);
        }
    }
}

// Issue book
void issue_book()
{
    int id, i, found = 0;
    char name[30];
    int day, month, year;

    printf("Enter book ID: ");
    scanf("%d", &id);

    for (i = 0; i < 8; i++)
    {
        if (books[i].id == id)
        {
            found = 1;

            if (strlen(books[i].member) != 0)
            {
                printf("Book already issued!\n");
                return;
            }

            printf("Enter member name: ");
            scanf("%29s", name);

            printf("Enter date (dd mm yyyy): ");
            scanf("%d %d %d", &day, &month, &year);

            strcpy(books[i].member, name);

            books[i].issue_date.day = day;
            books[i].issue_date.month = month;
            books[i].issue_date.year = year;

            add_log("ISSUED", id, day, month, year);

            printf("Book issued successfully!\n");
            break;
        }
    }

    if (found == 0)
    {
        printf("No such book!\n");
    }
}

// Return book
void return_book()
{
    int id, i, found = 0;
    int day, month, year;

    printf("Enter book ID: ");
    scanf("%d", &id);

    for (i = 0; i < 8; i++)
    {
        if (books[i].id == id)
        {
            found = 1;

            if (strlen(books[i].member) == 0)
            {
                printf("Book is already available!\n");
                return;
            }

            printf("Enter return date (dd mm yyyy): ");
            scanf("%d %d %d", &day, &month, &year);

            strcpy(books[i].member, "");

            books[i].issue_date.day = 0;
            books[i].issue_date.month = 0;
            books[i].issue_date.year = 0;

            add_log("RETURNED", id, day, month, year);

            printf("Book returned successfully!\n");
            break;
        }
    }

    if (found == 0)
    {
        printf("No such book!\n");
    }
}

// Main function
int main()
{
    int choice;

    // Load previous records
    load_register();

    do
    {
        printf("\nLIBRARY MENU\n");
        printf("1. Issue Book\n");
        printf("2. Return Book\n");
        printf("3. Show Register\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            issue_book();
            break;

        case 2:
            return_book();
            break;

        case 3:
            show_register();
            break;

        case 4:
            save_register();
            printf("Thank you! Program closed.\n");
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
