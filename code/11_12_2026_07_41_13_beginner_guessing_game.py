# Guessing Game
# A simple program that asks the user to guess a number and tells them if they're too high or too low.

import random

# Set the target number
target_number = random.randint(1, 100)

while True:
    # Ask the user for their guess
    guess = int(input("Guess a number between 1 and 100: "))

    # Check if the guess is correct
    if guess == target_number:
        print("Congratulations! You guessed correctly.")
        break

    # If the guess is too high, give a hint
    elif guess > target_number:
        print("Too high! Try again.")

    # If the guess is too low, give a hint
    else:
        print("Too low! Try again.")

if __name__ == '__main__':
    pass