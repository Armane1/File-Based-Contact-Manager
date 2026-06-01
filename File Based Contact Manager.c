#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct NewContact 
{
    char Name[50];
    char Email[50];
    char Phone[50];
};

void AddContact()
{
    FILE *file = fopen("contacts.txt", "a");

    if (file == NULL)
    {
        printf("Error: Could not open file.\n");
        return;
    }

    struct NewContact a;

    getchar();

    printf("Enter Name: ");
    fgets(a.Name, sizeof(a.Name), stdin);
    a.Name[strcspn(a.Name, "\n")] = '\0';

    printf("Enter Email: ");
    fgets(a.Email, sizeof(a.Email), stdin);
    a.Email[strcspn(a.Email, "\n")] = '\0';

    printf("Enter Phone: ");
    fgets(a.Phone, sizeof(a.Phone), stdin);
    a.Phone[strcspn(a.Phone, "\n")] = '\0';

    fprintf(file, "%s|%s|%s\n", a.Name, a.Email, a.Phone);

    fclose(file);

    printf("Contact added successfully.\n");
}

void ShowContact()
{
    FILE *file = fopen("contacts.txt", "r");

    if (file == NULL)
    {
        printf("No contacts found.\n");
        return;
    }

    struct NewContact a;

    printf("\n------ Contact List ------\n");

    while (fscanf(file, "%49[^|]|%49[^|]|%49[^\n]\n",
                  a.Name, a.Email, a.Phone) == 3)
    {
        printf("Name: %s | Email: %s | Phone: %s\n",
               a.Name, a.Email, a.Phone);
    }

    fclose(file);
}

void RemoveContact()
{
    char name[50];

    FILE *file = fopen("contacts.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter name to remove: ");
    scanf("%s", name);

    struct NewContact a;

    while (fscanf(file, "%49[^|]|%49[^|]|%49[^\n]\n",
                  a.Name, a.Email, a.Phone) == 3)
    {
        if (strcmp(a.Name, name) != 0)
        {
            fprintf(temp, "%s|%s|%s\n",
                    a.Name, a.Email, a.Phone);
        }
    }

    fclose(file);
    fclose(temp);

    remove("contacts.txt");
    rename("temp.txt", "contacts.txt");

    printf("Contact removed successfully.\n");
}

void SearchContact()
{
    char name[50];
    int found = 0;

    FILE *file = fopen("contacts.txt", "r");

    if (file == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    printf("Enter name to search: ");
    scanf("%s", name);

    struct NewContact a;

    while (fscanf(file, "%49[^|]|%49[^|]|%49[^\n]\n",
                  a.Name, a.Email, a.Phone) == 3)
    {
        if (strcmp(a.Name, name) == 0)
        {
            printf("\nContact Found:\n");
            printf("Name : %s\n", a.Name);
            printf("Email: %s\n", a.Email);
            printf("Phone: %s\n", a.Phone);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Contact not found.\n");

    fclose(file);
}

int main()
{
    int choose;

    while (1)
    {
        printf("\n===== Contact Manager =====\n");
        printf("1 - Add Contact\n");
        printf("2 - Show Contacts\n");
        printf("3 - Remove Contact\n");
        printf("4 - Search Contact\n");
        printf("5 - Exit\n");
        printf("Choose: ");

        scanf("%d", &choose);

        switch (choose)
        {
            case 1: AddContact(); break;
            case 2: ShowContact(); break;
            case 3: RemoveContact(); break;
            case 4: SearchContact(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}