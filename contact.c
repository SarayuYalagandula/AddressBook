#include "contact.h"

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    // Sort contacts based on the chosen criteria
    int count = addressBook->contactCount;
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1; j++)
        {
            if (sortCriteria == 1)
            {
                if (strcasecmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
                {
                    swap(addressBook, j);
                }
            }
            else if (sortCriteria == 2)
            {
                if (strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0)
                {
                    swap(addressBook, j);
                }
            }
            else if (sortCriteria == 3)
            {
                if (strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0)
                {
                    swap(addressBook, j);
                }
            }
        }
    }
    for (int i = 0; i < count; i++)
    {
        printf("\nContact %d\nName: %s\nMobile: %s\nEmail: %s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        printf("--------------------");
    }
}

void createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount < MAX_CONTACTS)
    {
        //Name

        int val;
        do
        {
            char str[50];
            printf("\nEnter the name: ");
            scanf(" %[^\n]", str);
            int ret = validateN(str);
            if (ret == 1)
            {
                strcpy(addressBook->contacts[addressBook->contactCount].name, str);
                val = 0;
            }
            else
            {
                printf("Please enter valid name!!\n\n");
                val = 1;
            }
        } while (val);

        // Mobile Number

        do
        {
            char str_num[11];
            printf("Enter the number: ");
            scanf(" %s", str_num);
            int ret = validateM(str_num);
            if (ret == 1)
            {
                if (isDuplicatePhone(addressBook, str_num))
                {
                    printf("Number already exists!! Try another.\n");
                    val = 1;
                }
                else
                {
                    strcpy(addressBook->contacts[addressBook->contactCount].phone, str_num);
                    val = 0;
                }
            }
            else
            {
                printf("Please enter valid number!!\n\n");
                val = 1;
            }
        } while (val);

        //Email

        do
        {
            char str_mail[50];
            printf("Enter mail id: ");
            scanf(" %[^\n]", str_mail);
            int ret = validateE(str_mail);
            if (ret == 1)
            {
                if (isDuplicateEmail(addressBook, str_mail))
                {
                    printf("Email Id already exists!! Try another.\n");
                    val = 1;
                }
                else
                {
                    strcpy(addressBook->contacts[addressBook->contactCount].email, str_mail);
                    val = 0;
                }
            }
            else
            {
                printf("Enter valid mail!!\n\n");
                val = 1;
            }
        } while (val);
        printf("\nContact created successfully!\n");
        addressBook->contactCount++;
    }
    else
    {
        printf("Memory Full!!!!\n");
    }
    printf("Contacts count: %d\n", addressBook->contactCount);
}

void searchContact(AddressBook *addressBook)
{
    //logic for search

    if (addressBook->contactCount > 0)
    {
        printf("\n----Search Menu----\n");
        printf("\n1.Search by name\n2.Search by phone\n3.Search by email\n4.Back to menu\n");
        printf("\nEnter the option to search :");
        int opt;
        scanf(" %d", &opt);
        switch (opt)
        {
            case 1:
                {
                    char name[20];
                    printf("Enter name: ");
                    scanf(" %[^\n]", name);
                    int found = 0;
                    int ret = validateN(name);
                    if (ret == 1)
                    {
                        for (int i = 0; i < addressBook->contactCount; i++)
                        {
                            char *ptr = strcasestr(addressBook->contacts[i].name, name);
                            if (ptr != NULL)
                            {
                                printf("\nContact found!\n");
                                printf("Contact %d\nName : %s\n", i + 1, addressBook->contacts[i].name);
                                printf("Phone : %s\n", addressBook->contacts[i].phone);
                                printf("Email : %s\n", addressBook->contacts[i].email);
                                found = 1;
                            }
                        }
                    }
                    if (found == 0)
                    {
                        printf("contact not found\n");
                        break;
                    }
                }
                break;
            case 2:
                {
                    printf("Enter number: ");
                    char phone[11];
                    scanf(" %[^\n]", phone);
                    int found = 0;
                    for (int i = 0; i < addressBook->contactCount; i++)
                    {
                        char *ptr = strstr(addressBook->contacts[i].phone, phone);
                        if (ptr != NULL)
                        {
                            printf("\nContact found!\n");
                            printf("Contact %d\nName : %s\n", i + 1, addressBook->contacts[i].name);
                            printf("Phone : %s\n", addressBook->contacts[i].phone);
                            printf("Email : %s\n", addressBook->contacts[i].email);
                            found = 1;
                        }
                    }
                    if (found == 0)
                        printf("contact not found\n");
                }
                break;
            case 3:
                {
                    printf("Enter mail: ");
                    char mail[50];
                    scanf(" %[^\n]", mail);
                    int found = 0;
                    for (int i = 0; i < addressBook->contactCount; i++)
                    {
                        char *ptr = strstr(addressBook->contacts[i].email, mail);
                        if (ptr != NULL)
                        {
                            printf("\nContact found!\n");
                            printf("Contact %d\nName : %s\n", i + 1, addressBook->contacts[i].name);
                            printf("Phone : %s\n", addressBook->contacts[i].phone);
                            printf("Email : %s\n", addressBook->contacts[i].email);
                            found = 1;
                        }
                    }
                    if (found == 0)
                    {
                        printf("contact not found\n");
                    }
                    break;
                }
            case 4:
                return;
            default:
                printf("\nInvalid option!!\nPlease try again..\n");
                return;
        }
    }
    else
    {
        printf("\nAddressBook is empty!!\n");
    }
}

void editContact(AddressBook *addressBook)
{
    if (addressBook->contactCount > 0)
    {
        while (1)
        {
            printf("\n----Edit Contact menu----\n");
            printf("1.Search by Name \n2.Search by Mobile number\n3.Search by Mail ID\n4.Exit\nEnter the option : ");
            int op, update = 0;
            scanf("%d", &op);
            switch (op)
            {
                case 1:
                    {
                        int index = search_name(addressBook);

                        if (index == -1)
                        {
                            break;
                        }
                        else if (index == -2)
                        {
                            break;
                        }
                        else
                        {
                            int opt;
                            printf("\nWhat do you want to edit?\n");
                            printf("1.Name\n2.Phone number\n3.Mail id\n4.Exit\nEnter the option: ");
                            scanf("%d", &opt);
                            switch (opt)
                            {
                                case 1:
                                    {
                                        char update_name[20];
                                        int val;
                                        do
                                        {
                                            printf("Enter a name: ");
                                            scanf(" %[^\n]", update_name);
                                            int ret = validateN(update_name);
                                            if (ret == 1)
                                            {
                                                strcpy(addressBook->contacts[index].name, update_name);
                                                printf("Name is updated.\n");
                                                val = 0;
                                            }
                                            else
                                            {
                                                printf("Enter valid name!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 2:
                                    {
                                        char update_number[11];
                                        int val;
                                        do
                                        {
                                            printf("Enter a number: ");
                                            scanf(" %s", update_number);
                                            int ret = validateM(update_number);
                                            if (ret == 1)
                                            {
                                                if (isDuplicatePhone(addressBook, update_number))
                                                {
                                                    printf("Number already exists!! Try another.\n");
                                                    val = 1;
                                                }
                                                else
                                                {
                                                    strcpy(addressBook->contacts[index].phone, update_number);
                                                    printf("Number is updated.\n");
                                                    val = 0;
                                                }
                                            }
                                            else
                                            {
                                                printf("Enter valid number!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 3:
                                    {
                                        char update_mail[20];
                                        int val;
                                        do
                                        {
                                            printf("Enter mail id: ");
                                            scanf(" %s", update_mail);
                                            int ret = validateE(update_mail);
                                            if (ret == 1)
                                            {
                                                if (isDuplicateEmail(addressBook, update_mail))
                                                {
                                                    printf("Email Id already exists!! Try another.\n");
                                                    val = 1;
                                                }
                                                else
                                                {
                                                    strcpy(addressBook->contacts[index].email, update_mail);
                                                    printf("Mail is updated.\n");
                                                    val = 0;
                                                }
                                            }
                                            else
                                            {
                                                printf("Enter valid mail!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 4:
                                    break;
                            }
                            break;
                        }
                    }
                    break;
                case 2:
                    {
                        int index = search_number(addressBook);
                        if (index >= 0)
                        {
                            int op;
                            printf("\nWhat do you want to edit?\n");
                            printf("1.Name\n2.Phone number\n3.Mail id\n4.Exit\nEnter the option: ");
                            scanf("%d", &op);
                            switch (op)
                            {
                                case 1:
                                    {
                                        char update_name[20];
                                        int val;
                                        do
                                        {
                                            printf("Enter a name: ");
                                            scanf(" %[^\n]", update_name);
                                            int ret = validateN(update_name);
                                            if (ret == 1)
                                            {
                                                strcpy(addressBook->contacts[index].name, update_name);
                                                printf("Name is updated.\n");
                                                val = 0;
                                            }
                                            else
                                            {
                                                printf("Enter valid name!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 2:
                                    {
                                        char update_number[11];
                                        int val;
                                        do
                                        {
                                            printf("Enter a number: ");
                                            scanf(" %s", update_number);
                                            int ret = validateM(update_number);
                                            if (ret == 1)
                                            {
                                                if (isDuplicatePhone(addressBook, update_number))
                                                {
                                                    printf("Number already exists!! Try another.\n");
                                                    val = 1;
                                                }
                                                else
                                                {
                                                    strcpy(addressBook->contacts[index].phone, update_number);
                                                    printf("Number is updated.\n");
                                                    val = 0;
                                                }
                                            }
                                            else
                                            {
                                                printf("Enter valid number!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 3:
                                    {
                                        char update_mail[20];
                                        int val;
                                        do
                                        {
                                            printf("Enter mail id: ");
                                            scanf(" %s", update_mail);
                                            int ret = validateE(update_mail);
                                            if (ret == 1)
                                            {
                                                if (isDuplicateEmail(addressBook, update_mail))
                                                {
                                                    printf("Email Id already exists!! Try another.\n");
                                                    val = 1;
                                                }
                                                else
                                                {
                                                    strcpy(addressBook->contacts[index].email, update_mail);
                                                    printf("Mail is updated.\n");
                                                    val = 0;
                                                }
                                            }
                                            else
                                            {
                                                printf("Enter valid mail!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 4:
                                    break;
                            }
                            break;
                        }
                    }
                    break;
                case 3:
                    {
                        int index = search_mail(addressBook);
                        if (index == -1)
                        {
                            break;
                        }
                        else
                        {
                            int opt;
                            printf("\nWhat do you want to edit?\n");
                            printf("1.Name\n2.Phone number\n3.Mail id\n4.Exit\nEnter the option: ");
                            scanf("%d", &opt);
                            switch (opt)
                            {
                                case 1:
                                    {
                                        char update_name[20];
                                        int val;
                                        do
                                        {
                                            printf("Enter a name: ");
                                            scanf(" %[^\n]", update_name);
                                            int ret = validateN(update_name);
                                            if (ret == 1)
                                            {
                                                strcpy(addressBook->contacts[index].name, update_name);
                                                printf("Name is updated.\n");
                                                val = 0;
                                            }
                                            else
                                            {
                                                printf("Enter valid name!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 2:
                                    {
                                        char update_number[11];
                                        int val;
                                        do
                                        {
                                            printf("Enter a number: ");
                                            scanf(" %s", update_number);
                                            int ret = validateM(update_number);
                                            if (ret == 1)
                                            {
                                                if (isDuplicatePhone(addressBook, update_number))
                                                {
                                                    printf("Number already exists!! Try another.\n");
                                                    val = 1;
                                                }
                                                else
                                                {
                                                    strcpy(addressBook->contacts[index].phone, update_number);
                                                    printf("Number is updated.\n");
                                                    val = 0;
                                                }
                                            }
                                            else
                                            {
                                                printf("Enter valid number!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 3:
                                    {
                                        char update_mail[20];
                                        int val;
                                        do
                                        {
                                            printf("Enter mail id: ");
                                            scanf(" %s", update_mail);
                                            int ret = validateE(update_mail);
                                            if (ret == 1)
                                            {
                                                if (isDuplicateEmail(addressBook, update_mail))
                                                {
                                                    printf("Email Id already exists!! Try another.\n");
                                                    val = 1;
                                                }
                                                else
                                                {
                                                    strcpy(addressBook->contacts[index].email, update_mail);
                                                    printf("Mail is updated.\n");
                                                    val = 0;
                                                }
                                            }
                                            else
                                            {
                                                printf("Enter valid mail!!\n");
                                                val = 1;
                                            }
                                        } while (val);
                                    }
                                    break;
                                case 4:
                                    break;
                            }
                            break;
                        }
                    }
                    break;
                case 4:
                    {
                        //it will return to main function
                        return;
                    }
            }
        }
    }
    else
    {
        printf("\nAddressBook is Empty!!\n");
    }
}

void deleteContact(AddressBook *addressBook)
{
    if (addressBook->contactCount != 0)
    {
        printf("\n----Delete contact menu----\n");
        printf("1.Delete by name\n2.Delete by number\n3.Delete by email\n4.Exit\nEnter your choise: ");
        int opt;
        scanf("%d", &opt);
        switch (opt)
        {
            case 1:
                {
                    int index = search_name(addressBook);
                    if (index >= 0)
                    {
                        char ch;
                        printf("Do you want to delete this contact? (Y/N): ");
                        scanf(" %c", &ch);
                        if (ch == 'Y' || ch == 'y')
                        {
                            for (int i = index; i < addressBook->contactCount - 1; i++)
                            {
                                addressBook->contacts[i] = addressBook->contacts[i + 1];
                            }
                            addressBook->contactCount--;
                            printf("Contact deleted successfully!\n");
                        }
                    }
                }
                break;
            case 2:
                {
                    int index = search_number(addressBook);
                    if (index >= 0)
                    {
                        printf("Do you want to delete this contact? (Y/N): ");
                        char ch;
                        scanf(" %c", &ch);
                        if (ch == 'Y' || ch == 'y')
                        {
                            for (int i = index; i < addressBook->contactCount - 1; i++)
                            {
                                addressBook->contacts[i] = addressBook->contacts[i + 1];
                            }
                            addressBook->contactCount--;
                            printf("Contact deleted successfully!\n");
                        }
                    }
                }
                break;
            case 3:
                {
                    int index = search_mail(addressBook);
                    if (index >= 0)
                    {
                        printf("Do you want to delete this contact? (Y/N): ");
                        char ch;
                        scanf(" %c", &ch);
                        if (ch == 'Y' || ch == 'y')
                        {
                            for (int i = index; i < addressBook->contactCount - 1; i++)
                            {
                                addressBook->contacts[i] = addressBook->contacts[i + 1];
                            }
                            addressBook->contactCount--;
                            printf("Contact deleted successfully!\n");
                        }
                    }
                    break;
                }
            case 4:
                break;
            default:
                printf("Invalid choise!\n");
                break;
        }
    }
    else
    {
        printf("\nAddressBook is Empty!!\n");
    }
}

void savecontacts(AddressBook *addressBook)
{
    //Declare the file pointer
    FILE *fp;
    //open the file. if file is not there it will create the new file
    fp = fopen("database.csv", "w+");
    //if file is not created it will return
    if (fp == NULL)
    {
        printf("File not created!\n");
        return;
    }

    fprintf(fp, "%d\n", addressBook->contactCount);

    //take the contacts
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,", addressBook->contacts[i].name);
        fprintf(fp, "%s,", addressBook->contacts[i].phone);
        fprintf(fp, "%s\n", addressBook->contacts[i].email);
    }
    //file will be closed
    fclose(fp);
    //printing the loading animation
    //save_loader();
}

void loadcontacts(AddressBook *addressBook)
{
    //Declaration of file pointer
    FILE *fp;
    //open the file if file is there in read mode
    fp = fopen("database.csv", "r");
    if (fp == NULL)
    {
        printf("File not found!\n");
        addressBook->contactCount = 0;
        return;
    }

    //if no contacts details is available in file it should be show the contact count 0
    fscanf(fp, "%d\n", &addressBook->contactCount);

    //reading the contacts details
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fscanf(fp, " %[^,],%[^,],%[^\n]\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
    //close the file
    fclose(fp);
}

//Functions for validating

int validateN(char *str)
{
    int i = 0, flag = 0;
    if (str[0] == '\0')
    {
        return 0;
    }
    while (str[i])
    {
        if (isalpha(str[i]) || str[i] == ' ')
        {
            flag = 1;
        }
        else
        {
            return 0;
        }
        i++;
    }

    return flag;
}

int validateM(char *str)
{
    int i = 0;
    if ((str[0] < '6' || str[0] > '9'))
    {
        return 0;
    }
    while (str[i])
    {
        if (!isdigit(str[i]))
        {
            return 0;
        }
        i++;
    }
    return i == 10;
}

int isDuplicatePhone(AddressBook *addressBook, char *phone)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
            return 1;// if found
    }
    return 0;
}

int validateE(char *str)
{
    int i = 0;
    int at = 0;
    int at_index = -1;
    int dot_after_at = 0;

    while (str[i] != '\0')
    {
        if (isupper(str[i]))
        {
            return 0;
        }
        if (str[i] == ' ')
        {
            return 0;
        }
        if (str[i] == '@')
        {
            at++;
            at_index = i;
        }
        i++;
    }

    if (at != 1)
    {
        return 0;
    }
    for (int j = at_index + 1; str[j]; j++)
    {
        if (str[j] == '.')
        {
            dot_after_at++;
        }
    }

    if (dot_after_at == 1)
    {
        return 1;
    }
    return 0;
}

int isDuplicateEmail(AddressBook *addressBook, char *email)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
            return 1;// if found
    }
    return 0;
}

//Functions for searching

int search_name(AddressBook *addressBook)
{
    char name[20];
    printf("Enter a name: ");
    scanf(" %[^\n]", name);
    printf("\n");
    int i, count = 0;
    int j = -1;
    for (i = 0; i < addressBook->contactCount; i++)
    {
        //strstr function return base address of the string if string is found. if string is not found it will return NULL
        char *ptr = strcasestr(addressBook->contacts[i].name, name);
        if (ptr != NULL)
        {
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Mobile number:\n%s ", addressBook->contacts[i].phone);
            printf("Email Id: %s\n", addressBook->contacts[i].email);
            j = i;
            count++;
        }
    }
    // return -1 if contact not found
    if (count == 0)
    {
        printf("\nContact not found!\n");
        return j;
    }
    //return -2 if more than one contact found
    else if (count > 1)
    {
        printf("\nMultiple matches found. search by either phone or mail\n");
        return -2;
    }
    //return index value of found contact
    else
        return j;
}

int search_number(AddressBook *addressBook)
{
    char mob_number[11];
    printf("Enter a number: ");
    scanf(" %s", mob_number);
    int i, found = 0, ret = -1;
    for (i = 0; i < addressBook->contactCount; i++)
    {
        //strcmp function will return 0 if string is present
        int res = strcmp(addressBook->contacts[i].phone, mob_number);
        if (res == 0)
        {
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Mobile number: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
            ret = i;
            break;
        }
    }
    // return -1 if contact not found
    if (ret == -1)
    {
        printf("\ncontact not found\n");
        return ret;
    }
    else
    {
        //returns index value
        return ret;
    }
}

int search_mail(AddressBook *addressBook)
{
    char mail[20];
    printf("Enter mail: ");
    scanf(" %[^\n]", mail);
    printf("\n");
    int i, ret = -1;
    for (i = 0; i < addressBook->contactCount; i++)
    {
        //strstr function return base address of string
        char *ptr = strcasestr(addressBook->contacts[i].email, mail);
        if (ptr != NULL)
        {
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Mobile number: %s\n", addressBook->contacts[i].phone);
            printf("Email Id: %s\n", addressBook->contacts[i].email);
            ret = i;
        }
    }
    // return -1 if contact not found
    if (ret == -1)
    {
        printf("\ncontact not found\n");
        return ret;
    }
    else
    {
        return ret;
    }
}

//Function to swap

void swap(AddressBook *addressBook, int j)
{
    Contact temp = addressBook->contacts[j];
    addressBook->contacts[j] = addressBook->contacts[j + 1];
    addressBook->contacts[j + 1] = temp;
}
