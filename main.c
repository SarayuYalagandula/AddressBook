#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    addressBook.contactCount=0;
    loadcontacts(&addressBook);

    do {
        printf("\n----Address Book Menu----\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        int ret=scanf("%d", &choice);

        if(ret ==0 )
        {
            printf("Please enter the value from 1 to 6!\n");
            getchar();
            continue;
        }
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
                if(addressBook.contactCount>0){
                    printf("\nSelect sort criteria:\n");
                    printf("1. Sort by name\n");
                    printf("2. Sort by phone\n");
                    printf("3. Sort by email\n");
                    printf("Enter your choice: ");
                    int sortChoice;
                    scanf("%d", &sortChoice);
                    listContacts(&addressBook, sortChoice);
                }
                else
                {
                    printf("\nAddressBook is Empty!!\n");
                }
                break;
            case 6:
                savecontacts(&addressBook);
                break;
            case 7:
                char ch;
                printf("Do you want to save the contacts? (Y/N): ");
                scanf(" %c",&ch);
                if(ch == 'Y' || ch=='y'){
                    savecontacts(&addressBook);
                    printf("Saving contacts....\n");
                    sleep(1);
                    printf("Contacts saved!\n");
                    printf("Exiting...\n");
                    exit(0);
                }else{
                    printf("Exiting...\n");
                    exit(0);
                }
                break;
            default:
                printf("Invalid choice. Please try again!!\n");
        }
    } while ( 1 );
}
