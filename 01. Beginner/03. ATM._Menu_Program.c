#include <stdio.h>

int main()
{

    int choice;
    float balance = 10000, amount;
    do
    {

        printf("==========ATM MENU============\n");
        printf("1. Check Balance\n");
        printf("2. Withdraw Money\n");
        printf("3. Deposit Money\n");
        printf("4. Exit\n");

        printf("\nEnter your choice : ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Your current balance is : %f\n", balance);
        }
        else if (choice == 2)
        {
            printf("Enter Amount to withdraw: ");
            scanf("%f", &amount);

            if (amount <= balance)
            {
                balance = balance - amount;
                printf("Please collect your cash.\n");
                printf("Remaining balance : %f\n", balance);
            }
            else
            {
                printf("Insufficient balance!\n");
            }
        }
        else if (choice == 3)
        {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);
            balance = balance + amount;
            printf("Amount deposited successfully.\n");
        }
        else if (choice == 4)
        {
            printf("Thank you for using ATM.\n");
        }
        else
        {
            printf("Invalid choice! Please Try Again.\n");
        }
    } while (choice != 4);
    return 0;
}