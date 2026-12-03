#include "common.h"

#define MAX_ORDERS 500

int loadActiveOrders(Order orders[])
{
    FILE *fp = fopen(ORDER_FILE, "r");
    Order o;
    int n = 0;

    if (fp == NULL)
        return 0;

    while (n < MAX_ORDERS && fscanf(fp, "%d|%14[^|]|%d|%d|%d|%d", &o.orderId, o.phone,
                                    &o.itemId, &o.qty, &o.arrivalMins, &o.status) == 6)
    {
        if (o.status == 1)
        {
            orders[n] = o;
            n++;
        }
    }
    fclose(fp);
    return n;
}

void getCustomerName(char phone[], char name[])
{
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    char filePhone[15], fileName[50];
    int id;

    strcpy(name, "Unknown");
    if (fp == NULL)
        return;

    while (fscanf(fp, "%d|%14[^|]|%49[^\n]", &id, filePhone, fileName) == 3)
    {
        if (strcmp(filePhone, phone) == 0)
        {
            strcpy(name, fileName);
            break;
        }
    }
    fclose(fp);
}

void sortByArrival(Order orders[], int n)
{
    int i, j;
    Order temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (orders[j].arrivalMins > orders[j + 1].arrivalMins)
            {
                temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
        }
    }
}

void viewAllOrders()
{
    Order orders[MAX_ORDERS];
    char custName[50];
    FoodItem item;
    int n, i;

    n = loadActiveOrders(orders);
    if (n == 0)
    {
        printf("No orders.\n");
        return;
    }
    sortByArrival(orders, n);

    for (i = 0; i < n; i++)
    {
        getCustomerName(orders[i].phone, custName);
        item = getFoodItem(orders[i].itemId);

        printf("\nOrder %d | %02d:%02d | %s (%s)\n", orders[i].orderId,
               orders[i].arrivalMins / 60, orders[i].arrivalMins % 60,
               custName, orders[i].phone);

        if (item.id == orders[i].itemId)
            printf("%s x %d\n", item.name, orders[i].qty);
        else
            printf("Unknown item x %d\n", orders[i].qty);
    }
}