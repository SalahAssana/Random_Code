# Guessing Game
import random

# Initialize the number to be guessed
number_to_guess = random.randint(1, 100)

# Initialize the number of attempts
attempts = 0

print("Welcome to the Guessing Game!")
print("I'm thinking of a number between 1 and 100.")

while True:
    # Ask the user for their guess
    user_guess = int(input("What's your guess? "))

    # Check if the user guessed correctly
    if user_guess == number_to_guess:
        print(f"Congratulations! You guessed it in {attempts} attempts.")
        break

    # If not, increment the number of attempts and ask again
    elif user_guess < number_to_guess:
        print("Too low! Try again.")

    else:
        print("Too high! Try again.")

    attempts += 1

if __name__ == '__main__':
    pass