#include <stdio.h>
#include "contact.h"
#include "file.h"
AddressBook addressBook; //Global structure variable so all functions can use the same contact list.

int main()
{
    int choice; //To store the menu option selected by the user.
    initialize(&addressBook);//Initialization to load the Contact from file.

    do {
        /* Show the main menu */
        printf("\n+--------------------------------------------------------+\n");
        printf("|                    ADDRESS BOOK MENU                   |\n");
        printf("+--------------------------------------------------------+\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("+--------------------------------------------------------+\n");
        printf("Enter your choice: "); //User Input with Prompting Message.
        scanf("%d", &choice);

        /* Choice decides which function to call */
        switch (choice) {
            case 1:
                // Execute this case if user selected Create contact.
                createContact(&addressBook);
                break;
            case 2:
                // Execute this case if user selected Search contact.
                searchContact(&addressBook);
                break;
            case 3:
                // Execute this case if user selected Edit contact.
                editContact(&addressBook);
                break;
            case 4:
                // Execute this case if user selected Delete contact.
                deleteContact(&addressBook);
                break;
            case 5:
                // Execute this case if user selected List all contacts.
                listContacts(&addressBook);
                break;
            case 6:
                // Execute this case if user selected Save contacts.
                saveContactsToFile(&addressBook);
                printf("Contacts saved.\n");
                break;
            case 7:
                // Execute this case if user selected Exit.
                saveContactsToFile(&addressBook); //Save contacts before exiting.
                printf("Saving and Exiting...\n");
                break;
            default:
                // Execute this case if user entered an invalid menu option.
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7); //Keep showing the menu until the user chooses Exit.

    return 0;
}
