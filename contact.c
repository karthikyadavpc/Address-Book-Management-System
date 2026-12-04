#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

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


// Displays all contacts sorted by name, phone, or email using bubble sort based on sortCriteria
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    switch(sortCriteria)
    {
        case 1: printf("Sorting based on name : \n");
        // Bubble sort: repeatedly compare each contact with its neighbour and
        // swap them if they are in the wrong order, until the whole list is sorted
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0) //strcmp compares two strings and returns 0 if equal, negative if a < b, positive if a > b
                {
                    // swap the two contacts using a temporary variable
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
          printf("============================================================================\n");
        printf(" %-5s | %-25s | %-12s | %-30s \n", "No", "Name", "Phone", "Email");
        printf("----------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf(" %-5d | %-25s | %-12s | %-30s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        printf("=============================================================================\n");
        break;

         case 2: printf("Sorting based on phone : \n");
         // same bubble sort idea as above, comparing phone numbers
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        printf("============================================================================\n");
        printf(" %-5s | %-25s | %-12s | %-30s \n", "No", "Name", "Phone", "Email");
        printf("----------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf(" %-5d | %-25s | %-12s | %-30s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        printf("=============================================================================\n");
        break;

         case 3: printf("Sorting based on Email : \n");
         // same bubble sort idea again, comparing emails
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0;j<addressBook->contactCount-i-1;j++)
            {
                if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
         printf("============================================================================\n");
        printf(" %-5s | %-25s | %-12s | %-30s \n", "No", "Name", "Phone", "Email");
        printf("----------------------------------------------------------------------------\n");
        for(int i=0;i<addressBook->contactCount;i++)
        {
            printf(" %-5d | %-25s | %-12s | %-30s \n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
        printf("=============================================================================\n");
        break;
        default: 
        printf("Invalid sort criteria\n");
    } 
}

// Sets up the address book when the program starts by loading saved contacts from file
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}
// Saves all contacts to file and exits the program
void saveAndExit(AddressBook *addressBook) {

    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// ----------------------------------- CREATE CONTACTS ---------------------------------------------------------------------------
// Adds a new contact after validating name, phone and email, and checking for duplicates
void createContact(AddressBook *addressBook)
{
    Contact newContact;
    int i;
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }

    // Name input and validation
    getchar();  // clear leftover newline from the menu choice, only needed ONCE

    while (1) {
        printf("Enter Name: ");
       
        fgets(newContact.name, sizeof(newContact.name), stdin); // fgets() reads a full line (including spaces)
        newContact.name[strcspn(newContact.name, "\n")] = '\0'; // strcspn() returns the position (index) of the first '\n' found in str.

        int len = strlen(newContact.name);// strlen() returns the number of characters in str (not counting the '\0' at the end)

        if (len < 3) {
            printf("Error: Name must contain atleast 3 characters\n");
            continue;
        }

        int valid = 1;
        int hasDigit = 0;
        // walk through the name one character at a time and check each one
        for (i = 0; i < len; i++) {
            char ch = newContact.name[i];
            if (ch >= '0' && ch <= '9') {
                hasDigit = 1;
                valid = 0;
                break;
            }
            if (!((ch >= 'A' && ch <= 'Z') ||
                  (ch >= 'a' && ch <= 'z') ||
                   ch == ' ')) {
                valid = 0;
                break;
            }
        }

        if (valid) {
            break;
        }
         // give the specific reason: digit found vs some other symbol
        if (hasDigit) {
            printf("Error: Numbers are not allowed in the name\n");
        } else {
            printf("Error: Symbols are not allowed in the name\n");
        }
    }

    // Phone input and validation
    while (1) {
        printf("Enter Phone (10 digits): ");
        scanf("%s", newContact.phone);

        if (strlen(newContact.phone) != 10) {
            printf("Error: Phone number must contain exactly 10 digits\n");
            continue;
        }

        int allDigits = 1;
        for (i = 0; i < 10; i++) {
            if (newContact.phone[i] < '0' || newContact.phone[i] > '9') {
                allDigits = 0;
                break;
            }
        }
        if (!allDigits) {
            printf("Error: Other than Digits any other Character not allowed in phone number\n");
            continue;
        }
          // phone[0] is the very first digit typed; compare it directly against '6' and '9'
        if (newContact.phone[0] < '6' || newContact.phone[0] > '9') {
            printf("Error: First digit must be between 6 and 9\n");
            continue;
        }

        // check the number is unique
        int duplicate = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].phone, newContact.phone) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("Error: Phone number already exists\n");
            continue;
        }

        break;  // Valid phone
    }

    // Email input and validation
    while (1) {
        printf("Enter Email: ");
        scanf("%s", newContact.email);

        int len = strlen(newContact.email);
        int atCount = 0, dotCount = 0;
        int atLocation = -1, dotLocation = -1;// will store the INDEX (position) of @ and .
        int badChar = 0;
        
        // track where @ and . are located, and flag any character that isn't lowercase/digit
        for (i = 0; i < len; i++) {
            if (newContact.email[i] == '@') {
                atCount++;
                atLocation = i;
            } else if (newContact.email[i] == '.') {
                dotCount++;
                dotLocation = i;
            } else if (!((newContact.email[i] >= 'a' && newContact.email[i] <= 'z') ||
                         (newContact.email[i] >= '0' && newContact.email[i] <= '9'))) {
                badChar = 1;
            }
        }

        if (badChar)
           {
           printf("Error: Email ID contains only Lowercase letters and Digits\n");
             continue;
        }
        if(atLocation == 0)
         {
           printf("Error: Username missing before @\n");
            continue;
        } 

        if (atCount == 0) {
            printf("Error: Missing @\n");
            continue;
        }
        if (atCount > 1) {
            printf("Error: Multiple @ symbols are not allowed\n");
            continue;
        }
        if (dotCount != 1) {
            printf("Error: Email ID must contain exactly one . (dot)\n");
            continue;
        }
        if (dotLocation < atLocation) {
            printf("Error: The . (dot) must appear after @ symbol\n");
            continue;
        }
        if (dotLocation - atLocation <= 1) {
            printf("Error: Atleast one character required between @ and .(dot)\n");
            continue;
        }
        // everything from the dot onward must be exactly ".com", nothing extra
        if (strcmp(newContact.email + dotLocation, ".com") != 0) {
            printf("Error: Extra characters after the domain\n");
            continue;
        }

        int duplicate = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].email, newContact.email) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            printf("Error: Email already exists\n");
            continue;
        }

        break;  // Valid email
    }

    // Add contact
    addressBook->contacts[addressBook->contactCount++] = newContact;
    printf("Contact created successfully!\n");
}

// ------------------------------------- SEARCH CONTACTS ---------------------------------------------------------------------------------------
// Lets the user search contacts by name, phone or email
void searchContact(AddressBook *addressBook) 
{
    int choice, i, flag;
    char input[50];

    while (1) {
        printf("\nSearch by:\n");
        printf("1. Name\n2. Phone Number\n3. Email\n4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice.\n");
            while (getchar() != '\n');  // clear bad input
            continue;
        }
        getchar(); // clear newline left after the number

        if (choice == 4) {
            break;
        }

        if (choice < 1 || choice > 3) {
            printf("Invalid choice.\n");
            continue;
        }

        flag = 0;

        switch (choice)
        {
            case 1:
                printf("Enter name to search : ");
                scanf("%[^\n]", input); // reads everything up to the newline, spaces included

                for (i = 0; i < addressBook->contactCount; i++)
                {
                    // strstr looks for input anywhere inside the contact's name (partial match)
                    if (strstr(addressBook->contacts[i].name, input) != NULL)
                    {
                        if (flag == 0)
                            printf("\nMatching contacts:\n");

                        printf("\n--- Contact %d ---\n", flag + 1);
                        printf("Name : %s\n", addressBook->contacts[i].name);
                        printf("Phone: %s\n", addressBook->contacts[i].phone);
                        printf("Email: %s\n", addressBook->contacts[i].email);

                        flag++;
                    }
                }
                break;

            case 2:
                printf("Enter phone number to search : ");
                scanf("%s", input);

                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strstr(addressBook->contacts[i].phone, input) != NULL)
                    {
                        printf("\nContact found:\n");
                        printf("Name: %s\nPhone: %s\nEmail: %s\n",
                               addressBook->contacts[i].name,
                               addressBook->contacts[i].phone,
                               addressBook->contacts[i].email);
                        flag = 1;
                    }
                }
                break;

            case 3:
                printf("Enter email to search : ");
                scanf("%s", input);

                for (i = 0; i < addressBook->contactCount; i++)
                {
                    if (strstr(addressBook->contacts[i].email, input) != NULL)
                    {
                        printf("\nContact found:\n");
                        printf("Name: %s\nPhone: %s\nEmail: %s\n",
                               addressBook->contacts[i].name,
                               addressBook->contacts[i].phone,
                               addressBook->contacts[i].email);
                        flag = 1;
                    }
                }
                break;
        }

        if (flag == 0) {
            printf("Contact not found.\n");
        }
    }
}

// ----------------------------------- EDIT CONTACTS ---------------------------------------------------------------------------------------
// Lets the user find a contact by name, phone or email, and edit one of its fields after re-validating the new value
void editContact(AddressBook *addressBook)
{
    int choice;
    char searchTerm[50];

    while (1) {
        printf("\nSearch contact to edit by:\n");
        printf("1. Name\n2. Phone\n3. Email\n4. Exit\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar(); // clear newline

        if (choice == 4) 
            break;

        if (choice < 1 || choice > 3) {
            printf("Invalid choice.\n");
            continue;
        }

        printf("Enter the value to search: ");
        scanf("%49[^\n]", searchTerm);// %49[^\n] means: read up to 49 characters, stop at newline
         getchar(); // remove newline

        int matchedIndexes[100]; // will store the POSITIONS of every contact that matches
        int matchCount = 0;

        // Search for all matching contacts
        for (int i = 0; i < addressBook->contactCount; i++)
{
    if ((choice == 1 && strstr(addressBook->contacts[i].name, searchTerm) != NULL) ||
        (choice == 2 && strstr(addressBook->contacts[i].phone, searchTerm) != NULL) ||
        (choice == 3 && strstr(addressBook->contacts[i].email, searchTerm) != NULL))
    {
        // matchCount++ stores i at the current position, THEN increases matchCount by 1
        matchedIndexes[matchCount++] = i;
    }
}

        if (matchCount == 0) {
            printf("No matching contact found.\n");
            continue;
        }

        // If more than one match, show user choices
        int selected = 0;

        if (matchCount > 1) {
            printf("\nMultiple contacts found:\n");

            for (int i = 0; i < matchCount; i++) {
                int idx = matchedIndexes[i];
                printf("%d) Name: %s | Phone: %s | Email: %s\n",
                       i + 1,
                       addressBook->contacts[idx].name,
                       addressBook->contacts[idx].phone,
                       addressBook->contacts[idx].email);
            }

            printf("Enter the number of the contact you want to edit: ");
            scanf("%d", &selected);
            getchar();

            if (selected < 1 || selected > matchCount) {
                printf("Invalid selection.\n");
                continue;
            }

            selected -= 1; // convert to index
        }
        // matchedIndexes[selected] tells us WHICH position in the main contacts array to edit
        int indexToEdit = matchedIndexes[selected];
        printf("\nSelected Contact:\n");
        printf("Name : %s\n", addressBook->contacts[indexToEdit].name);
        printf("Phone: %s\n", addressBook->contacts[indexToEdit].phone);
        printf("Email: %s\n", addressBook->contacts[indexToEdit].email);

        int editChoice;
        printf("\nWhat do you want to edit?\n");
        printf("1. Name\n2. Phone\n3. Email\nEnter your choice: ");
        scanf("%d", &editChoice);
        getchar();// Remove the newline from the input buffer

        int i;

        if (editChoice == 1) {
            char newName[50];
            while (1) {
                printf("Enter new name: ");
                scanf("%49[^\n]", newName);
                getchar();   // Remove the newline from the input buffer

                int len = strlen(newName);
                if (len < 3) {
                    printf("Error: Name must contain atleast 3 characters\n");
                    continue;
                }

                int valid = 1, hasDigit = 0;
                for (i = 0; i < len; i++) {
                    char ch = newName[i];
                    if (ch >= '0' && ch <= '9') {
                        hasDigit = 1;
                        valid = 0;
                        break;
                    }
                    if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || ch == ' ')) {
                        valid = 0;
                        break;
                    }
                }

                if (valid) break;

                if (hasDigit) {
                    printf("Error: Numbers are not allowed in the name\n");
                } else {
                    printf("Error: Symbols are not allowed in the name\n");
                }
            }
            strcpy(addressBook->contacts[indexToEdit].name, newName);  // copy the new name into the contact
        }
        else if (editChoice == 2) {
            char newPhone[20];
            while (1) {
                printf("Enter new phone: ");
                scanf("%s", newPhone);

                if (strlen(newPhone) != 10) {
                    printf("Error: Phone number must contain exactly 10 digits\n");
                    continue;
                }

                int allDigits = 1;
                for (i = 0; i < 10; i++) {
                    if (newPhone[i] < '0' || newPhone[i] > '9') {
                        allDigits = 0;
                        break;
                    }
                }
                if (!allDigits) {
                    printf("Error: Other than Digits any other Character not allowed in phone number\n");
                    continue;
                }

                if (newPhone[0] < '6' || newPhone[0] > '9') {
                    printf("Error: First digit must be between 6 and 9\n");
                    continue;
                }

                int duplicate = 0;
                for (i = 0; i < addressBook->contactCount; i++) {
                    if (i != indexToEdit && strcmp(addressBook->contacts[i].phone, newPhone) == 0) {
                        duplicate = 1;
                        break;
                    }
                }
                // exclude the contact being edited so its own unchanged number isn't flagged
                if (duplicate) {
                    printf("Error: Phone number already exists\n");
                    continue;
                }

                break;
            }
            strcpy(addressBook->contacts[indexToEdit].phone, newPhone);  // copy the new name into the contact
        }
        else if (editChoice == 3) {
            char newEmail[50];
            while (1) {
                printf("Enter new email: ");
                scanf("%s", newEmail);

                int len = strlen(newEmail);
                int atCount = 0, dotCount = 0;
                int atLocation = -1, dotLocation = -1;
                int badChar = 0;

                for (i = 0; i < len; i++) {
                    if (newEmail[i] == '@') {
                        atCount++;
                        atLocation = i;
                    } else if (newEmail[i] == '.') {
                        dotCount++;
                        dotLocation = i;
                    } else if (!((newEmail[i] >= 'a' && newEmail[i] <= 'z') ||
                                 (newEmail[i] >= '0' && newEmail[i] <= '9'))) {
                        badChar = 1;
                    }
                }

                if (badChar) {
                    printf("Error: Email ID contain only Lowercase letters and Digits\n");
                    continue;
                }
                 if (atLocation == 0) {
                    printf("Error: Username missing before @\n");
                    continue;
                }
                if (atCount == 0) {
                    printf("Error: Missing @\n");
                    continue;
                }
                if (atCount > 1) {
                    printf("Error: Multiple @ symbols are not allowed\n");
                    continue;
                }
                if (dotCount != 1) {
                    printf("Error: Email ID must contain exactly one . (dot)\n");
                    continue;
                }
                if (dotLocation < atLocation) {
                    printf("Error: The . (dot) must appear after @ symbol\n");
                    continue;
                }
                if (dotLocation - atLocation <= 1) {
                    printf("Error: Atleast one character required between @ and .(dot)\n");
                    continue;
                }
                if (strcmp(newEmail + dotLocation, ".com") != 0) {
                    printf("Error: Extra characters after the domain\n");
                    continue;
                }

                int duplicate = 0;
                for (i = 0; i < addressBook->contactCount; i++) {
                    if (i != indexToEdit && strcmp(addressBook->contacts[i].email, newEmail) == 0) {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate) {
                    printf("Error: Email already exists\n");
                    continue;
                }

                break;
            }
            strcpy(addressBook->contacts[indexToEdit].email, newEmail);
        }
        else {
            printf("Invalid choice!\n");
            continue;
        }

        printf("Contact updated successfully!\n");
    }
}
// ------------------------------------ DELETE CONTACTS ---------------------------------------------------------------------------------------
// Lets the user find a contact by name, phone or email, and delete it after confirmation
void deleteContact(AddressBook *addressBook)
{
    int choice, i, confirm, selected;
    char searchTerm[50];
    int matchedIndexes[100];
    int matchCount;

    while (1) {
        printf("\nDelete by:\n1. Name\n2. Phone\n3. Email\n4. Exit\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar(); // clear leftover newline

        if (choice == 4) 
            break;
        if (choice < 1 || choice > 3) {
            printf("Invalid choice.\n");
            continue;
        }

        printf("Enter the value to delete: ");
         scanf("%49[^\n]", searchTerm);
          getchar();

        // find all contacts that match
        matchCount = 0;
        for (i = 0; i < addressBook->contactCount; i++) {
    if ((choice == 1 && strstr(addressBook->contacts[i].name, searchTerm)) ||
        (choice == 2 && strstr(addressBook->contacts[i].phone, searchTerm)) ||
        (choice == 3 && strstr(addressBook->contacts[i].email, searchTerm)))
    {
        matchedIndexes[matchCount++] = i;
    }
}

        if (matchCount == 0) {
            printf("Contact not found.\n");
            continue;
        }

        // if more than one match, let the user pick which one
        selected = matchedIndexes[0];
        if (matchCount > 1) {
            printf("\nMultiple contacts found:\n");
            for (i = 0; i < matchCount; i++) {
                printf("%d) Name: %s | Phone: %s | Email: %s\n", i + 1,
                       addressBook->contacts[matchedIndexes[i]].name,
                       addressBook->contacts[matchedIndexes[i]].phone,
                       addressBook->contacts[matchedIndexes[i]].email);
            }

            printf("Enter the number of the contact you want to delete: ");
            int pick;
            scanf("%d", &pick);
            getchar();

            if (pick < 1 || pick > matchCount) {
                printf("Invalid selection.\n");
                continue;
            }
            selected = matchedIndexes[pick - 1];
        }

        // confirm before deleting
        printf("\nName  : %s\n", addressBook->contacts[selected].name);
        printf("Phone : %s\n", addressBook->contacts[selected].phone);
        printf("Email : %s\n", addressBook->contacts[selected].email);
        printf("Are you sure you want to delete this contact? (1-Yes / 2-No): ");
        scanf("%d", &confirm);
        getchar();

        if (confirm != 1) {
            printf("Delete cancelled.\n");
            continue;
        }

        // shift every contact after the deleted one back by one position
        for (i = selected; i < addressBook->contactCount - 1; i++) {
            addressBook->contacts[i] = addressBook->contacts[i + 1];
        }
        addressBook->contactCount--;

        printf("Contact deleted successfully!\n");
    }
}