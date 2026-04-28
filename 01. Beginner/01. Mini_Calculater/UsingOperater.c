#include <stdio.h>

int main()
{
    char operator;
    float num1, num2,result;
    int n1,n2, result_int;

    printf("Enter an operator (+, -, *, /, %%): ");
    scanf("%c", &operator);

    printf("Enter two numbers: ");
    scanf("%f %f", &num1, &num2);

    if (operator == '+')
    {
        result = num1 + num2;
        printf("%f + %f = %f\n", num1, num2, result);
    }
    else if (operator == '-')
    {
        result = num1 - num2;
        printf("%f - %f = %f\n", num1, num2, result);
    }
    else if (operator == '*')
    {
        result = num1 * num2;
        printf("%f* %f = %f\n", num1, num2, result);
    }
    else if (operator == '/')
    {
        if (num2 != 0)
        {
            result = num1 / num2;
            printf("%f/ %f = %f\n", num1, num2, result);
        }
        else
        {
            printf("Error: Division by zero is not allowed.\n");
        }
    }
    else if (operator == '%')
    { // New block for modulus
        if (num2 != 0)
        {
            result_int= n1 % n2;
            printf("%d %% %d = %d\n", n1, n2, result_int);
        }
        else
        {
            printf("Error: Modulo by zero is not allowed.\n");
        }
    }
    else
    {
        printf("Error: Invalid operator entered.\n");
    }

    return 0;
}