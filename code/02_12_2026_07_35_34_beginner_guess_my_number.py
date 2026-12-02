# Guess My Number game
import random

# Generate a random number for the user to guess
number_to_guess = random.randint(1, 100)

# Initialize the number of attempts
attempts = 0

print("Welcome to Guess My Number!")
print("I'm thinking of a number between 1 and 100.")

while True:
    # Ask the user for their guess
    user_guess = int(input("Enter your guess: "))
    
    # Check if the user's guess is correct
    if user_guess == number_to_guess:
        print(f"Congratulations! You guessed my number in {attempts} attempts.")
        break
    
    # If the guess is not correct, ask again
    elif user_guess < number_to_guess:
        print("Too low! Try guessing again.")
    
    else:
        print("Too high! Try guessing again.")
    
    # Increment the attempt counter
    attempts += 1

if __name__ == '__main__':
    pass