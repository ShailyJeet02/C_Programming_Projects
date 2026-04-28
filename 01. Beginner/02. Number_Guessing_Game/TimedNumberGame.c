#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main()
{
    // 1. Shuffle the numbers using current time
    srand(time(NULL));

    // 2. Computer picks a random number between 1 and 100
    int secret = rand() % 100 + 1;
    int guess;

    time_t startTime = time(NULL); // start time

    printf("You have 22 seconds to guess the number!\n");

    printf("There is a secret number. Can you guess it?\n");

    while (1)
    {

        time_t currentTime = time(NULL); // current time

        if (difftime(currentTime, startTime) >= 22)
        {
            printf("Time's Up! You lost.\n");
            printf("The secret number was : %d", secret);
            break;
        }

        printf("Enter your guess: "); // 3. Keep asking until the user is correct
        scanf("%d", &guess);

        if (guess == secret)
        {
            printf("Correct! You won!\n");
            break; // Stop the loop
        }
        else if (guess > secret)
        {
            printf("Try a smaller number.\n");
        }
        else
        {
            printf("Try a bigger number.\n");
        }
    }

    return 0;
}
