#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store book details
struct Book {
    int id;
    char name[50];
    char author[50];
    int issued; // 0 = Available, 1 = Issued
};

// Add new book to file
void addBook() {
    FILE *fp;
    struct Book b;

    // Open file in append mode
    fp = fopen("library.dat", "ab");

    // Taking input
    printf("Enter Book ID: ");
    scanf("%d", &b.id);

    printf("Enter Book Name: ");
    scanf(" %[^\n]", b.name);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", b.author);

    // Default book is available
    b.issued = 0;

    // Write data into file
    fwrite(&b, sizeof(b), 1, fp);

    fclose(fp);
    printf("Book added successfully!\n");
}

// Display all books
void viewBooks() {
    FILE *fp;
    struct Book b;

    // Open file in read mode
    fp = fopen("library.dat", "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Book List ---\n");

    // Read each record one by one
    while (fread(&b, sizeof(b), 1, fp)) {

        // Print details
        printf("ID: %d | Name: %s | Author: %s | Status: %s\n",
               b.id, b.name, b.author,
               b.issued ? "Issued" : "Available");
    }

    fclose(fp);
}

// Issue book (change status to issued)
void issueBook() {
    FILE *fp;
    struct Book b;
    int id, found = 0;

    // Open file for reading and writing
    fp = fopen("library.dat", "rb+");

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    // Search book
    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {

            if (b.issued == 1) {
                printf("Book already issued!\n");
            } else {
                b.issued = 1;

                // Move pointer back to overwrite same record
                fseek(fp, -sizeof(b), SEEK_CUR);

                fwrite(&b, sizeof(b), 1, fp);
                printf("Book issued successfully!\n");
            }

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book not found!\n");
    }

    fclose(fp);
}

// Return book (change status to available)
void returnBook() {
    FILE *fp;
    struct Book b;
    int id, found = 0;

    fp = fopen("library.dat", "rb+");

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {

            if (b.issued == 0) {
                printf("Book is already available!\n");
            } else {
                b.issued = 0;

                fseek(fp, -sizeof(b), SEEK_CUR);
                fwrite(&b, sizeof(b), 1, fp);

                printf("Book returned successfully!\n");
            }

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book not found!\n");
    }

    fclose(fp);
}

// Main function with menu
int main() {
    int choice;

    while (1) {
        printf("\n--- Library Management System ---\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Call functions based on user choice
        switch (choice) {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: issueBook(); break;
            case 4: returnBook(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}