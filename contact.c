#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>
#include <stdbool.h>


void listContacts(AddressBook *addressBook)
{
    /* Show a simple heading for the list screen */
    printf("\n+-----------------------------------------------------------------------+\n");
    printf("|                            ALL CONTACTS                               |\n");
    printf("+-----------------------------------------------------------------------+\n");

    //Print table header.
    printf("%-6s %-20s %-20s %-25s\n", "No.", "Name", "Number", "Email");
    printf("+-----------------------------------------------------------------------+\n");

    //Print all contacts one by one.
    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("%-6d %-20s %-20s %-25s\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    printf("+-----------------------------------------------------------------------+\n");
    printf("Press Enter to go back to Menu...");
    while (getchar() != '\n'); // clear leftover input/newline from previous scanf
    getchar();                  // wait for the user to press Enter
}


void initialize(AddressBook *addressBook)
{
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);

}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

void createContact(AddressBook *addressBook)
{
    /* Show the heading for create contact */
    printf("\n+-----------------------------------------------------------------------+\n");
    printf("|                    CREATE CONTACT                      |\n");
    printf("+-----------------------------------------------------------------------+\n");

    /* First check if we still have space to add a new contact */
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full. Cannot add more contacts.\n");
        printf("+-----------------------------------------------------------------------+\n");
        return;
    }

    /*Temporary Variables for Name, Phone Number and E-mail*/
    char temp_name[50] = {0};  //Temporary variable to store user input name.
    char temp_phone[20] = {0}; //Temporary variable to store user input phone number.
    char temp_email[50] = {0}; //Temporary variable to store user input email.
    int i;


    //If Invalid name is Entered by the User,Function will continue to ask for Valid name using goto statement.
name:
    /* Take the name from the user */
    printf("Enter name:\n");
    scanf(" %49[^\n]", temp_name);

    /* Name should start with a capital letter */
    if (!isupper((unsigned char)temp_name[0])) {
        printf("Invalid: Name should start with capital letter\n");
        goto name;
    }

    /* Check that the name has only letters, spaces, or dots */
    for (i = 0; temp_name[i] != '\0'; i++) {
        if (!isalpha((unsigned char)temp_name[i]) &&
            temp_name[i] != ' ' && temp_name[i] != '.') {
            printf("Invalid Name Format\n");
            goto name;
            break;
        }
    }

    //If Invalid E-mail is Entered by the User,Function will continue to ask for Valid E-mail using goto statement.
email:
    /* Take the email from the user */
    printf("Enter E-mail:\n");
    scanf(" %49[^\n]", temp_email);

    /* Email must end with @gmail.com */
    char *ptr = strstr(temp_email, "@gmail.com");
    if (ptr == NULL || ptr == temp_email || strcmp(ptr, "@gmail.com") != 0) {
        printf("Invalid: Email must end with @gmail.com\n");
        goto email;
    }

    /* Check the part before @gmail.com */
    for (i = 0; &temp_email[i] != ptr; i++) {
        /* Upper case letters are not allowed in the email */
        if (isupper((unsigned char)temp_email[i])) {
            printf("Invalid: Email can't be Upper Case\n");
            goto email;
            break;
        }
        /* If we find another '@', that means it was entered twice */
        if (temp_email[i] == '@') {
            printf("Invalid '@' twice\n");
            goto email;
        }
    }

    //Function to check and Print ERROR,if E-mail entered is duplicate.
    for(int i = 0 ; i<addressBook->contactCount;i++){
        if(!strcmp(addressBook->contacts[i].email,temp_email)){
            printf("ERROR: Duplicate E-mail..\n");
            goto email;
            break;
        }
    }


//If Invalid Phone Number is Entered by the User,Function will continue to ask for Valid Number using goto statement.
phone:
    /* Take the phone number from the user */
    printf("Enter phone number:\n");
    scanf(" %19[^\n]", temp_phone);

    /* Phone number should contain only digits */
    for (i = 0; temp_phone[i] != '\0'; i++) {
        if (!isdigit((unsigned char)temp_phone[i])) {
            printf("Invalid: Number should only contain digits.\n");
            goto phone;
            break;
        }
    }

    /* Length Rule */
    if (strlen(temp_phone) > 10 || strlen(temp_phone)<10) {
        printf("Invalid: Number should be exactly 10 digits.\n");
        goto phone;
    }

    /*Function to check and print ERROR,if Duplicate Phone Number.*/

    for(int i = 0 ; i<addressBook->contactCount;i++){
    if(!strcmp(addressBook->contacts[i].phone,temp_phone)){
        printf("ERROR: Duplicate Phone Number..\n");
        printf("Renter Number\n");
        goto phone;
        break;
        }
    }

    /* Copy the valid details from Temporary into the address book */
    strcpy(addressBook->contacts[addressBook->contactCount].name, temp_name);
    strcpy(addressBook->contacts[addressBook->contactCount].email, temp_email);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, temp_phone);
    addressBook->contactCount++;

    printf("Press Enter to go back to Menu...");
    while (getchar() != '\n'); // clear leftover input/newline from previous scanf
    getchar();                  // wait for the user to press Enter
}

void searchContact(AddressBook *addressBook)
{

    if (addressBook->contactCount == 0) {
        printf("\n+-----------------------------------------------------------------------+\n");
        printf("|                    SEARCH CONTACT                      |\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Contact list is empty, please insert a contact first.\n\n");
        return;
    }

    int choice = 0;

    do {
        printf("\n+-----------------------------------------------------------------------+\n");
        printf("|                    SEARCH CONTACT                      |\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Search Contact By:\n");
        printf("1. Name\n");
        printf("2. Phone number\n");
        printf("3. Email\n");
        printf("4. Exit\n");

        printf("+-----------------------------------------------------------------------+\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input: Please enter a valid Number!\n");
            printf("+-----------------------------------------------------------------------+\n");

            /* Clear the wrong input from buffer */
            while (getchar() != '\n');

            choice = 0;
            continue;
        }

        switch (choice) {

            case 1: {
                // Execute this case if user selected to search by Name.
                int contact_num = 0; //Variable to count duplicate names (so we can print Sr.no).
                char temp_name[50] = {0}; //Temporary variable to store the name entered by user.

                /*User Input with Prompting Message*/
                printf("Enter Name:\n");
                scanf(" %49[^\n]", temp_name);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]

                /* Check every contact and print the ones that match */
                for (int j = 0; j < addressBook->contactCount; j++) {

                    if (strcmp(addressBook->contacts[j].name, temp_name) == 0) {

                        if (contact_num == 0) {
                            printf("+-----------------------------------------------------------------------+\n");
                            printf("%-6s %-20s %-20s %-25s\n",
                                   "No.", "Name", "Number", "Email");
                            printf("+-----------------------------------------------------------------------+\n");
                        }

                        found = true;
                        contact_num++;

                        printf("%-6d %-20s %-20s %-25s\n",
                               contact_num,
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                    }
                }

                //When the Contact is Found print closing border.
                if (found)
                    printf("+-----------------------------------------------------------------------+\n");

                //When the contact is not found,print that the contact is not found.
                if (!found)
                    printf("Contact Not Found\n");

                break;
            }

            case 2: {
                // Execute this case if user selected to search by Phone number.
                char temp_phone[20] = {0}; //Temporary variable to store user Input Phone Number.

                /*User Input with Prompting Message*/
                printf("Enter Phone number:\n");
                scanf(" %19[^\n]", temp_phone);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]

                /* Look for the contact with the same phone number */
                for (int j = 0; j < addressBook->contactCount; j++) {

                    if (strcmp(addressBook->contacts[j].phone, temp_phone) == 0) {

                        found = true;

                        printf("Contact Found:\n");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               "Name", "Number", "Email");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                        printf("+-----------------------------------------------------------------------+\n");
                    }
                }

                if (!found)
                    printf("Contact Not Found\n");

                break;
            }

            case 3: {
                // Execute this case if user selected to search by Email.
                char temp_email[50] = {0}; //Temporary variable for searching user Input Email.

                /*User Input with Prompting Message*/
                printf("Enter Email:\n");
                scanf(" %49[^\n]", temp_email);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]

                /* Look for the contact with the same email */
                for (int j = 0; j < addressBook->contactCount; j++) {

                    if (strcmp(addressBook->contacts[j].email, temp_email) == 0) {

                        found = true;

                        printf("Contact Found:\n");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               "Name", "Number", "Email");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                        printf("+-----------------------------------------------------------------------+\n");
                    }
                }

                //When the contact is not found,print that the contact is not found.
                if (!found){
                    printf("\n+-----------------------------------------------------------------------+\n"); 
                    printf("Contact Not Found\n");
                };

                break;
            }

            case 4:
                // Execute this case if user selected to exit the search menu.
                printf("Exiting...\n");
                return;

            default:
                // Execute this case if user entered an invalid search option. 
                printf("Invalid Input\n");
                break;
        }
   
    printf("Press Enter to Return to Search......");
    while (getchar() != '\n'); // clear leftover input/newline from previous scanf
    getchar();                  // wait for the user to press Enter

    } while (choice != 4);

}

void editContact(AddressBook *addressBook)
{
    /* If no contacts are there, nothing to edit */
    if (addressBook->contactCount == 0) {
        printf("\n+-----------------------------------------------------------------------+\n");
        printf("|                     EDIT CONTACT                       |\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Contact list is empty, please insert a contact first.\n\n");
        return;
    }

    int choice = 0;
    do {
        printf("\n+-----------------------------------------------------------------------+\n");
        printf("|                     EDIT CONTACT                       |\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Search contact to edit By:\n");
        printf("1.Name\n");
        printf("2.Phone\n");
        printf("3.E-Mail\n");
        printf("4.Exit\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            choice = 0;
            printf("Invalid Input,Please Enter Valid Number.\n");
            printf("+-----------------------------------------------------------------------+\n");

            /* Clear wrong input so scanf does not keep reading it again */
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                // Execute this case if user selected to edit by Name.
                int dup_count = 0; //To count how many contacts have same name.
                int arr_idx[100] = {0}; //To store index of matched contacts.
                char temp_name[50] = {0}; //Temporary variable to store the name entered by user.

                /*User Input with Prompting Message*/
                printf("Enter Name:\n");
                scanf(" %49[^\n]", temp_name);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]
                int j = 0;

                /* Find all contacts that match this name */
                for (; j < addressBook->contactCount; j++) {
                    if (strcmp(addressBook->contacts[j].name, temp_name) == 0) {
                        found = true;

                        /* Print heading only for the first match */
                        if (!dup_count) {
                            printf("+-----------------------------------------------------------------------+\n");
                            printf("%-6s %-20s %-20s %-25s\n", "No.", "Name", "Number", "Email");
                            printf("+-----------------------------------------------------------------------+\n");
                        }
                        dup_count++;
                        arr_idx[dup_count - 1] = j;
                        printf("%-6d %-20s %-20s %-25s\n",
                               dup_count,
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                    }
                }
                if (found)
                    printf("+-----------------------------------------------------------------------+\n");
                if (!found)
                    printf("Contact Not Found\n");
                else {
                    int choice_for_edit = 0;
                    int choice_for_edit_contact = 0;

                    /* If more than one contact matched, ask which one to edit */
                    if (dup_count > 1) {
                    re_enter:
                        printf("Enter the contact number to Edit:\n");
                        if (scanf("%d", &choice_for_edit_contact) != 1) {
                            printf("Enter Valid Number:\n");
                            while (getchar() != '\n');
                            goto re_enter;
                        }
                        else if (choice_for_edit_contact < 1 || choice_for_edit_contact > dup_count) {
                            printf("Enter Number in Range:\n");
                            goto re_enter;
                        }
                        j = arr_idx[choice_for_edit_contact - 1];
                    } else {
                        j = arr_idx[0];
                    }
                    do {
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("Enter choice of field to Edit\n");
                        printf("1.Name\n");
                        printf("2.Phone Number\n");
                        printf("3.E-Mail\n");
                        printf("4.Exit\n");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("Enter your choice: ");
                        scanf("%d", &choice_for_edit);
                        switch (choice_for_edit) {
                            case 1: {
                                // Execute this case if user selected to edit Name.
                                char temp_name[50];
                                //If Invalid name is Entered by the User,Function will continue to ask for Valid name using goto statement.
                                name_edit1:
                                    /* Take the name from the user */
                                    printf("Enter new Name:\n");
                                    scanf(" %49[^\n]", temp_name);

                                    /* Name should start with a capital letter */
                                    if (!isupper((unsigned char)temp_name[0])) {
                                        printf("Invalid: Name should start with capital letter\n");
                                        goto name_edit1;
                                    }

                                    /* Check that the name has only letters, spaces, or dots */
                                    for (int i = 0; temp_name[i] != '\0'; i++) {
                                        if (!isalpha((unsigned char)temp_name[i]) &&
                                            temp_name[i] != ' ' && temp_name[i] != '.') {
                                            printf("Invalid Name Format\n");
                                            goto name_edit1;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].name, temp_name);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }
                            case 2: {
                                // Execute this case if user selected to edit Phone Number.
                                char temp_phone[20];
                                //If Invalid Phone Number is Entered by the User,Function will continue to ask for Valid Number using goto statement.
                                phone_edit1:
                                    /* Take the phone number from the user */
                                    printf("Enter new Number:\n");
                                    scanf(" %19[^\n]", temp_phone);

                                    /* Phone number should contain only digits */
                                    for (int i = 0; temp_phone[i] != '\0'; i++) {
                                        if (!isdigit((unsigned char)temp_phone[i])) {
                                            printf("Invalid: Number should only contain digits.\n");
                                            goto phone_edit1;
                                            break;
                                        }
                                    }

                                    /* Check that phone number is exactly 10 digits */
                                    if (strlen(temp_phone) > 10 || strlen(temp_phone) < 10) {
                                        printf("Invalid: Number should be exactly 10 digits.\n");
                                        goto phone_edit1;
                                    }

                                    //Function to check and Print ERROR,if Phone Number entered is duplicate.
                                    for (int i = 0; i < addressBook->contactCount; i++) {
                                        if (i == j) continue;
                                        if (!strcmp(addressBook->contacts[i].phone, temp_phone)) {
                                            printf("ERROR: Duplicate Phone Number..\n");
                                            goto phone_edit1;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].phone, temp_phone);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }
                            case 3: {
                                // Execute this case if user selected to edit E-Mail.
                                char temp_email[50];
                                //If Invalid E-mail is Entered by the User,Function will continue to ask for Valid E-mail using goto statement.
                                email_edit1:
                                    /* Take the email from the user */
                                    printf("Enter new E-Mail:\n");
                                    scanf(" %49[^\n]", temp_email);

                                    /* Email must end with @gmail.com */
                                    char *ptr = strstr(temp_email, "@gmail.com");
                                    if (ptr == NULL || ptr == temp_email || strcmp(ptr, "@gmail.com") != 0) {
                                        printf("Invalid: Email must end with @gmail.com\n");
                                        goto email_edit1;
                                    }

                                    /* Check the part before @gmail.com */
                                    for (int i = 0; &temp_email[i] != ptr; i++) {
                                        /* Upper case letters are not allowed in the email */
                                        if (isupper((unsigned char)temp_email[i])) {
                                            printf("Invalid: Email can't be Upper Case\n");
                                            goto email_edit1;
                                            break;
                                        }
                                        /* If we find another '@', that means it was entered twice */
                                        if (temp_email[i] == '@') {
                                            printf("Invalid '@' twice\n");
                                            goto email_edit1;
                                        }
                                    }

                                    //Function to check and Print ERROR,if E-mail entered is duplicate.
                                    for (int i = 0; i < addressBook->contactCount; i++) {
                                        if (i == j) continue;
                                        if (!strcmp(addressBook->contacts[i].email, temp_email)) {
                                            printf("ERROR: Duplicate E-mail..\n");
                                            goto email_edit1;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].email, temp_email);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }

                            default:
                                // Execute this case if user entered an invalid edit option.
                                printf("Invalid Input\n");
                                break;
                        }
                    } while (choice_for_edit != 4);
                }
                break;
            }

            case 2: {
                // Execute this case if user selected to edit by Phone number.
                char temp_phone[20] = {0}; //Temporary variable to store user Input Phone Number.

                /*User Input with Prompting Message*/
                printf("Enter Phone number:\n");
                scanf(" %19[^\n]", temp_phone);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]
                int j = 0;

                /* Search for the contact by phone number */
                for (; j < addressBook->contactCount; j++) {
                    if (strcmp(addressBook->contacts[j].phone, temp_phone) == 0) {
                        found = true;
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n", "Name", "Number", "Email");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                        printf("+-----------------------------------------------------------------------+\n");
                        break;
                    }
                }
                if (!found)
                    printf("Contact Not Found\n");
                else {
                    int choice_for_edit = 0;
                    do {
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("Enter choice of field to Edit\n");
                        printf("1.Name\n");
                        printf("2.Phone Number\n");
                        printf("3.E-Mail\n");
                        printf("4.Exit\n");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("Enter your choice: ");
                        scanf("%d", &choice_for_edit);
                        switch (choice_for_edit) {
                            case 1: {
                                // Execute this case if user selected to edit Name.
                                char temp_name[50];
                                //If Invalid name is Entered by the User,Function will continue to ask for Valid name using goto statement.
                                name_edit2:
                                    /* Take the name from the user */
                                    printf("Enter new Name:\n");
                                    scanf(" %49[^\n]", temp_name);

                                    /* Name should start with a capital letter */
                                    if (!isupper((unsigned char)temp_name[0])) {
                                        printf("Invalid: Name should start with capital letter\n");
                                        goto name_edit2;
                                    }

                                    /* Check that the name has only letters, spaces, or dots */
                                    for (int i = 0; temp_name[i] != '\0'; i++) {
                                        if (!isalpha((unsigned char)temp_name[i]) &&
                                            temp_name[i] != ' ' && temp_name[i] != '.') {
                                            printf("Invalid Name Format\n");
                                            goto name_edit2;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].name, temp_name);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }
                            case 2: {
                                // Execute this case if user selected to edit Phone Number.
                                char temp_phone[20];
                                //If Invalid Phone Number is Entered by the User,Function will continue to ask for Valid Number using goto statement.
                                phone_edit2:
                                    /* Take the phone number from the user */
                                    printf("Enter new Number:\n");
                                    scanf(" %19[^\n]", temp_phone);

                                    /* Phone number should contain only digits */
                                    for (int i = 0; temp_phone[i] != '\0'; i++) {
                                        if (!isdigit((unsigned char)temp_phone[i])) {
                                            printf("Invalid: Number should only contain digits.\n");
                                            goto phone_edit2;
                                            break;
                                        }
                                    }

                                    /* Check that phone number is exactly 10 digits */
                                    if (strlen(temp_phone) > 10 || strlen(temp_phone) < 10) {
                                        printf("Invalid: Number should be exactly 10 digits.\n");
                                        goto phone_edit2;
                                    }

                                    //Function to check and Print ERROR,if Phone Number entered is duplicate.
                                    for (int i = 0; i < addressBook->contactCount; i++) {
                                        if (i == j) continue;
                                        if (!strcmp(addressBook->contacts[i].phone, temp_phone)) {
                                            printf("ERROR: Duplicate Phone Number..\n");
                                            goto phone_edit2;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].phone, temp_phone);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }
                            case 3: {
                                // Execute this case if user selected to edit E-Mail.
                                char temp_email[50];
                                //If Invalid E-mail is Entered by the User,Function will continue to ask for Valid E-mail using goto statement.
                                email_edit2:
                                    /* Take the email from the user */
                                    printf("Enter new E-Mail:\n");
                                    scanf(" %49[^\n]", temp_email);

                                    /* Email must end with @gmail.com */
                                    char *ptr = strstr(temp_email, "@gmail.com");
                                    if (ptr == NULL || ptr == temp_email || strcmp(ptr, "@gmail.com") != 0) {
                                        printf("Invalid: Email must end with @gmail.com\n");
                                        goto email_edit2;
                                    }

                                    /* Check the part before @gmail.com */
                                    for (int i = 0; &temp_email[i] != ptr; i++) {
                                        /* Upper case letters are not allowed in the email */
                                        if (isupper((unsigned char)temp_email[i])) {
                                            printf("Invalid: Email can't be Upper Case\n");
                                            goto email_edit2;
                                            break;
                                        }
                                        /* If we find another '@', that means it was entered twice */
                                        if (temp_email[i] == '@') {
                                            printf("Invalid '@' twice\n");
                                            goto email_edit2;
                                        }
                                    }

                                    //Function to check and Print ERROR,if E-mail entered is duplicate.
                                    for (int i = 0; i < addressBook->contactCount; i++) {
                                        if (i == j) continue;
                                        if (!strcmp(addressBook->contacts[i].email, temp_email)) {
                                            printf("ERROR: Duplicate E-mail..\n");
                                            goto email_edit2;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].email, temp_email);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }

                            default:
                                // Execute this case if user entered an invalid edit option.
                                printf("Invalid Input\n");
                                break;
                        }
                    } while (choice_for_edit != 4);
                }
                break;
            }

            case 3: {
                // Execute this case if user selected to edit by Email.
                char temp_email[50] = {0}; //Temporary variable to store user Input E-mail.

                /*User Input with Prompting Message*/
                printf("Enter Email:\n");
                scanf(" %49[^\n]", temp_email);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]
                int j = 0;

                /* Search for the contact by email */
                for (; j < addressBook->contactCount; j++) {
                    if (strcmp(addressBook->contacts[j].email, temp_email) == 0) {
                        found = true;
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n", "Name", "Number", "Email");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                        printf("+-----------------------------------------------------------------------+\n");
                        break;
                    }
                }
                if (!found)
                    printf("Contact Not Found\n");
                else {
                    int choice_for_edit = 0;
                    do {
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("Enter choice of field to Edit\n");
                        printf("1.Name\n");
                        printf("2.Phone Number\n");
                        printf("3.E-Mail\n");
                        printf("4.Exit\n");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("Enter your choice: ");
                        scanf("%d", &choice_for_edit);
                        switch (choice_for_edit) {
                            case 1: {
                                // Execute this case if user selected to edit Name.
                                char temp_name[50];
                                //If Invalid name is Entered by the User,Function will continue to ask for Valid name using goto statement.
                                name:
                                    /* Take the name from the user */
                                    printf("Enter new Name:\n");
                                    scanf(" %49[^\n]", temp_name);

                                    /* Name should start with a capital letter */
                                    if (!isupper((unsigned char)temp_name[0])) {
                                        printf("Invalid: Name should start with capital letter\n");
                                        goto name;
                                    }

                                    /* Check that the name has only letters, spaces, or dots */
                                    for (int i = 0; temp_name[i] != '\0'; i++) {
                                        if (!isalpha((unsigned char)temp_name[i]) &&
                                            temp_name[i] != ' ' && temp_name[i] != '.') {
                                            printf("Invalid Name Format\n");
                                            goto name;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].name, temp_name);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }
                            case 2: {
                                // Execute this case if user selected to edit Phone Number.
                                char temp_phone[20];
                                //If Invalid Phone Number is Entered by the User,Function will continue to ask for Valid Number using goto statement.
                                phone:
                                    /* Take the phone number from the user */
                                    printf("Enter new Number:\n");
                                    scanf(" %19[^\n]", temp_phone);

                                    /* Phone number should contain only digits */
                                    for (int i = 0; temp_phone[i] != '\0'; i++) {
                                        if (!isdigit((unsigned char)temp_phone[i])) {
                                            printf("Invalid: Number should only contain digits.\n");
                                            goto phone;
                                            break;
                                        }
                                    }

                                    /* Check that phone number is exactly 10 digits */
                                    if (strlen(temp_phone) > 10 || strlen(temp_phone) < 10) {
                                        printf("Invalid: Number should be exactly 10 digits.\n");
                                        goto phone;
                                    }

                                    //Function to check and Print ERROR,if Phone Number entered is duplicate.
                                    for (int i = 0; i < addressBook->contactCount; i++) {
                                        if (i == j) continue;
                                        if (!strcmp(addressBook->contacts[i].phone, temp_phone)) {
                                            printf("ERROR: Duplicate Phone Number..\n");
                                            goto phone;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].phone, temp_phone);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }
                            case 3: {
                                // Execute this case if user selected to edit E-Mail.
                                char temp_email[50];
                                //If Invalid E-mail is Entered by the User,Function will continue to ask for Valid E-mail using goto statement.
                                email:
                                    /* Take the email from the user */
                                    printf("Enter new E-Mail:\n");
                                    scanf(" %49[^\n]", temp_email);

                                    /* Email must end with @gmail.com */
                                    char *ptr = strstr(temp_email, "@gmail.com");
                                    if (ptr == NULL || ptr == temp_email || strcmp(ptr, "@gmail.com") != 0) {
                                        printf("Invalid: Email must end with @gmail.com\n");
                                        goto email;
                                    }

                                    /* Check the part before @gmail.com */
                                    for (int i = 0; &temp_email[i] != ptr; i++) {
                                        /* Upper case letters are not allowed in the email */
                                        if (isupper((unsigned char)temp_email[i])) {
                                            printf("Invalid: Email can't be Upper Case\n");
                                            goto email;
                                            break;
                                        }
                                        /* If we find another '@', that means it was entered twice */
                                        if (temp_email[i] == '@') {
                                            printf("Invalid '@' twice\n");
                                            goto email;
                                        }
                                    }

                                    //Function to check and Print ERROR,if E-mail entered is duplicate.
                                    for (int i = 0; i < addressBook->contactCount; i++) {
                                        if (i == j) continue;
                                        if (!strcmp(addressBook->contacts[i].email, temp_email)) {
                                            printf("ERROR: Duplicate E-mail..\n");
                                            goto email;
                                            break;
                                        }
                                    }
                                strcpy(addressBook->contacts[j].email, temp_email);
                                printf("Contact Edited Successfully\n");
                                choice_for_edit = 4;
                                break;
                            }

                            default:
                                // Execute this case if user entered an invalid edit option.
                                printf("Invalid Input\n");
                                break;
                        }
                    } while (choice_for_edit != 4);
                }
                break;
            }

            case 4:
                // Execute this case if user selected to exit the edit menu.
                printf("Exiting...\n");
                return;

            default: {
                // Execute this case if user entered an invalid edit option.
                printf("Invalid Input\n");
                break;
            }
        }
    printf("Press Enter to Edit Contact......");
    while (getchar() != '\n'); // clear leftover input/newline from previous scanf
    getchar();                  // wait for the user to press Enter
    printf("+-----------------------------------------------------------------------+\n");

        
    } while (choice != 4);
}

void deleteContact(AddressBook *addressBook)
{
    /* If there is nothing in the list, we cannot delete anything */
    if (addressBook->contactCount == 0) {
        printf("\n+-----------------------------------------------------------------------+\n");
        printf("|                         DELETE CONTACT                                |\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Contact list is empty, please insert a contact first.\n\n");
        return;
    }

    int choice = 0;
    do {
        printf("\n+-----------------------------------------------------------------------+\n");
        printf("|                         DELETE CONTACT                                |\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Search Contact By:\n");
        printf("1. Name\n");
        printf("2. Phone number\n");
        printf("3. Email\n");
        printf("4. Exit\n");
        printf("+-----------------------------------------------------------------------+\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid Input: Please enter a valid Number!\n");
            printf("+-----------------------------------------------------------------------+\n");

            /* Clear the wrong input from buffer */
            while (getchar() != '\n');

            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: {
                // Execute this case if user selected to delete by Name.
                int dup_count = 0; //To count how many contacts have same name.
                int arr_idx[100] = {0}; //To store index of matched contacts.
                char temp_name[50] = {0}; //Temporary variable to store the name entered by user.

                /*User Input with Prompting Message*/
                printf("Enter Name:\n");
                scanf(" %49[^\n]", temp_name);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]
                int j = 0;

                /* Find all matching contacts by name */
                for (; j < addressBook->contactCount; j++) {
                    if (strcmp(addressBook->contacts[j].name, temp_name) == 0) {
                        found = true;
                        if (!dup_count) {
                            printf("+-----------------------------------------------------------------------+\n");
                            printf("%-6s %-20s %-20s %-25s\n", "No.", "Name", "Number", "Email");
                            printf("+-----------------------------------------------------------------------+\n");
                        }
                        dup_count++;
                        arr_idx[dup_count - 1] = j;
                        printf("%-6d %-20s %-20s %-25s\n",
                               dup_count,
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                    }
                }
                if (found)
                    printf("+-----------------------------------------------------------------------+\n");
                if (!found)
                    printf("Contact Not Found\n");
                else {
                    int choice_for_edit_contact = 0;

                    /* If duplicates are there, ask which one to delete */
                    if (dup_count > 1) {
                    //Keep asking until the user enters a valid contact number from the list.
                    re_enter:
                        printf("Enter the contact number to Delete:\n");
                        if (scanf("%d", &choice_for_edit_contact) != 1) {
                            printf("Enter Valid Number:\n");
                            while (getchar() != '\n');
                            goto re_enter;
                        }
                        else if (choice_for_edit_contact < 1 || choice_for_edit_contact > dup_count) {
                            printf("Enter Number in Range:\n");
                            goto re_enter;
                        }
                        j = arr_idx[choice_for_edit_contact - 1];
                    } else {
                        j = arr_idx[0];
                    }

                    char ch;
                    bool proceed = false;
                    bool valid = false;
                    do {
                        printf("Do you want to delete the Contact[Y/N]\n");
                        scanf(" %c", &ch);
                        if (ch == 'Y' || ch == 'y') {
                            proceed = true;
                            valid = true;
                        } else if (ch == 'N' || ch == 'n') {
                            proceed = false;
                            valid = true;
                        } else {
                            printf("Invalid Input.\n");
                        }
                    } while (!valid);

                    if (proceed) {
                        for (int i = j; i < addressBook->contactCount - 1; i++) {
                            addressBook->contacts[i] = addressBook->contacts[i + 1];
                        }
                        addressBook->contactCount--;
                        printf("Contact Deleted Successfully.\n");
                    }
                }
                break;
            }

            case 2: {
                // Execute this case if user selected to delete by Phone number.
                char temp_phone[20] = {0}; //Temporary variable to store user Input Phone Number.

                /*User Input with Prompting Message*/
                printf("Enter Phone number:\n");
                scanf(" %19[^\n]", temp_phone);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]
                int j = 0;

                /* Search for the contact by phone number */
                for (; j < addressBook->contactCount; j++) {
                    if (strcmp(addressBook->contacts[j].phone, temp_phone) == 0) {
                        found = true;
                        printf("Contact Found:\n");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n", "Name", "Number", "Email");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                        printf("+-----------------------------------------------------------------------+\n");
                        break;
                    }
                }
                if (!found)
                    printf("Contact Not Found\n");
                else {
                    char ch;
                    bool proceed = false;
                    bool valid = false;
                    do {
                        printf("Do you want to delete the Contact[Y/N]\n");
                        scanf(" %c", &ch);
                        if (ch == 'Y' || ch == 'y') {
                            proceed = true;
                            valid = true;
                        } else if (ch == 'N' || ch == 'n') {
                            proceed = false;
                            valid = true;
                        } else {
                            printf("Invalid Input.\n");
                        }
                    } while (!valid);

                    if (proceed) {
                        for (int i = j; i < addressBook->contactCount - 1; i++) {
                            addressBook->contacts[i] = addressBook->contacts[i + 1];
                        }
                        addressBook->contactCount--;
                        printf("Contact Deleted Successfully.\n");
                    }
                }
                break;
            }

            case 3: {
                // Execute this case if user selected to delete by Email.
                char temp_email[50] = {0}; //Temporary variable to store user Input E-mail.

                /*User Input with Prompting Message*/
                printf("Enter Email:\n");
                scanf(" %49[^\n]", temp_email);

                bool found = false; //Flag[if true-->contact found,else-->contact not found]
                int j = 0;

                /* Search for the contact by email */
                for (; j < addressBook->contactCount; j++) {
                    if (strcmp(addressBook->contacts[j].email, temp_email) == 0) {
                        found = true;
                        printf("Contact Found:\n");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n", "Name", "Number", "Email");
                        printf("+-----------------------------------------------------------------------+\n");
                        printf("%-20s %-20s %-25s\n",
                               addressBook->contacts[j].name,
                               addressBook->contacts[j].phone,
                               addressBook->contacts[j].email);
                        printf("+-----------------------------------------------------------------------+\n");
                        break;
                    }
                }
                if (!found)
                    printf("Contact Not Found\n");
                else {
                    char ch;
                    bool proceed = false;
                    bool valid = false;
                    do {
                        printf("Do you want to delete the Contact[Y/N]\n");
                        scanf(" %c", &ch);
                        if (ch == 'Y' || ch == 'y') {
                            proceed = true;
                            valid = true;
                        } else if (ch == 'N' || ch == 'n') {
                            proceed = false;
                            valid = true;
                        } else {
                            printf("Invalid Input.\n");
                        }
                    } while (!valid);

                    if (proceed) {
                        for (int i = j; i < addressBook->contactCount - 1; i++) {
                            addressBook->contacts[i] = addressBook->contacts[i + 1];
                        }
                        addressBook->contactCount--;
                        printf("Contact Deleted Successfully.\n");
                    }
                }
                break;
            }

            case 4:
                // Execute this case if user selected to exit the delete menu.
                printf("Exiting...\n");
                return;

            default: {
                // Execute this case if user entered an invalid delete option.
                printf("Invalid Input\n");
                break;
            }
        }

    printf("Press Enter to Return to Delete Contact");
    while (getchar() != '\n');
    getchar();
    printf("+-----------------------------------------------------------------------+\n");
    } while (choice != 4);
}
