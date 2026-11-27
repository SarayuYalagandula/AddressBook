#ifndef CONTACT_H

#define CONTACT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[11];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void savecontacts(AddressBook *addressBook);
void loadcontacts(AddressBook *addressBook);

int search_name(AddressBook *addressBook);
int search_number(AddressBook *addressBook);
int search_mail(AddressBook *addressBook);
void savecontacts(AddressBook *addressBook);
void loadcontacts(AddressBook *addressBook);
int validateN(char *str);
int validateM(char *str);
int validateE(char *str);
int isDuplicatePhone(AddressBook *addressBook, char *phone);
void swap(AddressBook *addressBook, int j);

#endif
