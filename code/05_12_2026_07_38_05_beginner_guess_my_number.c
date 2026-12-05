#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Set range of numbers (0-100)
    int min = 0;
    int max = 100;

    // Generate a random number within the range
    int targetNumber = rand() % (max - min + 1) + min;

    printf("Guess My Number! I'm thinking of a number between 0 and 100.\n");

    while(1) {
        // Get user's guess
        int guess;
        printf("Enter your guess: ");
        scanf("%d", &guess);

        // Check if the guess is correct
        if(guess == targetNumber) {
            printf(" Congratulations! You guessed my number.\n");
            break;
        }
        else if(guess < targetNumber) {
            printf("Too low. Guess again!\n");
        }
        else {
            printf("Too high. Guess again!\n");
        }
    }

    return 0;
}