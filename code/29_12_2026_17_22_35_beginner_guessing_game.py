import random

# Set the range for the generated number
min_num = 1
max_num = 100

# Generate a random number within the specified range
number_to_guess = random.randint(min_num, max_num)

print("Welcome to the Guessing Game!")
print(f"I'm thinking of a number between {min_num} and {max_num}.")
print("Can you guess it?")

while True:
    # Ask the user for their guess
    user_guess = int(input("Enter your guess: "))

    # Check if the user's guess is correct
    if user_guess == number_to_guess:
        print(f" Congratulations! You guessed the number correctly. It was {number_to_guess}!")
        break

    # If the user's guess is not correct, provide a hint
    elif user_guess < number_to_guess:
        print("Too low! Try again.")

    else:
        print("Too high! Try again.")