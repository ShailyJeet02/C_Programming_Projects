#include <stdio.h>
int main()
{
    int choice;
    float a, b, result;

    printf("Enter First Number : ");
    scanf("%f", &a);

    printf("Enter Second Number : ");
    scanf("%f", &b);

    printf("\nChoose Operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");

    printf("Enter your choice(1-4): ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        result = a + b;
        printf("Sum = %f", result);
        break;
    case 2:
        result = a - b;
        printf("Difference = %f", result);
        break;
    case 3:
        result = a * b;
        printf("Multiplication = %f", result);
        break;

    case 4:
        if (b != 0)
        {
            result = a / b;
            printf("Product : %f", result);
        }
        else
        {
            printf("Division by zero is not allowed ");
        }
    default:
        printf("Invalid choice");
        break;
    }
    return 0;
}