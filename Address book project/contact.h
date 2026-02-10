#ifndef CONTACT_H
#define CONTACT_H

// Structure to store individual contact information
typedef struct Contact_data
{
    char Name[32];          // Contact's name 
    char Mobile_number[11]; // Contact's mobile number 
    char Mail_ID[35];       // Contact's email ID 
} Contacts;

// Structure to represent the entire address book
typedef struct AddressBook_Data
{
    Contacts contact_details[100]; // Array to hold up to 100 contacts
    int contact_count;             // Number of contacts currently stored
} AddressBook;

/* Function declarations */
// void init_intitalization(AddressBook *);
int create_contact(AddressBook *);
void list_contacts(AddressBook *);
int search_contacts(AddressBook *);
int edit_contact(AddressBook *);
int delete_contact(AddressBook *);
int save_contacts(AddressBook *);
int load_contact(AddressBook *);

#endif // CONTACT_H
       // CONTACT_H
