//number guessing game with fixed number

#include <stdio.h>
int main()
{
    printf("Welcome To Number Guessing Game!\n");
    int guess;
    int secret = 51;

    printf("Enter a Number(1-100) : ");

    do
    {
        scanf("%d", &guess);

        if (guess > secret)
        {
            printf("Too High!\n");
            printf("Try Again!");
        }
        else if (guess < secret)
        {
            printf("Too Low!\n");
            printf("Try Again!");
        }
        else
        {
            printf("Congratulation!\n");
            printf("You got it!\n");
        }
    }while(guess != secret);

    printf("You got it! The number was 51.");
    return 0;
}