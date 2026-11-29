


#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

// Structure to store item details
struct Item {
    int id;
    char name[30];
    char category[30];
    char colour[20];
    char location[30];
    int status;
};

// Array to store items
struct Item items[MAX];

int count = 0;
int nextID = 101;

// Function declarations
int compareNames(char a[], char b[]);
void saveItems();
void loadItems();
void reportItem(int status);
void findItem();
void viewItems();
void sortItems();
int compareForSort(char a[], char b[]);

// Function to report a lost or found item
void reportItem(int status) {

    if (count == MAX) {
        printf("Storage is full!\n");
        return;
    }

    items[count].id = nextID++;
    items[count].status = status;

    printf("\nEnter item name: ");
    scanf(" %29[^\n]", items[count].name);

    printf("Enter category: ");
    scanf(" %29[^\n]", items[count].category);

    printf("Enter colour: ");
    scanf(" %19[^\n]", items[count].colour);

    printf("Enter location: ");
    scanf(" %29[^\n]", items[count].location);

    printf("\nItem reported successfully!\n");
    printf("Your Item ID is: %d\n", items[count].id);

    count++;
    saveItems();

    // Check for possible matches
    int match = 0;

    for (int i = 0; i < count - 1; i++) {

        if (items[i].status != status &&
            compareNames(items[i].category, items[count - 1].category) == 1 &&
            compareNames(items[i].colour, items[count - 1].colour) == 1) {

            printf("\nPossible Match Found!\n");
            printf("Matching Item ID: %d\n", items[i].id);
            printf("Item Name: %s\n", items[i].name);
            printf("Colour: %s\n", items[i].colour);
            printf("Location: %s\n", items[i].location);

            match = 1;
        }
    }

    if (match == 0) {
        printf("\nNo match found yet.\n");
    }
}

// Function to find an item using Linear Search
void findItem() {

    char searchName[30];
    int found = 0;

    printf("\nEnter item name to search: ");
    scanf(" %29[^\n]", searchName);

    for (int i = 0; i < count; i++) {

        if (compareNames(items[i].name, searchName) == 1) {

            printf("\nItem Found!\n");
            printf("Item ID: %d\n", items[i].id);
            printf("Name: %s\n", items[i].name);
            printf("Category: %s\n", items[i].category);
            printf("Colour: %s\n", items[i].colour);
            printf("Location: %s\n", items[i].location);

            if (items[i].status == 1)
                printf("Status: Lost\n");
            else
                printf("Status: Found\n");

            found = 1;
        }
    }

    if (found == 0) {
        printf("\nNo matching item found.\n");
    }
}

// Function to display all reported items
void viewItems() {

    if (count == 0) {
        printf("\nNo items have been reported yet.\n");
        return;
    }

    printf("\n========== ALL REPORTED ITEMS ==========\n");

    for (int i = 0; i < count; i++) {

        printf("\nItem ID: %d\n", items[i].id);
        printf("Name: %s\n", items[i].name);
        printf("Category: %s\n", items[i].category);
        printf("Colour: %s\n", items[i].colour);
        printf("Location: %s\n", items[i].location);

        if (items[i].status == 1)
            printf("Status: Lost\n");
        else
            printf("Status: Found\n");

        printf("---------------------------------------\n");
    }
}

// Function to sort items using Insertion Sort
void sortItems() {

    for (int i = 1; i < count; i++) {

        struct Item key = items[i];
        int j = i - 1;

        while (j >= 0 &&
              compareForSort(items[j].name, key.name) > 0) {

            items[j + 1] = items[j];
            j--;
        }

        items[j + 1] = key;
    }

    printf("\nItems sorted alphabetically!\n");
    saveItems();
}

// Function to compare two names without case sensitivity
int compareNames(char a[], char b[]) {

    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {

        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i])) {
            return 0;
        }

        i++;
    }

    if (a[i] == '\0' && b[i] == '\0')
        return 1;

    return 0;
}


int compareForSort(char a[], char b[]) {
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        char x = tolower((unsigned char)a[i]);
        char y = tolower((unsigned char)b[i]);

        if (x != y)
            return x - y;

        i++;
    }

    return tolower((unsigned char)a[i]) -
           tolower((unsigned char)b[i]);
}


// Function to save all items in a file
void saveItems() {

    FILE *file = fopen("items.txt", "w");

    if (file == NULL) {
        printf("Error saving records!\n");
        return;
    }

    for (int i = 0; i < count; i++) {

        fprintf(file, "%d|%d|%s|%s|%s|%s\n",
                items[i].id,
                items[i].status,
                items[i].name,
                items[i].category,
                items[i].colour,
                items[i].location);
    }

    fclose(file);
    printf("Records saved successfully!\n");
}

// Function to load previously saved items
void loadItems() {

    FILE *file = fopen("items.txt", "r");

    if (file == NULL) {
        printf("No previous records found.\n");
        return;
    }

    while (count < MAX &&
           fscanf(file, "%d|%d|%29[^|]|%29[^|]|%19[^|]|%29[^\n]",
                  &items[count].id,
                  &items[count].status,
                  items[count].name,
                  items[count].category,
                  items[count].colour,
                  items[count].location) == 6) {

        if (items[count].id >= nextID) {
            nextID = items[count].id + 1;
        }

        count++;
    }

    fclose(file);
    printf("%d previous records loaded.\n", count);
}

// Main function
int main() {

    int choice;

    loadItems();

    do {
        printf("\n================================\n");
        printf(" SMART LOST-AND-FOUND MATCHER\n");
        printf("================================\n");

        printf("1. Report a Lost Item\n");
        printf("2. Report a Found Item\n");
        printf("3. Find an Item\n");
        printf("4. View All Items\n");
        printf("5. Sort Items by Name (A-Z)\n");
        printf("6. Exit\n");

       printf("\nEnter your choice: ");

       if (scanf("%d", &choice) != 1) {
           printf("Invalid input! Please enter a number.\n");

            while (getchar() != '\n');

            choice = 0;
               continue;
}
        switch (choice) {

            case 1:
                reportItem(1);
                break;

            case 2:
                reportItem(2);
                break;

            case 3:
                findItem();
                break;

            case 4:
                viewItems();
                break;

            case 5:
                sortItems();
                viewItems();
                break;

            case 6:
                saveItems();
                
                printf("Thank you for using the program!\n");
                 
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
