/*  Name:Rohan sagar belekar
    Date:28/1/2025
    Description:The Address Book project is designed to store, manage, and retrieve contact information efficiently.
                It helps users maintain a digital record of people’s details such as names, phone numbers,  and
                email addresses, with options to search, update, and delete entries.  */
#include <stdio.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "contact.h"

// Text color macros
#define RESET "\033[0m"
#define BLACK "\033[0;30m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define WHITE "\033[0;37m"

// Global Declaration for temporary constant and to storing the variable index
char temp_n[32];
char temp_number[11];
char temp_ID[35];

int size = 0;
int dex[100];
int choice = 0;

// its logic for the delete contact and its time complexity is very less
void swap(AddressBook addressbook[])
{
    Contacts temp;

    // Copy the last contact into temp
    temp = addressbook->contact_details[addressbook->contact_count - 1];

    // Copy temp into the chosen slot
    addressbook->contact_details[choice] = temp;

    addressbook->contact_count--;
}

// checking the unique number or not
int uniq_num(AddressBook addressbook[], char str[])
{
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mobile_number, str) == 0) // Checking the phone number is present or not in our data
        {
            printf(RED "Enter the phone number (your previous mobile number already exists): " RESET);
            return 4; // found
        }
    }
}

// checking the unique email ID or not
int uniq_ID(AddressBook addressbook[], char str[])
{
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcmp(addressbook->contact_details[i].Mail_ID, str) == 0) // Checking the Email ID is present or not in our data
        {
            printf(RED "Enter the Email ID (your previous Email ID already exists): " RESET);
            return 4;
        }
    }
}

// printing the constant
int my_print(AddressBook *addressbook, int count, int con)
{
    printf("\n" CYAN "===================================================================" RESET);
    printf("\n"
           " %-20s %-15s %-25s ",
           "Name", "Phone Number", "Email ID");
    printf("\n" CYAN "-------------------------------------------------------------------" RESET);
    int i;
    for (i = 0; i < size; i++)
    {
        printf("\n%d. %-20s %-15s %-25s", i + 1,
               addressbook->contact_details[dex[i]].Name,
               addressbook->contact_details[dex[i]].Mobile_number,
               addressbook->contact_details[dex[i]].Mail_ID);
    }

    printf("\n" CYAN "==================================================================="
           "\n" RESET);
    if (con == 2) // Get  the index from the user
    {
        printf(YELLOW "Please enter the index number: " RESET);
        scanf("%d", &i);
        choice = dex[i - 1];
    }
}

// Validation for name
int my_validname(char str[])
{

    int i = 0;
    while (str[i] != '\0')
    {
        if (!isupper(str[i]) && !islower(str[i]) && str[i] != ' ') // Check if the name consists only of alphabets and spaces
        {
            printf(RED "Enter the name (only alphabets allowed): " RESET);
            return 1; // invalid
        }
        i++;
    }
    return 0; // valid
}

// Validation for Phone number
int my_validnum(AddressBook addressbook[], char str[])
{
    int i = 0;
    while (str[i])
    {
        if (!isdigit(str[i])) // Check if the phone number consists only of digits
        {
            printf(RED "Enter the phone number (only digits allowed): " RESET);
            return 1; // invalid
        }
        i++;
    }
    if (strlen(str) != 10)
    {
        printf(RED "Enter the phone number (the length should be 10): " RESET); // Check if the phone number length is exactly 10
        return 2;                                                               // invalid
    }
    if (str[0] < '6' || str[0] > '9')
    {
        printf(RED "Enter the phone number (the first digit should be between 6 and 9): " RESET); // Check the frist index start with 6,7,8 and 9 or not
        return 3;                                                                                 // invalid
    }
    i = 0;

    return 0; // valid
}

// Validation for Email id
int my_validID(AddressBook addressbook[], char str[])
{
    int i = 0;
    while (str[i])
    {
        if (str[i] >= 'A' && str[i] <= 'Z') // Check if the Email ID consists only of lowercase letters
        {
            printf(RED "Enter the Email ID (only lowercase letters are allowed): " RESET);
            return 1; // invalid
        }
        i++;
    }
    int index[2];
    int count = 0;
    i = 0;

    while (str[i])
    {
        if (str[i] == '.' && str[i + 1] == '.') // Check if a double '.' is present consecutively
        {
            printf(RED "Only one '.' is allowed.:" RESET);
            return 2; // invalid
        }
        if (str[i] == '@') // Check the '@' is present pr not
        {
            count++;
            index[0] = i + 1; // position after '@'
        }

        if (count) // only check for ".com" after '@'
        {
            if (str[i] == '.' && str[i + 1] == 'c' && str[i + 2] == 'o' && str[i + 3] == 'm') // Check  the '.com' is present or not
            {
                count++;
                index[1] = i; // position of '.'
            }
        }
        i++;
    }

    if (count != 2) // Check the only one '@' and only onr .com is present or not
    {
        printf(RED "Enter the Email ID (must contain exactly one '@' and end with '.com'): " RESET);
        return 2; // invalid
    }

    if (index[0] == index[1]) // Check if a domain name is present between '@' and '.com'
    {
        printf(RED "Enter the Email ID (a domain name is required and must consist of only alphabetic characters): " RESET);
        return 3; // invalid
    }
    for (i = index[0]; i < index[1]; i++)
    {
        if (str[i] >= '0' && str[i] <= '9') // check in the domain name only alphabet is present or not
        {
            printf(RED "Enter the Email ID (a domain name is required and must consist of only alphabetic characters): " RESET);
            return 3; // invalid
        }
    }

    for (i = 0; i < index[0] - 1; i++)
    {
        if (!isalnum(str[i])) // Check the only alphanumeric character is present or not
        {
            printf(RED "Enter the Email ID (only alphanumeric characters are allowed before '@'): " RESET);
            return 5; // invalid
        }
    }
    i = 0;
    while (str[i])
    {
        if (str[i] == ' ') // check the space is present or not
        {
            printf(RED "Enter the Email ID (spaces are not allowed): " RESET);
            return 6; // invalid
        }
        i++;
    }
    i = 0;
    if (str[i] == '@') // chacking the before @ anything present or not
    {
        printf(RED "Enter the Email ID (it cannot start with '@'): " RESET);
        return 7; // invalid
    }
    return 0; // valid
}

// Searching by name from the contact
void search_name(AddressBook *addressbook)
{
    int res = 1;
    while (res)
    {
        printf(GREEN "\nEnter the valid name: " RESET);
        scanf(" %[^\n]", temp_n); // skip leading whitespace
        res = my_validname(temp_n);
    }

    size = 0;
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strcasestr(addressbook->contact_details[i].Name, temp_n))
        {
            dex[size] = i;
            size++;
        }
    }
}

// Searching by phonr number from the contact
void search_phone(AddressBook *addressbook)
{
    int res = 1;
    while (res)
    {
        printf(GREEN "\nEnter the valid phone number : " RESET);
        scanf(" %[^\n]", temp_number); // skip leading whitespace
        res = my_validnum(addressbook, temp_number);
    }
    size = 0;
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strstr(addressbook->contact_details[i].Mobile_number, temp_number))
        {
            dex[size] = i;
            size++;
        }
    }
}

// Searching by Email ID from the contact
void search_ID(AddressBook *addressbook)
{
    int res = 1;
    while (res)
    {
        printf(GREEN "\nEnter the valid Email ID: " RESET);
        scanf(" %[^\n]", temp_ID); // skip leading whitespace
        res = my_validID(addressbook, temp_ID);
    }
    size = 0;
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        if (strstr(addressbook->contact_details[i].Mail_ID, temp_ID))
        {
            dex[size] = i;
            size++;
        }
    }
}

// For loading previous contact
int load_contact(AddressBook *addressbook)
{
    FILE *fptr = fopen("data.txt", "r"); // open in read mode
    if (fptr == NULL)
    {
        printf(RED "Error! Contact not found.\n" RESET);
        return 0;
    }

    if (fscanf(fptr, "#%d\n", &addressbook->contact_count) != 1)
    {
        printf(RED "Error! Could not read contact count.\n" RESET);
        fclose(fptr);
        return 0;
    }

    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fscanf(fptr, "%[^,], %[^,], %[^\n]\n",
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID);
    }

    fclose(fptr);
    return 1; // success
}

// Function Definitions

// Creating the contact
int create_contact(AddressBook *addressbook)
{
    int y = 1;
    while (y == 1)
    {
        int n;
        // For Name
        printf(GREEN "Enter the name: " RESET);
        do
        {
            scanf(" %[^\n]", temp_n);
            n = my_validname(temp_n);
        } while (n);
        strcpy(addressbook->contact_details[addressbook->contact_count].Name, temp_n);

        // For Phone Number
        printf(GREEN "Enter the phone number : " RESET);
        do
        {
            scanf(" %[^\n]", temp_number);
            n = my_validnum(addressbook, temp_number);
            if (n == 0 && uniq_num(addressbook, temp_number) == 4)
            {
                n = 4;
            }

        } while (n);
        strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number, temp_number);

        // For Email ID
        n = 1;
        printf(GREEN "Enter the Email ID : " RESET);
        do
        {
            scanf(" %[^\n]", temp_ID);
            n = my_validID(addressbook, temp_ID);
            if (n == 0 && uniq_ID(addressbook, temp_ID) == 4)
            {
                n = 4;
            }

        } while (n);
        strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID, temp_ID);
        addressbook->contact_count++;
        printf(YELLOW "Add another contact?\nPress (1. Yes\t2. Exit)\n" RESET);
        scanf("%d", &y);
    }
}

// Listing all contacts
void list_contacts(AddressBook *addressbook)
{
    printf(CYAN "\n╔═══════════════════════════════════════════════════════════════╗\n" RESET);
    printf(CYAN "║ %-3s %-20s %-15s %-20s ║\n" RESET,
           "No.", "Name", "Phone Number", "Email ID");
    printf(CYAN "╠═══════════════════════════════════════════════════════════════╣\n" RESET);

    for (int i = 0; i < addressbook->contact_count; i++)
    {
        printf(CYAN "║" RESET WHITE " %-3d %-20s %-15s %-20s" RESET CYAN " ║\n" RESET,
               i + 1,
               addressbook->contact_details[i].Name,
               addressbook->contact_details[i].Mobile_number,
               addressbook->contact_details[i].Mail_ID);
    }

    printf(CYAN "╚═══════════════════════════════════════════════════════════════╝\n" RESET);
}

// Searching the contacts
int search_contacts(AddressBook *addressbook)
{
    int option = 1;
    while (option)
    {
        printf(CYAN "Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4. Exit\nEnter the option : " RESET);
        scanf("%d", &option);
        switch (option)
        {
        case 1:
            // Search by Name
            search_name(addressbook);
            if (size == 0)
                printf(YELLOW "The Name is Not Found.\n" RESET);
            else
                my_print(addressbook, size, 1);
            break;
        case 2:
            // Search byPgone number
            search_phone(addressbook);
            if (size == 0)
                printf(YELLOW "The Phone Number is Not Found.\n" RESET);
            else
                my_print(addressbook, size, 1);
            break;
        case 3:
            // Search by Email Id
            search_ID(addressbook);
            if (size == 0)
                printf(YELLOW "The Email Id is Not Found.\n" RESET);
            else
                my_print(addressbook, size, 1);
            break;
        case 4:
            // Exit
            return 0;
            break;

        default:
            printf(RED "Invaild option!\n" RESET);
            break;
        }
    }
}

// Edit the Contact
int edit_contact(AddressBook *addressbook)
{
    int option = 1;
    while (option)
    {
        printf(CYAN "Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : " RESET);
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            // Edit by Name
            search_name(addressbook);
            if (size == 0)
            {
                printf(RED "The Name is Not Found.\n" RESET);
                choice = 101;
            }
            else
                my_print(addressbook, size, 2);

            if (choice != 101)
            {
                int n;
                printf(GREEN "Enter the name: " RESET);
                do
                {
                    scanf(" %[^\n]", temp_n);
                    n = my_validname(temp_n);
                } while (n);

                strcpy(addressbook->contact_details[choice].Name, temp_n);
                printf(GREEN "The Name has been successfully changed.\n" RESET);
            }
            break;

        case 2:
            // Edit by Phone number
            search_phone(addressbook);
            if (size == 0)
            {
                printf(RED "The Phone number is Not Found.\n" RESET);
                choice = 101;
            }
            else
            {
                my_print(addressbook, size, 2);
            }

            if (choice != 101)
            {
                int n;
                printf(GREEN "Enter the phone number: " RESET);
                do
                {
                    scanf(" %[^\n]", temp_number);
                    n = my_validnum(addressbook, temp_number);
                    if (n == 0 && uniq_num(addressbook, temp_number) == 4)
                    {
                        n = 4;
                    }
                } while (n);

                strcpy(addressbook->contact_details[choice].Mobile_number, temp_number);
                printf(GREEN "The Phone number has been successfully changed.\n" RESET);
            }
            break;

        case 3:
            // Edit by Email ID
            search_ID(addressbook);
            if (size == 0)
            {
                printf(RED "The Email Id is Not Found.\n" RESET);
                choice = 101;
            }
            else
            {
                my_print(addressbook, size, 2);
            }

            if (choice != 101)
            {
                int n;
                printf(GREEN "Enter the Email ID: " RESET);
                do
                {
                    scanf(" %[^\n]", temp_ID);
                    n = my_validID(addressbook, temp_ID);
                    if (n == 0 && uniq_ID(addressbook, temp_ID) == 4)
                    {
                        n = 4;
                    }
                } while (n);

                strcpy(addressbook->contact_details[choice].Mail_ID, temp_ID);
                printf(GREEN "The Email ID has been successfully changed.\n" RESET);
            }
            break;

        case 4:
            // For Exit
            return 0;
        default:
            printf(RED "Invaild option!\n" RESET);
            break;
        }
    }
}

// Delete the contact
int delete_contact(AddressBook *addressbook)
{
    int option = 1;
    while (option)
    {
        printf(CYAN "Search Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : " RESET);
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            // Delete by Name
            search_name(addressbook);
            if (size == 0)
            {
                printf(RED "The Name is Not Found.\n" RESET);
                choice = 101;
            }
            else
                my_print(addressbook, size, 2);

            if (choice != 101)
            {
                int n;
                printf(YELLOW "Do you want to delete the contact?\nPress (1. Yes\t2. Exit)\n" RESET);
                scanf("%d", &n);
                if (n == 1)
                {
                    swap(addressbook);
                }
                else if (n != 1 && n != 2)
                {
                    printf(RED "Invaid input!\n" RESET);
                }

                printf(GREEN "The Contact has been deleted successfully.\n" RESET);
            }
            break;

        case 2:
            // Delete by phone number
            search_phone(addressbook);
            if (size == 0)
            {
                printf(RED "The Phone number is Not Found.\n" RESET);
                choice = 101;
            }

            else
                my_print(addressbook, size, 2);

            if (choice != 101)
            {
                int n;
                printf(YELLOW "Do you want to delete the contact?\nPress (1. Yes\t2. Exit)\n" RESET);
                scanf("%d", &n);
                if (n == 1)
                {
                    swap(addressbook);
                }
                else if (n != 1 && n != 2)
                {
                    printf(RED "Invaid input!\n" RESET);
                }

                printf(GREEN "The contact has been deleted successfully.\n" RESET);
            }
            break;

        case 3:
            // Delete by Email Id
            search_ID(addressbook);
            if (size == 0)
            {
                printf(RED "The Email ID is Not Found.\n" RESET);
                choice = 101;
            }
            else
                my_print(addressbook, size, 2);

            if (choice != 101)
            {
                int n;
                printf(YELLOW "Do you want to delete the contact?\nPress (1. Yes\t2. Exit)\n" RESET);
                scanf("%d", &n);
                if (n == 1)
                {
                    swap(addressbook);
                }
                else if (n != 1 && n != 2)
                {
                    printf(RED "Invaid input!\n" RESET);
                }

                printf(GREEN "The contact has been deleted successfully.\n" RESET);
            }
            break;

        case 4:
            return 0;
        default:
            printf(RED "Invaild option!\n" RESET);
            break;
        }
    }
}

// saving the contact
int save_contacts(AddressBook *addressbook)
{
    for (int i = 0; i < addressbook->contact_count - 1; i++)
    {
        for (int j = 0; j < addressbook->contact_count - 1 - i; j++)
        {
            if (strcmp(addressbook->contact_details[j].Name,
                       addressbook->contact_details[j + 1].Name) > 0)
            {
                // Swap the two contacts
                Contacts temp = addressbook->contact_details[j];
                addressbook->contact_details[j] = addressbook->contact_details[j + 1];
                addressbook->contact_details[j + 1] = temp;
            }
        }
    }

    FILE *fptr = fopen("data.txt", "w"); // overwrite file
    if (fptr == NULL)
    {
        printf(RED "Error! Contact file not found.\n" RESET);
        return 0; // failure
    }

    // Save contact count
    fprintf(fptr, "#%d\n", addressbook->contact_count);

    // Save each contact
    for (int i = 0; i < addressbook->contact_count; i++)
    {
        fprintf(fptr, "%s, %s, %s\n",
                addressbook->contact_details[i].Name,
                addressbook->contact_details[i].Mobile_number,
                addressbook->contact_details[i].Mail_ID);
    }

    fclose(fptr);
    return 1; // success
}