/*  Name:Rohan sagar belekar
    Date:28/1/2025
    Description:The Address Book project is designed to store, manage, and retrieve contact information efficiently. 
                It helps users maintain a digital record of people’s details such as names, phone numbers,  and  
                email addresses, with options to search, update, and delete entries.  */

#include <stdio.h>
#include "contact.h"
// Text color macros
#define RESET   "\033[0m"
#define BLACK   "\033[0;30m"
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN    "\033[0;36m"
#define WHITE   "\033[0;37m"
/* Structure declaration */

int main()
{
    /* Variable and structre defintion */
    int option;
    AddressBook addressbook;
    addressbook.contact_count = 0;
    load_contact(&addressbook); // Used to load the previous contacts

    while (1)
    {
        printf(WHITE"\nAddress book menu\n"RESET); //Menu for user
        printf(MAGENTA"1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Exit\n"RESET);
        printf(CYAN"Enter the option : "RESET);
        scanf("%d", &option);   //read the option form user
        getchar();
        switch (option) /* Based on choosed option */
        { 
        case 1:
        {
            create_contact(&addressbook);
            break;
        }

        case 2:
        {
    
            search_contacts(&addressbook);
            break;
        }
        case 3:

            edit_contact(&addressbook);
            break;

        case 4:
        {

            delete_contact(&addressbook);
            break;
        }
        case 5:
        {
            printf(YELLOW"List Contacts:"RESET);
            list_contacts(&addressbook);
            break;
        }

        case 6:
            printf(GREEN"Saving contacts\n"RESET);
            save_contacts(&addressbook);
            break;

        case 7:
            printf(GREEN"INFO : Save and Exit...\n"RESET);
            return 0;

        default:
            printf(RED"Invalid option \n"RESET);
            break;
        }
    }
    return 0;
}
