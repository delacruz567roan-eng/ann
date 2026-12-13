/*
Name: De La Cruz, Roan N.
Section: BSIT 1-A
Project Title: Roan's Sari-Sari Store Inventory and Sales System
Date: December 4, 2026

Description:
Phase 2 - This program manages the inventory and sales of a
sari-sari store using an array of structures and pointers.
Each record has an item name, category, quantity and price.
Special feature: total inventory value and a low-stock alert
(quantity below 5).
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 20
#define NAME_LEN 50
#define CAT_LEN 30
#define INPUT_LEN 100
#define LOW_STOCK_LIMIT 5

/* Structure Definition */
struct Item
{
    char name[NAME_LEN];
    char category[CAT_LEN];
    int quantity;
    float price;
};

/* Function Prototypes */
void initializeStore(struct Item *items, int *n);
void displayInventory(const struct Item *items, int n);
void addProduct(struct Item *items, int *n);
void updateProduct(struct Item *items, int n);
void deleteProduct(struct Item *items, int *n);
void searchProduct(const struct Item *items, int n);
void sortByName(struct Item *items, int n);
void sortByQuantity(struct Item *items, int n);
void swapItems(struct Item *a, struct Item *b);
void showInventoryValue(const struct Item *items, int n);
void lowStockAlert(const struct Item *items, int n);
void buyProduct(struct Item *items, int n, float *totalSales);
void readText(const char prompt[], char text[], int size);
int readInt(const char prompt[], int *value);
int readFloat(const char prompt[], float *value);
void toProperCase(char str[]);
void toLowerString(char str[]);
void discardLine(void);

int main()
{
    struct Item items[MAX_ITEMS];

    int n = 0;
    int choice = -1;
    int status;
    float totalSales = 0.0f;

    initializeStore(items, &n);
    lowStockAlert(items, n);

    do
    {
        printf("\n====================================");
        printf("\nROAN'S SARI-SARI STORE");
        printf("\n====================================");
        printf("\n 1. View Products");
        printf("\n 2. Add Product");
        printf("\n 3. Update Product");
        printf("\n 4. Delete Product");
        printf("\n 5. Search Product");
        printf("\n 6. Sort By Name (A-Z)");
        printf("\n 7. Sort By Quantity");
        printf("\n 8. Total Inventory Value");
        printf("\n 9. Low-Stock Alert");
        printf("\n10. Buy Product");
        printf("\n11. View Total Sales");
        printf("\n 0. Exit");
        printf("\n------------------------------------\n");

        status = readInt("Enter Choice: ", &choice);

        if(status == -1)
        {
            choice = 0;
        }
        else if(status == 0)
        {
            choice = -1;
        }

        switch(choice)
        {
            case 1:  displayInventory(items, n); break;
            case 2:  addProduct(items, &n); break;
            case 3:  updateProduct(items, n); break;
            case 4:  deleteProduct(items, &n); break;
            case 5:  searchProduct(items, n); break;
            case 6:  sortByName(items, n); break;
            case 7:  sortByQuantity(items, n); break;
            case 8:  showInventoryValue(items, n); break;
            case 9:  lowStockAlert(items, n); break;
            case 10: buyProduct(items, n, &totalSales); break;
            case 11: printf("\nTotal Sales: PHP %.2f\n", totalSales); break;
            case 0:  printf("\nClosing Store...\n"); break;
            default: printf("\nInvalid choice! Please enter 0 to 11.\n");
        }

    } while(choice != 0);

    return 0;
}

/* Loads the sample products when the program starts */
void initializeStore(struct Item *items, int *n)
{
    strcpy(items[0].name, "Pancit Canton Original"); strcpy(items[0].category, "Noodles");
    items[0].quantity = 25; items[0].price = 16.00f;

    strcpy(items[1].name, "Nescafe 3in1 Twin Pack"); strcpy(items[1].category, "Beverages");
    items[1].quantity = 30; items[1].price = 14.00f;

    strcpy(items[2].name, "Argentina Corned Beef");  strcpy(items[2].category, "Canned Goods");
    items[2].quantity = 3;  items[2].price = 38.00f;

    strcpy(items[3].name, "Silver Swan Soy Sauce");  strcpy(items[3].category, "Condiments");
    items[3].quantity = 40; items[3].price = 10.00f;

    strcpy(items[4].name, "Safari Corn Chips");      strcpy(items[4].category, "Snacks");
    items[4].quantity = 4;  items[4].price = 8.00f;

    strcpy(items[5].name, "Lucky Me Beef Mami"); strcpy(items[5].category, "Noodles");
    items[5].quantity = 18; items[5].price = 9.00f;

    strcpy(items[6].name, "Coca-Cola Mismo"); strcpy(items[6].category, "Beverages");
    items[6].quantity = 24; items[6].price = 20.00f;

    strcpy(items[7].name, "Ligo Sardines"); strcpy(items[7].category, "Canned Goods");
    items[7].quantity = 2; items[7].price = 25.00f;

    strcpy(items[8].name, "Datu Puti Vinegar"); strcpy(items[8].category, "Condiments");
    items[8].quantity = 35; items[8].price = 12.00f;

    strcpy(items[9].name, "Piattos Cheese"); strcpy(items[9].category, "Snacks");
    items[9].quantity = 15; items[9].price = 12.00f;

    strcpy(items[10].name, "Safeguard Soap"); strcpy(items[10].category, "Toiletries");
    items[10].quantity = 4; items[10].price = 28.00f;

    *n = 11;
}

/* Displays all products in aligned columns (walks the array with a pointer) */
void displayInventory(const struct Item *items, int n)
{
    const struct Item *p;
    int number = 1;

    if(n == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    printf("\n=========================================================================================");
    printf("\n%-4s %-26s %-16s %-6s %-12s %-10s", "No.", "ITEM NAME", "CATEGORY", "QTY", "PRICE", "STATUS");
    printf("\n=========================================================================================");

    for(p = items; p < items + n; p++)
    {
        printf("\n%-4d %-26s %-16s %-6d PHP %-8.2f %-10s",
               number++, p->name, p->category, p->quantity, p->price,
               p->quantity < LOW_STOCK_LIMIT ? "LOW STOCK" : "OK");
    }

    printf("\n=========================================================================================\n");
}

/* Adds a new product at the end of the list */
void addProduct(struct Item *items, int *n)
{
    struct Item newItem;
    struct Item *slot;

    if(*n >= MAX_ITEMS)
    {
        printf("\nInventory is full! Cannot add more products.\n");
        return;
    }

    readText("\nEnter Item Name: ", newItem.name, NAME_LEN);
    if(strlen(newItem.name) == 0)
    {
        printf("Item name cannot be empty.\n");
        return;
    }

    readText("Enter Category: ", newItem.category, CAT_LEN);
    if(strlen(newItem.category) == 0)
    {
        printf("Category cannot be empty.\n");
        return;
    }

    if(readInt("Enter Quantity: ", &newItem.quantity) != 1 || newItem.quantity < 0)
    {
        printf("Invalid quantity. It must be a whole number, 0 or higher.\n");
        return;
    }

    if(readFloat("Enter Price: ", &newItem.price) != 1 || newItem.price < 0)
    {
        printf("Invalid price. It must be 0 or higher.\n");
        return;
    }

    toProperCase(newItem.name);
    toProperCase(newItem.category);

    slot = items + *n;
    *slot = newItem;
    (*n)++;

    printf("\nProduct added successfully!\n");
}

/* Updates one field (name, category, quantity or price) of a record */
void updateProduct(struct Item *items, int n)
{
    struct Item *p;
    int pos;
    int field;
    char text[NAME_LEN];
    int qty;
    float price;

    if(n == 0)
    {
        printf("\nInventory is empty. Nothing to update.\n");
        return;
    }

    displayInventory(items, n);

    if(readInt("Enter product number to update: ", &pos) != 1 || pos < 1 || pos > n)
    {
        printf("Invalid product number.\n");
        return;
    }
    p = items + (pos - 1);

    printf("\n1. Item Name\n2. Category\n3. Quantity\n4. Price\n");

    if(readInt("Field to update: ", &field) != 1)
    {
        printf("Invalid field choice.\n");
        return;
    }

    switch(field)
    {
        case 1:
            readText("New item name: ", text, NAME_LEN);
            if(strlen(text) == 0)
            {
                printf("Item name cannot be empty.\n");
                return;
            }
            toProperCase(text);
            strcpy(p->name, text);
            break;

        case 2:
            readText("New category: ", text, CAT_LEN);
            if(strlen(text) == 0)
            {
                printf("Category cannot be empty.\n");
                return;
            }
            toProperCase(text);
            strcpy(p->category, text);
            break;

        case 3:
            if(readInt("New quantity: ", &qty) != 1 || qty < 0)
            {
                printf("Invalid quantity.\n");
                return;
            }
            p->quantity = qty;
            break;

        case 4:
            if(readFloat("New price: ", &price) != 1 || price < 0)
            {
                printf("Invalid price.\n");
                return;
            }
            p->price = price;
            break;

        default:
            printf("Invalid field choice.\n");
            return;
    }

    printf("\nProduct updated successfully!\n");

    if(p->quantity < LOW_STOCK_LIMIT)
    {
        printf("ALERT: %s is low on stock (%d left).\n", p->name, p->quantity);
    }
}

/* Deletes a record and shifts the remaining records up */
void deleteProduct(struct Item *items, int *n)
{
    struct Item *p;
    int pos;

    if(*n == 0)
    {
        printf("\nInventory is empty. Nothing to delete.\n");
        return;
    }

    displayInventory(items, *n);

    if(readInt("Enter product number to delete: ", &pos) != 1 || pos < 1 || pos > *n)
    {
        printf("Invalid product number.\n");
        return;
    }

    for(p = items + (pos - 1); p < items + *n - 1; p++)
    {
        *p = *(p + 1);
    }

    (*n)--;

    printf("\nProduct deleted successfully!\n");
}

/* Searches by item name (case-insensitive, partial match allowed) */
void searchProduct(const struct Item *items, int n)
{
    const struct Item *p;
    char keyword[NAME_LEN];
    char temp[NAME_LEN];
    int found = 0;

    if(n == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    readText("\nEnter item name to search: ", keyword, NAME_LEN);
    toLowerString(keyword);

    printf("\nSearch Results:\n");

    for(p = items; p < items + n; p++)
    {
        strcpy(temp, p->name);
        toLowerString(temp);

        if(strstr(temp, keyword) != NULL)
        {
            printf("%d. %s | %s | Qty: %d | PHP %.2f\n",
                   (int)(p - items) + 1, p->name, p->category, p->quantity, p->price);
            found = 1;
        }
    }

    if(!found)
    {
        printf("No matching products found.\n");
    }
}

/* Swaps two records using pointers */
void swapItems(struct Item *a, struct Item *b)
{
    struct Item temp;

    temp = *a;
    *a = *b;
    *b = temp;
}

/* Sorts records alphabetically by item name (A-Z) */
void sortByName(struct Item *items, int n)
{
    int i;
    int j;

    if(n == 0)
    {
        printf("\nInventory is empty. Nothing to sort.\n");
        return;
    }

    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(strcmp((items + i)->name, (items + j)->name) > 0)
            {
                swapItems(items + i, items + j);
            }
        }
    }

    printf("\nProducts sorted by name (A-Z).\n");
}

/* Sorts records by quantity, lowest to highest */
void sortByQuantity(struct Item *items, int n)
{
    int i;
    int j;

    if(n == 0)
    {
        printf("\nInventory is empty. Nothing to sort.\n");
        return;
    }

    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if((items + i)->quantity > (items + j)->quantity)
            {
                swapItems(items + i, items + j);
            }
        }
    }

    printf("\nProducts sorted by quantity (lowest first).\n");
}

/* Special feature: computes the total value of all stock (qty x price) */
void showInventoryValue(const struct Item *items, int n)
{
    const struct Item *p;
    float total = 0.0f;

    for(p = items; p < items + n; p++)
    {
        total += p->quantity * p->price;
    }

    printf("\nTotal Inventory Value: PHP %.2f\n", total);
}

/* Special feature: lists every product with quantity below the limit */
void lowStockAlert(const struct Item *items, int n)
{
    const struct Item *p;
    int found = 0;

    printf("\n--- LOW-STOCK ALERT (below %d) ---\n", LOW_STOCK_LIMIT);

    for(p = items; p < items + n; p++)
    {
        if(p->quantity < LOW_STOCK_LIMIT)
        {
            printf("! %s - only %d left\n", p->name, p->quantity);
            found = 1;
        }
    }

    if(!found)
    {
        printf("All products are sufficiently stocked.\n");
    }
}

/* Processes a customer purchase and records the sale */
void buyProduct(struct Item *items, int n, float *totalSales)
{
    struct Item *p;
    int pos;
    int qty;

    if(n == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    displayInventory(items, n);

    if(readInt("Enter product number to buy: ", &pos) != 1 || pos < 1 || pos > n)
    {
        printf("Invalid product number.\n");
        return;
    }
    p = items + (pos - 1);

    if(readInt("Enter quantity: ", &qty) != 1 || qty <= 0)
    {
        printf("Invalid quantity. It must be greater than zero.\n");
        return;
    }

    if(qty > p->quantity)
    {
        printf("Insufficient stock. Available: %d\n", p->quantity);
        return;
    }

    p->quantity -= qty;
    *totalSales += p->price * qty;

    printf("\nPurchase Successful!\n");
    printf("Item: %s\nQuantity: %d\nAmount Due: PHP %.2f\n", p->name, qty, p->price * qty);

    if(p->quantity < LOW_STOCK_LIMIT)
    {
        printf("ALERT: %s is now low on stock (%d left).\n", p->name, p->quantity);
    }
}

/* Reads a line of text safely; extra characters are discarded so the array cannot overflow */
void readText(const char prompt[], char text[], int size)
{
    char line[INPUT_LEN];

    printf("%s", prompt);

    if(fgets(line, sizeof(line), stdin) == NULL)
    {
        text[0] = '\0';
        return;
    }

    if(strchr(line, '\n') == NULL)
    {
        discardLine();
    }

    line[strcspn(line, "\n")] = '\0';
    strncpy(text, line, size - 1);
    text[size - 1] = '\0';
}

/* Reads a whole number; returns 1 if valid, 0 if invalid, -1 on end of input */
int readInt(const char prompt[], int *value)
{
    char line[INPUT_LEN];
    char extra;

    printf("%s", prompt);

    if(fgets(line, sizeof(line), stdin) == NULL)
    {
        return -1;
    }

    if(strchr(line, '\n') == NULL)
    {
        discardLine();
    }

    return sscanf(line, "%d %c", value, &extra) == 1;
}

/* Reads a decimal number; returns 1 if valid, 0 if invalid, -1 on end of input */
int readFloat(const char prompt[], float *value)
{
    char line[INPUT_LEN];
    char extra;

    printf("%s", prompt);

    if(fgets(line, sizeof(line), stdin) == NULL)
    {
        return -1;
    }

    if(strchr(line, '\n') == NULL)
    {
        discardLine();
    }

    return sscanf(line, "%f %c", value, &extra) == 1;
}

/* Formats text in proper case (first letter of each word capitalized) */
void toProperCase(char str[])
{
    int i;
    int newWord = 1;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(isalpha((unsigned char)str[i]))
        {
            str[i] = newWord ? toupper((unsigned char)str[i]) : tolower((unsigned char)str[i]);
            newWord = 0;
        }
        else
        {
            newWord = isspace((unsigned char)str[i]) ? 1 : newWord;
        }
    }
}

/* Converts a string to lowercase */
void toLowerString(char str[])
{
    int i;

    for(i = 0; str[i] != '\0'; i++)
    {
        str[i] = tolower((unsigned char)str[i]);
    }
}

/* Removes leftover characters from the input buffer */
void discardLine(void)
{
    int c;

    while((c = getchar()) != '\n' && c != EOF)
    {
    }
}
