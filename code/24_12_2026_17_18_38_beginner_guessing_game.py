# Guessing Game
import random

number_to_guess = random.randint(1, 100)  # Choose a random number between 1 and 100
guesses_left = 6  # Allow the user to make up to 6 guesses

print("Welcome to the Guessing Game!")
print("I'm thinking of a number between 1 and 100.")

while guesses_left > 0:
    user_guess = int(input("What's your guess? "))
    
    if user_guess < number_to_guess:
        print("Too low! Try again.")
    elif user_guess > number_to_guess:
        print("Too high! Try again.")
    else:
        print(f"Congratulations, you guessed it! The number was {number_to_guess}.")
        break
    
    guesses_left -= 1
    if guesses_left > 0:
        print(f"You have {guesses_left} guesses left.")

if guesses_left == 0:
    print("Sorry, you ran out of guesses. The number was {}.".format(number_to_guess))