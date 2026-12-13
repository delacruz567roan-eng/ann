/*
Name: De La Cruz, Roan N.
Section: BSIT 1-A
Project Title: Roan's Sari-Sari Store Inventory and Sales System
Date: December 4, 2026

Description:
Phase 1 - This program manages the inventory and sales of a
sari-sari store using parallel arrays and strings. Each record
has an item name, category, quantity and price. Special feature:
total inventory value and a low-stock alert (quantity below 5).
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 20
#define NAME_LEN 50
#define CAT_LEN 30
#define INPUT_LEN 100
#define LOW_STOCK_LIMIT 5

/* Function Prototypes */
void initializeStore(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int *n);
void displayInventory(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n);
void addProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int *n);
void updateProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n);
void deleteProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int *n);
void searchProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n);
void sortByName(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n);
void sortByQuantity(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n);
void swapRecords(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int a, int b);
void showInventoryValue(int qtys[], float prices[], int n);
void lowStockAlert(char names[][NAME_LEN], int qtys[], int n);
void buyProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n, float *totalSales);
void readText(const char prompt[], char text[], int size);
int readInt(const char prompt[], int *value);
int readFloat(const char prompt[], float *value);
void toProperCase(char str[]);
void toLowerString(char str[]);
void discardLine(void);

int main()
{
    char names[MAX_ITEMS][NAME_LEN];
    char categories[MAX_ITEMS][CAT_LEN];
    int qtys[MAX_ITEMS];
    float prices[MAX_ITEMS];

    int n = 0;
    int choice = -1;
    int status;
    float totalSales = 0.0f;

    initializeStore(names, categories, qtys, prices, &n);
    lowStockAlert(names, qtys, n);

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
            case 1:  displayInventory(names, categories, qtys, prices, n); break;
            case 2:  addProduct(names, categories, qtys, prices, &n); break;
            case 3:  updateProduct(names, categories, qtys, prices, n); break;
            case 4:  deleteProduct(names, categories, qtys, prices, &n); break;
            case 5:  searchProduct(names, categories, qtys, prices, n); break;
            case 6:  sortByName(names, categories, qtys, prices, n); break;
            case 7:  sortByQuantity(names, categories, qtys, prices, n); break;
            case 8:  showInventoryValue(qtys, prices, n); break;
            case 9:  lowStockAlert(names, qtys, n); break;
            case 10: buyProduct(names, categories, qtys, prices, n, &totalSales); break;
            case 11: printf("\nTotal Sales: PHP %.2f\n", totalSales); break;
            case 0:  printf("\nClosing Store...\n"); break;
            default: printf("\nInvalid choice! Please enter 0 to 11.\n");
        }

    } while(choice != 0);

    return 0;
}

/* Loads the sample products when the program starts */
void initializeStore(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int *n)
{
    strcpy(names[0], "Pancit Canton Original"); strcpy(categories[0], "Noodles");    qtys[0] = 25; prices[0] = 16.00f;
    strcpy(names[1], "Nescafe 3in1 Twin Pack"); strcpy(categories[1], "Beverages");  qtys[1] = 30; prices[1] = 14.00f;
    strcpy(names[2], "Argentina Corned Beef");  strcpy(categories[2], "Canned Goods"); qtys[2] = 3; prices[2] = 38.00f;
    strcpy(names[3], "Silver Swan Soy Sauce");  strcpy(categories[3], "Condiments"); qtys[3] = 40; prices[3] = 10.00f;
    strcpy(names[4], "Safari Corn Chips");      strcpy(categories[4], "Snacks");     qtys[4] = 4;  prices[4] = 8.00f;

    strcpy(names[5], "Lucky Me Beef Mami"); strcpy(categories[5], "Noodles"); qtys[5] = 18; prices[5] = 9.00f;
    strcpy(names[6], "Coca-Cola Mismo"); strcpy(categories[6], "Beverages"); qtys[6] = 24; prices[6] = 20.00f;
    strcpy(names[7], "Ligo Sardines"); strcpy(categories[7], "Canned Goods"); qtys[7] = 2; prices[7] = 25.00f;
    strcpy(names[8], "Datu Puti Vinegar"); strcpy(categories[8], "Condiments"); qtys[8] = 35; prices[8] = 12.00f;
    strcpy(names[9], "Piattos Cheese"); strcpy(categories[9], "Snacks"); qtys[9] = 15; prices[9] = 12.00f;
    strcpy(names[10], "Safeguard Soap"); strcpy(categories[10], "Toiletries"); qtys[10] = 4; prices[10] = 28.00f;

    *n = 11;
}

/* Displays all products in aligned columns with a low-stock flag */
void displayInventory(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n)
{
    int i;

    if(n == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    printf("\n=========================================================================================");
    printf("\n%-4s %-26s %-16s %-6s %-12s %-10s", "No.", "ITEM NAME", "CATEGORY", "QTY", "PRICE", "STATUS");
    printf("\n=========================================================================================");

    for(i = 0; i < n; i++)
    {
        printf("\n%-4d %-26s %-16s %-6d PHP %-8.2f %-10s",
               i + 1, names[i], categories[i], qtys[i], prices[i],
               qtys[i] < LOW_STOCK_LIMIT ? "LOW STOCK" : "OK");
    }

    printf("\n=========================================================================================\n");
}

 /* Adds a new product at the end of the list */
void addProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int *n)
{
    char name[NAME_LEN];
    char category[CAT_LEN];
    int qty;
    float price;

    if(*n >= MAX_ITEMS)
    {
        printf("\nInventory is full! Cannot add more products.\n");
        return;
    }

    readText("\nEnter Item Name: ", name, NAME_LEN);
    if(strlen(name) == 0)
    {
        printf("Item name cannot be empty.\n");
        return;
    }

    readText("Enter Category: ", category, CAT_LEN);
    if(strlen(category) == 0)
    {
        printf("Category cannot be empty.\n");
        return;
    }

    if(readInt("Enter Quantity: ", &qty) != 1 || qty < 0)
    {
        printf("Invalid quantity. It must be a whole number, 0 or higher.\n");
        return;
    }

    if(readFloat("Enter Price: ", &price) != 1 || price < 0)
    {
        printf("Invalid price. It must be 0 or higher.\n");
        return;
    }

    toProperCase(name);
    toProperCase(category);

    strcpy(names[*n], name);
    strcpy(categories[*n], category);
    qtys[*n] = qty;
    prices[*n] = price;
    (*n)++;

    printf("\nProduct added successfully!\n");
}

/* Updates one field (name, category, quantity or price) of a record */
void updateProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n)
{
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

    displayInventory(names, categories, qtys, prices, n);

    if(readInt("Enter product number to update: ", &pos) != 1 || pos < 1 || pos > n)
    {
        printf("Invalid product number.\n");
        return;
    }
    pos--;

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
            strcpy(names[pos], text);
            break;

        case 2:
            readText("New category: ", text, CAT_LEN);
            if(strlen(text) == 0)
            {
                printf("Category cannot be empty.\n");
                return;
            }
            toProperCase(text);
            strcpy(categories[pos], text);
            break;

        case 3:
            if(readInt("New quantity: ", &qty) != 1 || qty < 0)
            {
                printf("Invalid quantity.\n");
                return;
            }
            qtys[pos] = qty;
            break;

        case 4:
            if(readFloat("New price: ", &price) != 1 || price < 0)
            {
                printf("Invalid price.\n");
                return;
            }
            prices[pos] = price;
            break;

        default:
            printf("Invalid field choice.\n");
            return;
    }

    printf("\nProduct updated successfully!\n");

    if(qtys[pos] < LOW_STOCK_LIMIT)
    {
        printf("ALERT: %s is low on stock (%d left).\n", names[pos], qtys[pos]);
    }
}

/* Deletes a record and shifts the remaining records up */
void deleteProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int *n)
{
    int pos;
    int i;

    if(*n == 0)
    {
        printf("\nInventory is empty. Nothing to delete.\n");
        return;
    }

    displayInventory(names, categories, qtys, prices, *n);

    if(readInt("Enter product number to delete: ", &pos) != 1 || pos < 1 || pos > *n)
    {
        printf("Invalid product number.\n");
        return;
    }
    pos--;

    for(i = pos; i < *n - 1; i++)
    {
        strcpy(names[i], names[i + 1]);
        strcpy(categories[i], categories[i + 1]);
        qtys[i] = qtys[i + 1];
        prices[i] = prices[i + 1];
    }

    (*n)--;

    printf("\nProduct deleted successfully!\n");
}

/* Searches by item name (case-insensitive, partial match allowed) */
void searchProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n)
{
    char keyword[NAME_LEN];
    char temp[NAME_LEN];
    int i;
    int found = 0;

    if(n == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    readText("\nEnter item name to search: ", keyword, NAME_LEN);
    toLowerString(keyword);

    printf("\nSearch Results:\n");

    for(i = 0; i < n; i++)
    {
        strcpy(temp, names[i]);
        toLowerString(temp);

        if(strstr(temp, keyword) != NULL)
        {
            printf("%d. %s | %s | Qty: %d | PHP %.2f\n", i + 1, names[i], categories[i], qtys[i], prices[i]);
            found = 1;
        }
    }

    if(!found)
    {
        printf("No matching products found.\n");
    }
}

/* Swaps two records in all parallel arrays so they stay paired */
void swapRecords(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int a, int b)
{
    char tempText[NAME_LEN];
    int tempQty;
    float tempPrice;

    strcpy(tempText, names[a]);
    strcpy(names[a], names[b]);
    strcpy(names[b], tempText);

    strcpy(tempText, categories[a]);
    strcpy(categories[a], categories[b]);
    strcpy(categories[b], tempText);

    tempQty = qtys[a];
    qtys[a] = qtys[b];
    qtys[b] = tempQty;

    tempPrice = prices[a];
    prices[a] = prices[b];
    prices[b] = tempPrice;
}

/* Sorts records alphabetically by item name (A-Z) */
void sortByName(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n)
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
            if(strcmp(names[i], names[j]) > 0)
            {
                swapRecords(names, categories, qtys, prices, i, j);
            }
        }
    }

    printf("\nProducts sorted by name (A-Z).\n");
}

/* Sorts records by quantity, lowest to highest */
void sortByQuantity(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n)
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
            if(qtys[i] > qtys[j])
            {
                swapRecords(names, categories, qtys, prices, i, j);
            }
        }
    }

    printf("\nProducts sorted by quantity (lowest first).\n");
}

/* Special feature: computes the total value of all stock (qty x price) */
void showInventoryValue(int qtys[], float prices[], int n)
{
    int i;
    float total = 0.0f;

    for(i = 0; i < n; i++)
    {
        total += qtys[i] * prices[i];
    }

    printf("\nTotal Inventory Value: PHP %.2f\n", total);
}

/* Special feature: lists every product with quantity below the limit */
void lowStockAlert(char names[][NAME_LEN], int qtys[], int n)
{
    int i;
    int found = 0;

    printf("\n--- LOW-STOCK ALERT (below %d) ---\n", LOW_STOCK_LIMIT);

    for(i = 0; i < n; i++)
    {
        if(qtys[i] < LOW_STOCK_LIMIT)
        {
            printf("! %s - only %d left\n", names[i], qtys[i]);
            found = 1;
        }
    }

    if(!found)
    {
        printf("All products are sufficiently stocked.\n");
    }
}

/* Processes a customer purchase and records the sale */
void buyProduct(char names[][NAME_LEN], char categories[][CAT_LEN], int qtys[], float prices[], int n, float *totalSales)
{
    int pos;
    int qty;

    if(n == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    displayInventory(names, categories, qtys, prices, n);

    if(readInt("Enter product number to buy: ", &pos) != 1 || pos < 1 || pos > n)
    {
        printf("Invalid product number.\n");
        return;
    }
    pos--;

    if(readInt("Enter quantity: ", &qty) != 1 || qty <= 0)
    {
        printf("Invalid quantity. It must be greater than zero.\n");
        return;
    }

    if(qty > qtys[pos])
    {
        printf("Insufficient stock. Available: %d\n", qtys[pos]);
        return;
    }

    qtys[pos] -= qty;
    *totalSales += prices[pos] * qty;

    printf("\nPurchase Successful!\n");
    printf("Item: %s\nQuantity: %d\nAmount Due: PHP %.2f\n", names[pos], qty, prices[pos] * qty);

    if(qtys[pos] < LOW_STOCK_LIMIT)
    {
        printf("ALERT: %s is now low on stock (%d left).\n", names[pos], qtys[pos]);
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
