#include <iostream>
#include <ctime>
#include <cstdlib>

int main() {
    // Seed random number generator
    srand(static_cast<unsigned int>(time(0)));

    // Set the range for the randomly generated number
    const int min = 1;
    const int max = 100;

    // Generate a random number within the set range
    int secretNumber = min + rand() % (max - min + 1);

    // Initialize the number of attempts
    int attempts = 0;

    // Start the guessing game loop
    while(true) {
        // Prompt the user to guess a number
        std::cout << "Guess a number between " << min << " and " << max << ": ";

        // Read the user's input
        int userGuess;
        std::cin >> userGuess;

        // Check if the user's guess is correct
        if(userGuess == secretNumber) {
            // If correct, display the result and exit the loop
            std::cout << " Congratulations! You guessed the number in " << attempts << " attempts." << std::endl;
            break;
        } else {
            // If incorrect, increment the attempt counter and prompt again
            attempts++;
            if(attempts < 6) {
                std::cout << "Try again. You have " << (6 - attempts) << " more attempts left." << std::endl;
            } else {
                std::cout << "Sorry, you didn't guess the number within the allowed attempts. The correct answer was " << secretNumber << "." << std::endl;
                break;
            }
        }
    }

    return 0;
}