#include <stdio.h>
int armstrong() // armstrong function start here
{
    // Ask user about Rule
    char choice;
    printf("Welcome To Armstrong Function.\n");
    printf("Do you want to know the rule of Armstrong Number? (Y/N) : ");
    scanf(" %c", &choice);

    if (choice == 'Y' || choice == 'y')
    {
         printf("\n---Armstrong Number Rule ---\n");
        printf("If sum of each digit raised to the power of total digits\n");
        printf("is equal to the original number, then it is an Armstrong Number.\n");
        printf("Now! Let's Start.\n");
    }

    int num, result;
    printf("Enter a number for Armstrong Number: ");
    scanf("%d", &num);
    int rem, temp, sum = 0;
    temp = num;
    while (temp > 0)
    {
        rem = temp % 10;
        sum = sum + rem * rem * rem;
        temp = temp / 10;
    }
    if (num == sum)
        printf("Yes! This is Armstrong Number");
    else
        printf("Not Armstrong Number");
}

int isPalindrome() // palindrome function start here
{
     // Ask user about Rule
    char choice;
    printf("Welcome To Palindrome Function.\n");
    printf("Do you want to know the rule of Palindrome Number? (Y/N) : ");
    scanf(" %c", &choice);

       if (choice == 'Y' || choice == 'y')
    {
         printf("\n---Palindrome Number Rule ---\n");
        printf("If the number remains the same when reversed.\n");
        printf("Then it is called a Palindrome Number.\n");
        printf("Now! Let's Start.\n");
    }


    int num, rev = 0, rem, original;

    printf("Enter number for palindrome check: ");
    scanf("%d", &num);

    original = num;

    while (num > 0)
    {
        rem = num % 10;
        rev = rev * 10 + rem;
        num = num / 10;
    }
    if (original == rev)
        printf("Palindrome number\n");
    else
        printf("Not a  palindrome number\n");
}

// main block
int main()
{
    int choice;
    printf("Choose an Option:\n");
    printf("1. check Palindrome Number \n");
    printf("2. Check Armstrong \n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
        isPalindrome();
        break;
    case 2:
        armstrong();
        break;
    default:
        printf("Invalid choice\n");
        printf("Try Again!");
    }
    return 0;
}
