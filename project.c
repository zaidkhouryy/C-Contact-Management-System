#include <stdio.h>
#include <string.h>

int displayMenu(void); 
void addContact(char name[50], char phone[11]);
int deleteContact(void);
void callsHistory(void);
void displayFlippedNames(void); 

    
int main(void) {
    int userInput;
    do {
        userInput = displayMenu();
        switch(userInput) 
        {
            case 1 :   { 
                        char name[50];
                        char phone[11];
                        printf("enter name: ");
                        scanf(" %49s", name);
                        printf("Enter phone number: ");
                        scanf(" %10s", phone);
                        addContact(name, phone);
                        break;
                        }
            case 2 :    deleteContact();
                        break;
            case 3 :    callsHistory();
                        break;
            case 4 :    displayFlippedNames();
                        break;
            case 5 :    printf("Exiting the program. Goodbye!\n");
                        return -1;
                        break;
            default: printf("Invalid choice. Please try again.\n");
            
        }
    }
     while (userInput != -1);
     return 0;
}


int displayMenu(void) 
{
    
    printf("***Welcome to Contact Managment System***\n");
    printf("1. Add a new contact\n");
    printf("2. Delete a contact by name\n");
    printf("3. Analyze call history\n");
    printf("4. Display Names (flipped)\n");
    printf("5. Exit\n");
    printf("enter your choice ->");
    
    int menuChoice;
    scanf("%d", &menuChoice);
 
    if (menuChoice >= 1 && menuChoice <= 4)
    {
        return menuChoice;
    }
    else if ( menuChoice == 5 )
    {
        return -1;
    }
    else
    {
        return 0;
    }
}


void addContact(char name[50], char phone[11])
{
 if (strlen(phone) != 10) 
    {
        printf("Invalid phone number. Please enter a 10-digit numeric phone number.\n");
        return;
    }
    if (strlen(name) > 49) 
    {
        printf("Invalid name. Please enter a name that is 49 characters or less.\n");
        return;
    }   
FILE *contacts =fopen("contacts.txt","a+");
int count = 1;
if (contacts != NULL) 
    {
        char line[100];
        while (fgets(line, sizeof(line),contacts))
        {
            count++;
        }
    }
    fprintf(contacts, "%d %s %s\n", count , name, phone);
    fclose(contacts);
    printf("Contact added successfully!\n");
}


int deleteContact(void)   
{   char name[50];
    printf("enter the name of the contact you wish to delete\n");
    scanf(" %49s",name);
    FILE *contacts =fopen("contacts.txt","r");
    if (contacts == NULL)
    {
        printf("Error opening file!\n");
        return -1;
    } 
    FILE *tempfile = fopen("temp.txt", "a");
    if (tempfile == NULL) 
    {
        printf("Error creating temporary file!\n");
        fclose(contacts);
        return -1;
    }
    char line[100];
    int found = 0;
    int newCount = 1;
    while (fgets(line, sizeof(line),contacts)) 
    {
        char currentName[50], currentphone[11];
        sscanf(line, "%*d %49s %10s",currentName, currentphone);
        if (strcmp(currentName, name) != 0)
        {
            fprintf(tempfile, "%d %s %s\n",newCount,currentName,currentphone);
            newCount++;
        } else {
            found = 1;
        }
    }
    fclose(contacts);
    fclose(tempfile);
    if (found == 1) {
        remove("contacts.txt");
        rename("temp.txt", "contacts.txt");
        printf("Contact deleted successfully!\n");
        return 0;
    } else {
        remove("temp.txt");
        printf("Contact not found.\n");
        return -1;
    }
}


void callsHistory(void)
{
    int X, y;
    int Total,Maximum;
    printf("enter No. of contacts then No. of calls\n");
    scanf("%d %d",&X,&y);
    int duration[X][y];
    printf("enter values\n");
    int e;
    int j;
    for (int b=0; b<X ;b++ )
    {
         for ( e = 0; e <y ;e++ ) 
         {
         scanf("%d", &duration[b][e]);
         }
    }
    for (int d = 0; d < X; d++)
    {   Total = 0;
        Maximum = 0;
        for (j = 0; j < y ; j++) 
        {
        Total +=duration[d][j];
       if ((duration[d][j]) > Maximum)
       {
           Maximum = duration[d][j];
       }
        }
        printf("total duration for contact %d= %d\n",d+1,Total);
        printf("maximum duration for contact %d= %d\n",d+1,Maximum);
        printf("\n");
    }
}


void displayFlippedNames(void)
{
    FILE *contacts =fopen("contacts.txt","r");
    if (contacts== NULL) 
    {
        printf("Error opening file!\n");
        return;
    } 
    int count;
    char name[50], phone[11], line[100];
    while (fgets(line, sizeof(line),contacts))
     {
        sscanf(line, "%d %49s %10s", &count, name, phone);
        int length = (int)strlen(name);
        for (int i = 0; i < length / 2; i++) 
        {
            char temp = name[i];
            name[i] = name[length - i - 1];
            name[length - i - 1] = temp;
        }
        printf("Flipped Name: %s\n", name);
    }
    fclose(contacts);
}
