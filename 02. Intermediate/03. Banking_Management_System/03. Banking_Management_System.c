#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store account details
struct Account {
    int accNo;
    char name[50];
    float balance;
};

// Function declarations
void createAccount();
void deposit();
void withdraw();
void displayAccount();

int main() {
    int choice;

    while (1) {
        printf("\n===== BANKING MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Display Account\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: displayAccount(); break;
            case 5: 
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}

// Function to create account
void createAccount() {
    struct Account acc;
    FILE *fp;

    fp = fopen("accounts.dat", "ab"); // open file in append mode

    printf("Enter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Name: ");
    scanf(" %[^\n]", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp); // write data to file

    fclose(fp);

    printf("Account Created Successfully!\n");
}

// Function to deposit money
void deposit() {
    int accNo, found = 0;
    float amount;
    struct Account acc;
    FILE *fp;

    fp = fopen("accounts.dat", "rb+"); // read + write mode

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            acc.balance += amount;

            fseek(fp, -sizeof(acc), SEEK_CUR); // move pointer back
            fwrite(&acc, sizeof(acc), 1, fp); // update record

            printf("Amount Deposited Successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account not found!\n");
    }

    fclose(fp);
}

// Function to withdraw money
void withdraw() {
    int accNo, found = 0;
    float amount;
    struct Account acc;
    FILE *fp;

    fp = fopen("accounts.dat", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            if (acc.balance >= amount) {
                acc.balance -= amount;

                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);

                printf("Withdrawal Successful!\n");
            } else {
                printf("Insufficient Balance!\n");
            }
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account not found!\n");
    }

    fclose(fp);
}

// Function to display account details
void displayAccount() {
    int accNo, found = 0;
    struct Account acc;
    FILE *fp;

    fp = fopen("accounts.dat", "rb");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            printf("\n--- Account Details ---\n");
            printf("Account No: %d\n", acc.accNo);
            printf("Name: %s\n", acc.name);
            printf("Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account not found!\n");
    }

    fclose(fp);
}