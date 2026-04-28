#include<stdio.h>
#include<stdlib.h>
int main()
{
    printf("Welcome To Number Guessing Game!\n");

    int magic_seed; 
    int secret;

// 1. Asking for the "key" from the user
printf("Enter any number to start the game: ");
scanf("%d", &magic_seed);

// 2. Setting the random number generator with that seed
srand(magic_seed); 

// 3. Generating the secret number
secret = (rand() % 100) + 1;

 do
    {
        // 4. Enter number for guess
        printf("Enter your Guess : \n");

        scanf("%d", &magic_seed);

        if (magic_seed > secret)
        {
            printf("Too High!\n");
            printf("Try Again!");
        }
        else if (magic_seed< secret)
        {
            printf("Too Low!\n");
            printf("Try Again!");
        }
        else
        {
            printf("Congratulation!\n");
            printf("You got it!\n");
        }
    }while(magic_seed != secret);

    printf("You got it! The number was %d.",secret);
    return 0;
}