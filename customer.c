#include "common.h"

int findCustomer(char phone[])
{
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    char filePhone[15], fileName[50];
    int id;

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%d|%14[^|]|%49[^\n]", &id, filePhone, fileName) == 3)
    {
        if (strcmp(filePhone, phone) == 0)
        {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int nextCustomerId()
{
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    char filePhone[15], fileName[50];
    int id, max = 0;

    if (fp == NULL)
        return 1;

    while (fscanf(fp, "%d|%14[^|]|%49[^\n]", &id, filePhone, fileName) == 3)
    {
        if (id > max)
            max = id;
    }
    fclose(fp);
    return max + 1;
}

void registerCustomer()
{
    Customer c;
    FILE *fp;

    printf("Name: ");
    fgets(c.name, sizeof(c.name), stdin);
    c.name[strcspn(c.name, "\n")] = '\0';

    printf("Phone (11 digits): ");
    fgets(c.phone, sizeof(c.phone), stdin);
    c.phone[strcspn(c.phone, "\n")] = '\0';

    if (findCustomer(c.phone))
    {
        printf("Already registered.\n");
        return;
    }

    c.id = nextCustomerId();

    fp = fopen(CUSTOMER_FILE, "a");

    if (fp == NULL)
    {
        printf("File couldnt be opened.\n");
        return;
    }

    fprintf(fp, "%d|%s|%s\n", c.id, c.phone, c.name);

    fclose(fp);

    printf("Registration successful. You can now log in.\n");
}
int loginCustomer(char phone[])
{
    char buffer[50];

    printf("Phone: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    if (findCustomer(buffer))
    {
        strcpy(phone, buffer);
        printf("Login successful.\n");
        return 1;
    }
    printf("Not found.\n");
    return 0;
}