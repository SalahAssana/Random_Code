#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    // Seed random number generator for more realistic results
    srand(static_cast<unsigned int>(time(0)));

    // Set range of numbers to guess from (1-100)
    int min = 1;
    int max = 100;

    // Generate a random number within the range
    int targetNumber = rand() % (max - min + 1) + min;

    // Initialize attempts counter
    int attempts = 0;

    // Set maximum allowed attempts
    const int maxAttempts = 6;

    std::cout << "Welcome to the Guessing Game! I'm thinking of a number between " << min << " and " << max << ".\n";
    std::cout << "You have up to " << maxAttempts << " attempts to guess it.\n";

    while (attempts < maxAttempts) {
        // Ask user for their guess
        int guess;
        std::cout << "\nEnter your guess: ";
        std::cin >> guess;

        // Check if the guess is correct
        if (guess == targetNumber) {
            std::cout << " Congratulations! You guessed it in " << attempts + 1 << " attempts.\n";
            return 0;
        }
        // If not, increment attempts counter and provide hint
        else if (guess < targetNumber) {
            std::cout << "Too low. Try again.\n";
        } else {
            std::cout << "Too high. Try again.\n";
        }

        attempts++;
    }

    // If user fails to guess in time, reveal the correct answer
    std::cout << "\nSorry, you didn't quite get it. The number was " << targetNumber << ". Better luck next time!\n";

    return 0;