# Project 2: Guessing Game
import random

lower = 1
upper = 100

if __name__ == '__main__':
    print("Welcome to the guessing game!")
    print(f"I'm thinking of a number between {lower} and {upper}.")
    
    while True:
        user_guess = int(input("Guess a number: "))
        
        if user_guess < lower or user_guess > upper:
            print("Invalid guess. Try again within the range.")
        elif random.randint(1, 100) <= 50:
            print(f"Congratulations! You guessed {user_guess}.")
            break
        else:
            print("Sorry, you didn't get it. Try again!")