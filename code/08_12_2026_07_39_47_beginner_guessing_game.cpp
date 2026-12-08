#include <iostream>
using namespace std;

int main() {
    int numberToGuess = 50; // The number to be guessed
    int low = 1;
    int high = 100;
    
    cout << "Welcome to the guessing game! I'm thinking of a number between "
         << low << " and " << high << ". Try to guess it.\n";
    
    while(true) {
        int guess;
        cout << "Enter your guess (or -1 if you want to quit): ";
        cin >> guess;
        
        if(guess == -1) {
            break;
        }
        
        if(guess < low || guess > high) {
            cout << "Invalid input. Please enter a number between "
                 << low << " and " << high << ".\n";
            continue;
        }
        
        if(guess > numberToGuess) {
            cout << "Your guess is too high. Try again.\n";
            high = guess;
        } else if(guess < numberToGuess) {
            cout << "Your guess is too low. Try again.\n";
            low = guess + 1;
        } else {
            cout << "Congratulations! You guessed the number.\n";
            break;
        }
    }
    
    return 0;
}