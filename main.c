#include <stdio.h>
#include "contact.h"

/*
 * ============================================================
 *  NAME         : Deekshith Patel C
 *  ID           : 26012_020
 *  START DATE   : [09-07-2026]
 *  END DATE     : [28-07-2026]
 *  PROJECT      : Address Book Management System
 *  DESCRIPTION  : A console-based C program to create, search,
 *                 edit, delete, and list contacts (Name, Phone,
 *                 Email) with full input validation and the
 *                 ability to save/load contacts from a file.
 *
 *  SAMPLE INPUT :
 *     Address Book Menu:
 *   1. Create contact
 *   2. Search contact
 *   3. Edit contact
 *   4. Delete contact
 *   5. List all contacts
 *   6. Exit
 *   Enter your choice: 1
 *   Enter Name: deekshith
 *   Enter Phone (10 digits): 8197865642
 *   Enter Email: deekshith@gmail.com
 *
 *  SAMPLE OUTPUT:
 *      Contact created successfully!
 * ============================================================
 */

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                 saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}
