#include <stdio.h>
#include <stdlib.h>

// Function declarations
void writeFile();
void readFile();
void appendFile();

int main() {
    int choice;

    while (1) {
        printf("\n===== MINI TEXT EDITOR =====\n");
        printf("1. Write File (Overwrite)\n");
        printf("2. Read File\n");
        printf("3. Append Text\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: writeFile(); break;
            case 2: readFile(); break;
            case 3: appendFile(); break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}

// Function to write (create/overwrite file)
void writeFile() {
    FILE *fp;
    char ch;

    fp = fopen("text.txt", "w"); // open file in write mode

    printf("Enter text (press # to stop):\n");

    getchar(); // clear buffer

    while ((ch = getchar()) != '#') {
        fputc(ch, fp); // write character to file
    }

    fclose(fp);

    printf("File written successfully!\n");
}

// Function to read file
void readFile() {
    FILE *fp;
    char ch;

    fp = fopen("text.txt", "r"); // open file in read mode

    if (fp == NULL) {
        printf("File does not exist!\n");
        return;
    }

    printf("\n--- File Content ---\n");

    while ((ch = fgetc(fp)) != EOF) {
        putchar(ch); // print character
    }

    fclose(fp);
}

// Function to append text
void appendFile() {
    FILE *fp;
    char ch;

    fp = fopen("text.txt", "a"); // open file in append mode

    printf("Enter text to append (press # to stop):\n");

    getchar(); // clear buffer

    while ((ch = getchar()) != '#') {
        fputc(ch, fp); // add text at end
    }

    fclose(fp);

    printf("Text appended successfully!\n");
}