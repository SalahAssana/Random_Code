# Guess My Number Game
import random

def play_game():
    # The computer thinks of a number between 1 and 100
    secret_number = random.randint(1, 100)

    print("Welcome to 'Guess My Number'! I'm thinking of a number between 1 and 100.")
    print("You can try to guess the number by typing your answer.")

    while True:
        # Ask the user for their guess
        user_guess = int(input("What's your guess? "))

        if user_guess < secret_number:
            print("Too low! Try again!")
        elif user_guess > secret_number:
            print("Too high! Try again!")
        else:
            print(f"Congratulations, you guessed the number: {secret_number}!")
            break

if __name__ == '__main__':
    play_game()