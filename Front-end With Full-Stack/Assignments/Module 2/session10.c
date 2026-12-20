
#include <stdio.h>
#include <string.h>

int main()
{
    // 8 book titles
    char titles[8][30];

    strcpy(titles[0], "Ocean_Notes");
    strcpy(titles[1], "Dark_Forest");
    strcpy(titles[2], "Blue_Sky");
    strcpy(titles[3], "Magic_World");
    strcpy(titles[4], "Lost_Kingdom");
    strcpy(titles[5], "Golden_Dreams");
    strcpy(titles[6], "Silent_River");
    strcpy(titles[7], "Moon_Light");

    // Store member names who issued books
    char issued_to[8][30];

    // Make all shelves empty
    for (int i = 0; i < 8; i++)
    {
        issued_to[i][0] = '\0';
    }

    int choice;
    char search_title[30];
    char member[30];
    int found;

    // Display book titles and their lengths
    printf("LIBRARY BOOK LIST\n");

    for (int i = 0; i < 8; i++)
    {
        printf("%d. %s - Length: %d\n",
               i + 1, titles[i], (int)strlen(titles[i]));
    }

    do
    {
        printf("\nLIBRARY MENU\n");
        printf("1. Search Book\n");
        printf("2. Issue Book\n");
        printf("3. Return Book\n");
        printf("4. Show Register\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1 || choice == 2 || choice == 3)
        {
            printf("Enter book title: ");
            scanf("%29s", search_title);

            found = -1;

            // Search book using strcmp
            for (int i = 0; i < 8; i++)
            {
                if (strcmp(search_title, titles[i]) == 0)
                {
                    found = i;
                    break;
                }
            }

            if (found == -1)
            {
                printf("Not available\n");
            }
            else
            {
                printf("Found on shelf %d\n", found + 1);

                // Issue book
                if (choice == 2)
                {
                    if (strlen(issued_to[found]) == 0)
                    {
                        printf("Enter member name: ");
                        scanf("%29s", member);

                        strcpy(issued_to[found], member);

                        printf("Issued to %s\n", member);
                    }
                    else
                    {
                        printf("Already issued to %s\n",
                               issued_to[found]);
                    }
                }

                // Return book
                else if (choice == 3)
                {
                    if (strlen(issued_to[found]) > 0)
                    {
                        strcpy(issued_to[found], "");

                        printf("Book returned successfully\n");
                    }
                    else
                    {
                        printf("Book is already available\n");
                    }
                }
            }
        }

        // Show all books
        else if (choice == 4)
        {
            printf("\nLIBRARY REGISTER\n");

            for (int i = 0; i < 8; i++)
            {
                printf("%s - ", titles[i]);

                if (strlen(issued_to[i]) == 0)
                {
                    printf("Available\n");
                }
                else
                {
                    printf("Issued to %s\n", issued_to[i]);
                }
            }
        }

        else if (choice == 5)
        {
            printf("Thank you!\n");
        }

        else
        {
            printf("Invalid choice\n");
        }

    } while (choice != 5);

    return 0;
}
