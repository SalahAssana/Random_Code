import random

# Set the range of numbers for the game
min_number = 1
max_number = 100

# Generate a random number within the set range
secret_number = random.randint(min_number, max_number)

print("Welcome to 'Guess My Number'!")
print(f"I'm thinking of a number between {min_number} and {max_number}.")
print("Try to guess it!")

while True:
    # Get the user's guess
    user_guess = int(input("Enter your guess: "))

    # Check if the guess is correct
    if user_guess == secret_number:
        print(f" Congratulations! You guessed my number, {secret_number}!")
        break
    elif user_guess < secret_number:
        print("Too low. Try again!")
    else:
        print("Too high. Try again!")

if __name__ == '__main__':
    pass