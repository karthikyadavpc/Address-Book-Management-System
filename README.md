# Address Book Management System

## Overview
This is a C program that implements an address book management system. It allows users to create, search, edit, delete, and list contacts. Every field is validated on entry, and contacts are stored in a text file so they persist between program runs.

## Features
- **Create Contact**: Add new contacts with name, phone number, and email, with full validation and duplicate checking
- **Search Contact**: Search contacts by name, phone, or email (partial matches supported)
- **Edit Contact**: Find a contact by name/phone/email, choose which record if multiple match, and update a field (re-validated the same way as creating a contact)
- **Delete Contact**: Find a contact by name/phone/email, choose the record if multiple match, and confirm before deleting
- **List Contacts**: View all contacts in a formatted table, sorted by name, phone, or email
- **Data Persistence**: Contacts are automatically saved to and loaded from a text file
- **Exit Option**: Every menu (Search, Edit, Delete) includes an option to exit back to the main menu
- **Invalid Input Handling**: Invalid menu choices display a clear error message instead of crashing or exiting

## Data Validation

### Name
- Must contain at least 3 characters
- Only alphabets (A-Z, a-z) and spaces are allowed
- Numbers are not allowed
- Symbols are not allowed
- Shows the specific reason for failure (e.g. "Numbers are not allowed in the name")

### Phone Number
- Must contain exactly 10 digits
- The first digit must be between 6 and 9
- Only digits are allowed (no letters or symbols)
- Must be unique across all contacts

### Email ID
- Only lowercase letters and digits are allowed
- Must contain exactly one '@' symbol
- Must contain exactly one '.' (dot), and it must appear after the '@'
- At least one character is required between '@' and '.'
- Must end exactly in `.com` with no extra characters after it
- Must be unique across all contacts

## File Structure
```
address-book/
├── contacts.txt          # Data file storing contacts (created automatically)
├── contact.c             # Core contact management functions
├── contact.h              # Header file with structures and prototypes
├── file.c                # File I/O operations (save/load)
├── file.h                 # File operation prototypes
├── main.c                 # Main program and menu
├── populate.c             # Sample/dummy contact data (used only if no saved file exists)
└── populate.h              # Header for populate functions
```

## How to Use
1. Compile the program:
   ```bash
   gcc *.c 
   ```
2. Run the executable:
   ```bash
   ./a.out
   ```
3. Use the menu to manage your contacts:
   ```
   Address Book Menu:
   1. Create contact
   2. Search contact
   3. Edit contact
   4. Delete contact
   5. List all contacts
   6. Exit
   ```

## Data File Format
Contacts are stored in `contacts.csv` with the following comma-separated format:
```
name,phone,email
John Doe,9876543210,johndoe@gmail.com
Alice Smith,8123456789,alicesmith@gmail.com
```

## Notes
- The program handles up to 100 contacts (`MAX_CONTACTS`, configurable in `contact.h`)
- Search matches are partial (e.g. searching "dee" finds "Deekshith")
- The program automatically loads existing contacts on startup and saves on exit

## Author
Deekshith Patel C

