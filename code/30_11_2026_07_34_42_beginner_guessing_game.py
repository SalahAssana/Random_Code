# Guessing Game

import random

if __name__ == '__main__':
    # Computer thinks of a number between 1 and 100
    target_number = random.randint(1, 100)

    while True:
        # Ask the user to guess the number
        user_guess = int(input("Guess the number (between 1 and 100): "))

        if user_guess < 1 or user_guess > 100:
            print("Please enter a number between 1 and 100.")
        elif user_guess == target_number:
            print(f"Congratulations! You guessed the correct number: {target_number}")
            break
        else:
            print("Try again!")