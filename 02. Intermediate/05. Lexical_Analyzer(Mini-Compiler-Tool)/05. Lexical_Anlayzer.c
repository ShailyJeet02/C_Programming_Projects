#include <stdio.h>
#include <string.h>
#include <ctype.h>

// List of keywords
char keywords[][10] = {
    "int", "float", "if", "else", "while", "return", "char", "for"
};
int keywordCount = 8;

// Function to check keyword
int isKeyword(char word[]) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// Function to check operator
int isOperator(char ch) {
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=');
}

// Function to check special symbol
int isSpecialSymbol(char ch) {
    return (ch == ';' || ch == ',' || ch == '(' || ch == ')' || ch == '{' || ch == '}');
}

// Function to analyze file
void analyzeFile() {
    FILE *fp;
    char ch, buffer[50];
    int i = 0;

    fp = fopen("input.c", "r");

    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    printf("\n--- Tokens ---\n");

    while ((ch = fgetc(fp)) != EOF) {

        // If character is letter or digit → build word
        if (isalnum(ch)) {
            buffer[i++] = ch;
        }
        else {
            // End of word
            if (i != 0) {
                buffer[i] = '\0';
                i = 0;

                // Check token type
                if (isKeyword(buffer))
                    printf("%s : Keyword\n", buffer);
                else if (isdigit(buffer[0]))
                    printf("%s : Number\n", buffer);
                else
                    printf("%s : Identifier\n", buffer);
            }

            // Check operator
            if (isOperator(ch))
                printf("%c : Operator\n", ch);

            // Check special symbol
            if (isSpecialSymbol(ch))
                printf("%c : Special Symbol\n", ch);
        }
    }

    fclose(fp);
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n===== MINI LEXICAL ANALYZER =====\n");
        printf("1. Analyze File\n");
        printf("2. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: analyzeFile(); break;
            case 2: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}