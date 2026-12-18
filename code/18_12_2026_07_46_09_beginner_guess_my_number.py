# Guess My Number game
import random

# Generate a random number between 1 and 100
number_to_guess = random.randint(1, 100)

while True:
    # Ask user to guess the number
    user_guess = int(input("Guess my number (between 1 and 100): "))

    # Check if the user's guess is correct
    if user_guess == number_to_guess:
        print(" Congratulations! You guessed it correctly.")
        break

    # If not, give hint: too high or too low
    elif user_guess > number_to_guess:
        print("Too high! Try again.")
    else:
        print("Too low! Try again.")

if __name__ == '__main__':
    pass