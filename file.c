#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {

    /* Show the heading for save contact */
    printf("\n+--------------------------------------------------------+\n");
    printf("|                  SAVE CONTACT TO FILE                  |\n");
    printf("+--------------------------------------------------------+\n");

    FILE *fptr;
    fptr = fopen("Contacts.txt", "w"); //Open the file in write mode.
    if (fptr == NULL) {
        printf("Error: Could not open file for saving.\n");
        return;
    }

    //First line stores how many contacts are saved.
    fprintf(fptr, "%d\n", addressBook->contactCount);

    //Save each contact in name,phone,email format.
    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fptr); //Close the file after saving.
}

void loadContactsFromFile(AddressBook *addressBook) {

    FILE *fptr = fopen("Contacts.txt", "r"); //Open the file in read mode.
    if (fptr == NULL) {
        return; //No saved file yet, so start with empty contact list.
    }

    int count = 0;
    fscanf(fptr, "%d", &count); //Read how many contacts were saved.

    addressBook->contactCount = 0;
    for (int i = 0; i < count && i < MAX_CONTACTS; i++) {
        //Read one contact line in the same format we saved: name,phone,email
        if (fscanf(fptr, " %49[^,],%19[^,],%49[^\n]",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email) == 3) {
            addressBook->contactCount++;
        }
    }

    fclose(fptr); //Close the file after loading.
}