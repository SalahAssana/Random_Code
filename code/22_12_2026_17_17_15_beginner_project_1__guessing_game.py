import random

# Set the secret number to be guessed
secret_number = random.randint(1, 100)

print("Welcome to the Guessing Game!")
print("I'm thinking of a number between 1 and 100.")

while True:
    # Ask the user for their guess
    guess = int(input("Guess a number: "))

    # Check if the guess is correct
    if guess == secret_number:
        print(f" Congratulations! You guessed the number {secret_number} correctly!")
        break

    # If the guess is too high or too low, give a hint
    elif guess > secret_number:
        print("Your guess is too high. Try again!")
    else:
        print("Your guess is too low. Try again!")

if __name__ == '__main__':
    pass